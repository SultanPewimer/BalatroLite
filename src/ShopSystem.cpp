#include "ShopSystem.h"

#include <iostream>
#include <limits>

#include "ModifierFactory.h"

void ShopSystem::visit(
    int& money,
    std::vector<std::unique_ptr<IModifier>>& modifiers
) const
{
    constexpr int flatBonusPrice = 30;
    constexpr int doubleScorePrice = 60;
    constexpr int squareScorePrice = 100;

    std::cout << "\n---------- Shop ----------\n";
    std::cout << "Money: $" << money << '\n';

    std::cout << "1. Flat Bonus Modifier (+50 score) - $"
        << flatBonusPrice << '\n';

    std::cout << "2. Double Score Modifier - $"
        << doubleScorePrice << '\n';

    std::cout << "3. Square Score Modifier - $"
        << squareScorePrice << '\n';

    std::cout << "0. Leave shop\n";

    const int choice = readChoice();

    switch (choice)
    {
    case 1:
        if (money < flatBonusPrice)
        {
            std::cout << "Not enough money.\n";
            return;
        }

        money -= flatBonusPrice;

        modifiers.push_back(
            ModifierFactory::createModifier(
                ModifierType::FlatBonus
            )
        );

        std::cout << "Purchased Flat Bonus Modifier.\n";
        break;

    case 2:
        if (money < doubleScorePrice)
        {
            std::cout << "Not enough money.\n";
            return;
        }

        money -= doubleScorePrice;

        modifiers.push_back(
            ModifierFactory::createModifier(
                ModifierType::DoubleScore
            )
        );

        std::cout << "Purchased Double Score Modifier.\n";
        break;

    case 3:
        if (money < squareScorePrice)
        {
            std::cout << "Not enough money.\n";
            return;
        }

        money -= squareScorePrice;

        modifiers.push_back(
            ModifierFactory::createModifier(
                ModifierType::SquareScore
            )
        );

        std::cout << "Purchased Square Score Modifier.\n";
        break;

    case 0:
        std::cout << "You left the shop without buying anything.\n";
        break;

    default:
        std::cout << "Invalid choice. Leaving shop.\n";
        break;
    }
}

int ShopSystem::readChoice() const
{
    std::cout << "Choose an option: ";

    int choice = 0;

    if (!(std::cin >> choice))
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return -1;
    }

    return choice;
}