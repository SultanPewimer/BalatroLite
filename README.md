# BalatroLite

BalatroLite is a simple text-based card-run game prototype written in C++. The project is inspired by modifier-based card game mechanics, but it does not reproduce Balatro’s proprietary names, probabilities, scoring tables, or shop logic.

The purpose of this project is to demonstrate the use of creational, structural, and behavioral design pattern concepts in a small game architecture.

## Features

* Text-based game loop
* Minimum of three playable rounds
* Base-score calculation
* Modifier-based score calculation
* Shop system for purchasing modifiers
* Money and round rewards
* Multiple concrete score modifiers
* Centralized modifier creation using a factory
* Sequential modifier application
* Clear output showing score changes caused by modifiers

## Project Structure

```text
BalatroLite/
│
├── src/
│   ├── main.cpp
│   ├── RunSession.h
│   ├── RunSession.cpp
│   ├── ScoringSystem.h
│   ├── ScoringSystem.cpp
│   ├── ShopSystem.h
│   ├── ShopSystem.cpp
│   ├── ModifierFactory.h
│   ├── ModifierFactory.cpp
│   ├── CMakeLists.txt
│   │
│   └── modifiers/
│       ├── IModifier.h
│       ├── FlatBonusModifier.h
│       ├── FlatBonusModifier.cpp
│       ├── DoubleScoreModifier.h
│       ├── DoubleScoreModifier.cpp
│       ├── SquareScoreModifier.h
│       └── SquareScoreModifier.cpp
│
├── analysis/
│   └── analysis.md
│
├── evidence/
│   └── output.txt
│
├── .gitignore
└── README.md
```

# Architecture Overview

## `main.cpp`

`main.cpp` is the entry point of the program.

It creates a `RunSession` object and calls:

```cpp
session.start();
```

The file intentionally contains very little logic. The detailed game flow is handled by `RunSession`.

## `RunSession`

Files:

```text
src/RunSession.h
src/RunSession.cpp
```

`RunSession` controls the overall game lifecycle.

Its responsibilities include:

* Starting and ending the run
* Repeating the game for the configured number of rounds
* Generating the base score for each round
* Asking `ScoringSystem` to calculate the modified score
* Giving the player a round reward
* Tracking the player’s money
* Opening the shop after each round
* Storing the modifiers owned by the player

The main game flow is controlled by:

```cpp
RunSession::start()
```

Each individual round is handled by:

```cpp
RunSession::playRound()
```

The general flow is:

```text
Start Run
    ↓
Play Round
    ↓
Generate Base Score
    ↓
Calculate Modified Score
    ↓
Receive Money
    ↓
Visit Shop
    ↓
Repeat
    ↓
End Run
```

## `ScoringSystem`

Files:

```text
src/ScoringSystem.h
src/ScoringSystem.cpp
```

`ScoringSystem` is responsible for calculating the final score.

The function:

```cpp
ScoringSystem::calculateScore()
```

receives:

* A base score
* A collection of active modifiers

It then applies every modifier sequentially.

For example:

```text
Base score: 200
Flat Bonus Modifier: 200 -> 250
Double Score Modifier: 250 -> 500
Final score: 500
```

The scoring system does not need to know the concrete type of each modifier. It only communicates through the `IModifier` interface.

## `ShopSystem`

Files:

```text
src/ShopSystem.h
src/ShopSystem.cpp
```

`ShopSystem` handles player interaction with the shop.

Its responsibilities include:

* Displaying available modifiers
* Displaying modifier prices
* Reading the player’s choice
* Checking whether the player has enough money
* Subtracting the modifier price
* Requesting a new modifier from `ModifierFactory`
* Adding the purchased modifier to the player’s modifier collection

The main shop function is:

```cpp
ShopSystem::visit()
```

The shop does not directly create concrete modifier objects. Object creation is delegated to `ModifierFactory`.

## `IModifier`

File:

```text
src/modifiers/IModifier.h
```

`IModifier` is the common interface used by all score modifiers.

Each concrete modifier must implement:

```cpp
int apply(int score) const;
std::string getName() const;
```

`apply()` changes the current score.

`getName()` returns a readable modifier name so the program can show which modifier is being applied.

Because all modifiers use the same interface, `ScoringSystem` can apply different modifier types without depending on their concrete classes.

## `FlatBonusModifier`

Files:

```text
src/modifiers/FlatBonusModifier.h
src/modifiers/FlatBonusModifier.cpp
```

`FlatBonusModifier` adds a fixed value to the current score.

In the current implementation, the factory creates this modifier with a bonus of 50.

Example:

```text
200 -> 250
```

## `DoubleScoreModifier`

Files:

```text
src/modifiers/DoubleScoreModifier.h
src/modifiers/DoubleScoreModifier.cpp
```

`DoubleScoreModifier` multiplies the current score by two.

Example:

```text
250 -> 500
```

## `SquareScoreModifier`

Files:

```text
src/modifiers/SquareScoreModifier.h
src/modifiers/SquareScoreModifier.cpp
```

`SquareScoreModifier` multiplies the current score by itself.

Example:

```text
300 -> 90000
```

This modifier was added after the initial modifier system to demonstrate that the architecture can be extended with a new modifier type.

## `ModifierFactory`

Files:

```text
src/ModifierFactory.h
src/ModifierFactory.cpp
```

`ModifierFactory` is responsible for creating modifier objects.

The function:

```cpp
ModifierFactory::createModifier()
```

receives a `ModifierType` and returns a new object through:

```cpp
std::unique_ptr<IModifier>
```

The factory currently supports:

```cpp
ModifierType::FlatBonus
ModifierType::DoubleScore
ModifierType::SquareScore
```

Centralizing object creation prevents `RunSession` and `ShopSystem` from depending directly on modifier constructors.

# Pattern Usage

## Creational Pattern: Factory

The Factory pattern is implemented through:

```text
src/ModifierFactory.h
src/ModifierFactory.cpp
```

Modifier objects are created inside:

```cpp
ModifierFactory::createModifier()
```

For example:

```cpp
ModifierFactory::createModifier(
    ModifierType::FlatBonus
);
```

The caller only specifies the modifier type. The factory decides which concrete class must be instantiated.

This approach provides several benefits:

* Concrete creation logic is centralized
* Shop code does not need to know modifier constructors
* Modifier objects are returned through the same interface
* New modifier types can be added in one central location
* The system is easier to maintain and extend

Prototype, Builder, and Singleton are discussed conceptually in `analysis/analysis.md`, but they are not required in the current implementation.

## Structural Pattern: Decorator-Like Modifier Chain

The modifier system behaves similarly to the Decorator pattern.

The value being decorated is the current score.

Each modifier receives a score, changes it, and returns the new value:

```cpp
score = modifier->apply(score);
```

`ScoringSystem::calculateScore()` applies all active modifiers one after another.

Example:

```text
Base score: 100
Flat Bonus Modifier: 100 -> 150
Double Score Modifier: 150 -> 300
```

Each modifier adds new behavior without changing the implementation of `ScoringSystem`.

The modifier order can affect the final result.

For example:

```text
Flat bonus followed by double:
(100 + 50) × 2 = 300
```

Changing the order produces:

```text
Double followed by flat bonus:
(100 × 2) + 50 = 250
```

Therefore, the modifier collection acts as an ordered modifier chain.

Composite, Adapter, and Facade are analyzed conceptually in `analysis/analysis.md`.

## Behavioral Pattern: Strategy Concept

The score modification behavior is represented by the `IModifier` interface.

Each concrete modifier provides a different implementation of:

```cpp
apply(int score)
```

For example:

* `FlatBonusModifier` adds a fixed amount
* `DoubleScoreModifier` multiplies by two
* `SquareScoreModifier` squares the score

`ScoringSystem` uses the selected behavior through the common interface rather than checking the concrete modifier type.

This is similar to the Strategy pattern because interchangeable algorithms are represented by different objects.

A more complete Strategy implementation could introduce an interface such as:

```cpp
class IScoringStrategy
{
public:
    virtual ~IScoringStrategy() = default;
    virtual int calculateBaseScore(int round) const = 0;
};
```

Different implementations could then support multiple base-scoring rules.

Observer, Command, and State are discussed conceptually in `analysis/analysis.md`.

# Modification Log

## Initial Project Structure

The initial commit created the required folders and placeholder files.

This established the structure for:

* Source code
* Modifier classes
* Analysis documentation
* Output evidence

## RunSession Implementation

`RunSession` was added to control the run lifecycle.

The initial implementation supported:

* Starting the run
* Repeating rounds
* Ending the run

## ScoringSystem Implementation

`ScoringSystem` was added to separate score calculation from the main game loop.

At first, it returned the base score without applying modifiers.

## Modifier Interface and Initial Modifiers

The `IModifier` interface was introduced.

Two concrete modifiers were initially added:

* `FlatBonusModifier`
* `DoubleScoreModifier`

`ScoringSystem` was updated to apply a collection of modifiers sequentially.

## ModifierFactory Implementation

`ModifierFactory` was added to centralize modifier object creation.

The factory returned all modifiers through:

```cpp
std::unique_ptr<IModifier>
```

This removed direct concrete modifier creation from other systems.

## ShopSystem Integration

`ShopSystem` was added to support purchasing modifiers.

The player can:

* View available modifiers
* Check prices
* Purchase a modifier
* Skip the shop
* Keep modifiers for later rounds

Purchased modifiers affect future score calculations.

## Adding `SquareScoreModifier`

`SquareScoreModifier` was added as an extension to the existing modifier architecture.

The following new files were created:

```text
src/modifiers/SquareScoreModifier.h
src/modifiers/SquareScoreModifier.cpp
```

The new class implements `IModifier`:

```cpp
class SquareScoreModifier : public IModifier
```

Its `apply()` function squares the current score:

```cpp
int SquareScoreModifier::apply(int score) const
{
    return score * score;
}
```

The following existing files were updated:

### `src/ModifierFactory.h`

A new enum value was added:

```cpp
ModifierType::SquareScore
```

### `src/ModifierFactory.cpp`

A new factory case was added:

```cpp
case ModifierType::SquareScore:
    return std::make_unique<SquareScoreModifier>();
```

### `src/ShopSystem.cpp`

A new shop option and price were added so the player could purchase the modifier.

### `src/CMakeLists.txt`

The new `.h` and `.cpp` files were added to the executable target.

`ScoringSystem`, `RunSession`, and `IModifier` did not require structural changes specifically for the new modifier. This shows that the interface and factory-based design made the system relatively easy to extend.

## Modifier Output Improvement

A `getName()` function was added to `IModifier`.

Every concrete modifier now provides its own readable name.

`ScoringSystem::calculateScore()` was updated to show:

* The modifier name
* The score before application
* The score after application

Example:

```text
Applying Flat Bonus Modifier: 200 -> 250
Applying Double Score Modifier: 250 -> 500
```

This output provides visible evidence that the modifier chain is working.

# Building and Running

The project uses CMake and requires a C++17-compatible compiler.

## Visual Studio 2022

Open the repository folder in Visual Studio 2022.

Make sure the CMake source directory is set to the folder containing:

```text
src/CMakeLists.txt
```

Select `BalatroLite.exe` as the startup item.

Build with:

```text
Ctrl + Shift + B
```

Run without the debugger using:

```text
Ctrl + F5
```

## Game Controls

During the shop phase, enter:

```text
0
```

to leave the shop.

Enter:

```text
1
```

to purchase the Flat Bonus Modifier.

Enter:

```text
2
```

to purchase the Double Score Modifier.

Enter:

```text
3
```

to purchase the Square Score Modifier.

# AI Usage Disclosure

AI was used as an assistant during the development of this project.

AI helped with:

* Interpreting the assignment requirements
* Planning a meaningful Git commit structure
* Designing the responsibilities of the main classes
* Creating initial C++ code examples
* Explaining C++ concepts such as interfaces, inheritance, `std::unique_ptr`, and vectors
* Suggesting the Factory-based modifier creation system
* Suggesting the sequential modifier chain
* Assisting with CMake configuration
* Helping troubleshoot Visual Studio and Git usage
* Improving terminal output so modifier applications are visible
* Structuring the design pattern analysis
* Drafting documentation for the README

The code was reviewed, compiled, tested, and committed incrementally by the student.

The student is responsible for understanding and explaining:

* How the run loop works
* How score calculation works
* How modifiers are stored and applied
* Why modifier order affects the score
* How `ModifierFactory` creates objects
* How `ShopSystem` adds purchased modifiers
* How `SquareScoreModifier` was added
* Which design patterns are implemented and which are only discussed conceptually

AI was used as a learning and development aid, not as a replacement for understanding the source code.
