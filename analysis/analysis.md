# BalatroLite Design Pattern Analysis

## Project Overview

BalatroLite is a small text-based card-run game written in C++. The player completes a minimum of three rounds. In every round, `RunSession` generates a base score, `ScoringSystem` applies all owned modifiers, the player receives money, and `ShopSystem` allows the player to buy another modifier. Modifier objects are created through `ModifierFactory` and stored as `std::unique_ptr<IModifier>` objects.

The main runtime flow is:

`main.cpp` → `RunSession::start()` → `RunSession::playRound()` → `ScoringSystem::calculateScore()` → `ShopSystem::visit()` → repeat until the run ends.

---

# PART A — Creational Pattern Analysis

## A1 — Factory

Modifier objects are created in `src/ModifierFactory.cpp` inside the function:

```cpp
std::unique_ptr<IModifier> ModifierFactory::createModifier(ModifierType type)
```

The `ModifierFactory` class is responsible for deciding which concrete modifier object must be created. It uses a `switch` statement based on the `ModifierType` enum declared in `src/ModifierFactory.h`.

For example:

```cpp
case ModifierType::FlatBonus:
    return std::make_unique<FlatBonusModifier>(50);

case ModifierType::DoubleScore:
    return std::make_unique<DoubleScoreModifier>();

case ModifierType::SquareScore:
    return std::make_unique<SquareScoreModifier>();
```

`ShopSystem::visit()` in `src/ShopSystem.cpp` does not directly call the constructors of the concrete modifier classes. Instead, it requests an object from the factory:

```cpp
ModifierFactory::createModifier(ModifierType::FlatBonus)
```

Centralizing object creation is useful because constructor details are kept in one place. `ShopSystem` only needs to know the requested modifier type, while `ModifierFactory` knows the concrete class and constructor arguments. This reduces coupling between the shop and concrete modifier classes. It also makes the creation process easier to update because changes to constructor parameters can be handled inside `ModifierFactory.cpp`.

## A2 — Extensibility

To add `SquareScoreModifier`, I created these files:

- `src/modifiers/SquareScoreModifier.h`
- `src/modifiers/SquareScoreModifier.cpp`

The class implements the existing `IModifier` interface:

```cpp
class SquareScoreModifier : public IModifier
{
public:
    int apply(int score) const override;
    std::string getName() const override;
};
```

Its score behavior is implemented in `SquareScoreModifier::apply()`:

```cpp
int SquareScoreModifier::apply(int score) const
{
    return score * score;
}
```

I also changed the following files:

- `src/ModifierFactory.h` to add `SquareScore` to `ModifierType`.
- `src/ModifierFactory.cpp` to create a `SquareScoreModifier` object.
- `src/ShopSystem.cpp` to add a shop option and price for the new modifier.
- `src/CMakeLists.txt` to include the new `.h` and `.cpp` files in the build.

The design was relatively easy to extend because `SquareScoreModifier` follows the same `IModifier` interface as the other modifiers. `ScoringSystem::calculateScore()` did not need to be changed because it already works with any object that implements `IModifier`. The main required changes were registration in the factory, adding it to the shop, and adding the files to CMake.

The design is extensible, although it is not completely closed for modification because `ModifierFactory` and `ShopSystem` still need to be edited whenever a new modifier type is added.

## A3 — Factory Method (Conceptual)

The current project uses one static factory class. If the game had multiple shop types, Factory Method could allow each shop subclass to decide which modifier it creates or offers.

Example interface:

```cpp
class IShop
{
public:
    virtual ~IShop() = default;

    virtual std::unique_ptr<IModifier> createFeaturedModifier() const = 0;
    virtual void visit(
        int& money,
        std::vector<std::unique_ptr<IModifier>>& modifiers
    ) const = 0;
};
```

Example concrete shops:

```cpp
class BasicShop : public IShop
{
public:
    std::unique_ptr<IModifier> createFeaturedModifier() const override
    {
        return ModifierFactory::createModifier(ModifierType::FlatBonus);
    }
};

class PowerShop : public IShop
{
public:
    std::unique_ptr<IModifier> createFeaturedModifier() const override
    {
        return ModifierFactory::createModifier(ModifierType::SquareScore);
    }
};
```

In this design, `createFeaturedModifier()` is the Factory Method. The base interface defines the method, while each concrete shop decides which modifier to create.

## A4 — Prototype (Conceptual)

Prototype could be used to duplicate an existing modifier without knowing its concrete class. A cloning operation could be added to `IModifier` in `src/modifiers/IModifier.h`:

```cpp
virtual std::unique_ptr<IModifier> clone() const = 0;
```

Each concrete modifier would implement it. For example, `FlatBonusModifier` could use:

```cpp
std::unique_ptr<IModifier> FlatBonusModifier::clone() const
{
    return std::make_unique<FlatBonusModifier>(*this);
}
```

This would be useful if the shop wanted to duplicate an existing modifier, copy a modifier loadout, save preset modifier configurations, or create several objects from a configured prototype. The `clone()` implementation belongs in every concrete modifier because each class knows how to copy its own internal data. For example, `FlatBonusModifier` must preserve its `bonusAmount` value.

## A5 — Singleton (Conceptual)

The current implementation does not use global objects or a Singleton. `RunSession` owns its own `ScoringSystem`, `ShopSystem`, money value, and modifier collection. The objects are created as normal members in `src/RunSession.h`:

```cpp
ScoringSystem scoringSystem;
ShopSystem shopSystem;
std::vector<std::unique_ptr<IModifier>> modifiers;
```

Avoiding global objects makes ownership and lifetime easier to understand. It also makes the classes easier to test because a test can create a separate `RunSession` without sharing hidden global state.

A Singleton could be useful for one shared service, such as a configuration manager or logging service. Its advantage is that every part of the application can access the same instance. However, it also introduces risks:

- It creates global state.
- Dependencies become less visible.
- Unit testing becomes more difficult.
- Different systems can accidentally modify the same shared data.
- The program becomes more tightly coupled to the Singleton instance.

For this small project, normal object ownership is more appropriate than a Singleton.

---

# PART B — Structural Pattern Analysis

## B1 — Decorator Concept

The modifier system behaves like a Decorator-style chain because modifiers add or transform score behavior without changing the base score generation code.

The value being decorated is the current score. `RunSession::generateBaseScore()` in `src/RunSession.cpp` creates the initial score:

```cpp
return currentRound * 100;
```

That score is then passed to `ScoringSystem::calculateScore()` in `src/ScoringSystem.cpp`. The function loops through all active modifiers:

```cpp
for (const auto& modifier : modifiers)
{
    if (modifier)
    {
        score = modifier->apply(score);
    }
}
```

Each modifier receives the current result, changes it, and returns a new result. For example, `FlatBonusModifier` adds a value, while `DoubleScoreModifier` multiplies the current value.

This is Decorator-like rather than a strict textbook Decorator implementation. A traditional Decorator usually wraps another component object. In this project, the modifiers are stored in a vector and applied sequentially by `ScoringSystem`. The structural idea is still similar because behavior is layered dynamically and the original score-generation logic does not need to know the concrete modifier classes.

## B2 — Modifier Order

Yes, modifier order affects the final score because `ScoringSystem::calculateScore()` applies modifiers in vector order.

For example, with a base score of `100`:

1. `FlatBonusModifier` followed by `DoubleScoreModifier`:

```text
100 + 50 = 150
150 × 2 = 300
```

2. `DoubleScoreModifier` followed by `FlatBonusModifier`:

```text
100 × 2 = 200
200 + 50 = 250
```

The final results are different: `300` versus `250`.

The order is determined by the order in which modifiers are inserted into the `modifiers` vector in `RunSession`. In the current program, modifiers are added when the player buys them in `ShopSystem::visit()`. Therefore, purchase order becomes application order.

This behavior is also visible in `ScoringSystem.cpp`, which prints the score before and after each modifier:

```cpp
std::cout
    << "Applying "
    << modifier->getName()
    << ": "
    << scoreBeforeModifier
    << " -> "
    << score
    << '\n';
```

## B3 — Composite (Conceptual)

A Composite could represent a group of modifiers as one modifier. A `ModifierGroup` class could implement `IModifier` and contain several child modifiers:

```cpp
class ModifierGroup : public IModifier
{
public:
    void add(std::unique_ptr<IModifier> modifier)
    {
        children.push_back(std::move(modifier));
    }

    int apply(int score) const override
    {
        for (const auto& child : children)
        {
            score = child->apply(score);
        }

        return score;
    }

    std::string getName() const override
    {
        return "Modifier Group";
    }

private:
    std::vector<std::unique_ptr<IModifier>> children;
};
```

Because `ModifierGroup` also implements `IModifier`, `ScoringSystem` could treat one modifier and a group of modifiers in the same way. This is the main purpose of Composite: individual objects and collections of objects share one common interface.

## B4 — Adapter (Conceptual)

If the project needed to use an external scoring library with an incompatible interface, an Adapter could translate between that external API and the interface expected by BalatroLite.

For example, suppose an external library provides:

```cpp
class ExternalScoreEngine
{
public:
    double computePoints(double input);
};
```

The project could define an internal scoring rule interface:

```cpp
class IScoringRule
{
public:
    virtual ~IScoringRule() = default;
    virtual int calculate(int baseScore) const = 0;
};
```

An adapter could be written as:

```cpp
class ExternalScoreAdapter : public IScoringRule
{
public:
    explicit ExternalScoreAdapter(ExternalScoreEngine& engine)
        : engine(engine)
    {
    }

    int calculate(int baseScore) const override
    {
        return static_cast<int>(engine.computePoints(baseScore));
    }

private:
    ExternalScoreEngine& engine;
};
```

The rest of BalatroLite would use `IScoringRule`, while the adapter converts the call to the external library's `computePoints()` function and converts the result back to `int`.

## B5 — Facade (Conceptual)

A `GameFacade` could provide a simpler interface for starting and controlling the game. It would hide the details of `RunSession`, `ScoringSystem`, `ShopSystem`, and modifier creation from `main.cpp`.

Example:

```cpp
class GameFacade
{
public:
    explicit GameFacade(int rounds)
        : session(rounds)
    {
    }

    void startGame()
    {
        session.start();
    }

private:
    RunSession session;
};
```

The facade could expose functions such as:

```cpp
void startGame();
void restartGame();
void setRoundCount(int rounds);
void showHelp() const;
```

Then `main.cpp` would only need:

```cpp
int main()
{
    GameFacade game(3);
    game.startGame();
    return 0;
}
```

This would reduce the amount of knowledge required by the entry point and provide one simple public interface for the game subsystem.

---

# PART C — Behavioral Pattern Analysis

## C1 — Strategy

The current scoring flow is implemented in `ScoringSystem::calculateScore()` in `src/ScoringSystem.cpp`. It starts from a base score, validates that the score is not negative, and then applies each owned modifier.

The current version does not implement a separate Strategy interface. `ScoringSystem` contains one fixed algorithm. To support multiple scoring rules, I could create an `IScoringStrategy` interface:

```cpp
class IScoringStrategy
{
public:
    virtual ~IScoringStrategy() = default;

    virtual int calculateBaseScore(int round) const = 0;
};
```

Possible concrete strategies could include:

```cpp
class LinearScoringStrategy : public IScoringStrategy
{
public:
    int calculateBaseScore(int round) const override
    {
        return round * 100;
    }
};

class HighRiskScoringStrategy : public IScoringStrategy
{
public:
    int calculateBaseScore(int round) const override
    {
        return round * round * 75;
    }
};
```

`RunSession` or `ScoringSystem` could store a `std::unique_ptr<IScoringStrategy>` and call the chosen strategy at runtime. This would allow different scoring modes without changing the main game loop.

The existing `IModifier` classes also demonstrate behavioral polymorphism because each modifier provides a different implementation of `apply()`. However, for the assignment's Strategy discussion, a separate scoring strategy would make the pattern clearer.

## C2 — Observer (Conceptual)

Several events can be identified in the current game:

- A run starts.
- A round starts.
- A score is calculated.
- A modifier is applied.
- A modifier is purchased.
- Money changes.
- A run ends.

Currently, these events are handled directly with `std::cout` statements inside classes such as `RunSession`, `ScoringSystem`, and `ShopSystem`. This means gameplay logic and output logic are mixed together.

Observer could improve the design by allowing systems to subscribe to game events. For example:

```cpp
class IGameObserver
{
public:
    virtual ~IGameObserver() = default;
    virtual void onScoreCalculated(int baseScore, int finalScore) = 0;
    virtual void onModifierPurchased(const std::string& name) = 0;
};
```

Possible observers could include:

- `ConsoleDisplayObserver` for terminal messages.
- `AchievementObserver` for checking achievements.
- `RunHistoryObserver` for writing results to a file.
- `StatisticsObserver` for counting purchases and scores.

With Observer, `ScoringSystem` could notify listeners when a score is calculated instead of printing directly. This would reduce coupling and make it easier to add new reactions without modifying the scoring code.

## C3 — Command (Conceptual)

The following player actions could be represented as Command objects:

- Buy a Flat Bonus Modifier.
- Buy a Double Score Modifier.
- Buy a Square Score Modifier.
- Leave the shop.
- Play a hand.
- Start a run.

A command interface could be:

```cpp
class ICommand
{
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
};
```

A purchase command could contain the money cost, requested modifier type, and references to the player's money and modifier collection:

```cpp
class BuyModifierCommand : public ICommand
{
public:
    BuyModifierCommand(
        ModifierType type,
        int price,
        int& money,
        std::vector<std::unique_ptr<IModifier>>& modifiers
    );

    void execute() override;
};
```

`ShopSystem::visit()` currently contains a large `switch` statement. Command could replace each case with a command object. This would separate input selection from action execution. It could also support features such as input history, replay, queued actions, or undo for reversible operations.

## C4 — State (Conceptual)

The current run phases are controlled procedurally by `RunSession::start()` and `RunSession::playRound()`:

```text
Start Run → Play Hand → Calculate Score → Reward → Shop → Next Round → End Run
```

State pattern could organize these phases as separate objects. A shared interface could be:

```cpp
class IRunState
{
public:
    virtual ~IRunState() = default;
    virtual void handle(RunSession& session) = 0;
};
```

Possible state classes could be:

- `StartRunState`
- `PlayHandState`
- `ScoreState`
- `RewardState`
- `ShopState`
- `EndRunState`

`RunSession` would store the current state:

```cpp
std::unique_ptr<IRunState> currentState;
```

Each state would perform one phase and then transition the session to the next state. For example, `ScoreState` would call the scoring system and then change to `RewardState`.

This would make phase-specific logic easier to separate and extend. For example, adding a `GameOverState`, `BonusRoundState`, or `PauseState` would not require placing more conditionals inside one large function. The tradeoff is that State introduces more classes, so the current procedural approach is simpler for this small prototype.

---

# Conclusion

BalatroLite uses Factory directly through `ModifierFactory` and demonstrates a Decorator-like modifier chain through `IModifier` and `ScoringSystem`. The project also uses interface-based polymorphism and clear object ownership with `std::unique_ptr`.

The architecture makes it possible to add new modifier classes without changing the scoring loop. Adding `SquareScoreModifier` mainly required creating the concrete class, registering it in the factory, adding a shop option, and updating the build configuration.

Strategy, Observer, Command, State, Prototype, Composite, Adapter, Facade, Factory Method, and Singleton are not all implemented directly, but the existing code provides clear extension points where these patterns could be introduced as the project grows.
