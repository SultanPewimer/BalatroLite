#include "RunSession.h"

#include <iostream>

RunSession::RunSession(int totalRounds)
    : currentRound(0),
    totalRounds(totalRounds),
    money(50)
{
    if (this->totalRounds < 3)
    {
        this->totalRounds = 3;
    }
}

void RunSession::start()
{
    displayRunStart();

    for (currentRound = 1; currentRound <= totalRounds; ++currentRound)
    {
        playRound();
    }

    displayRunEnd();
}

void RunSession::playRound()
{
    std::cout << "\n========== Round "
        << currentRound
        << " of "
        << totalRounds
        << " ==========\n";

    std::cout << "Playing hand...\n";

    const int baseScore = generateBaseScore();

    const int finalScore =
        scoringSystem.calculateScore(baseScore, modifiers);

    std::cout << "Base score: " << baseScore << '\n';
    std::cout << "Modified score: " << finalScore << '\n';
    std::cout << "Active modifiers: "
        << modifiers.size() << '\n';

    const int reward = calculateRoundReward();
    money += reward;

    std::cout << "Round reward: $" << reward << '\n';
    std::cout << "Current money: $" << money << '\n';

    shopSystem.visit(money, modifiers);
}

int RunSession::generateBaseScore() const
{
    return currentRound * 100;
}

int RunSession::calculateRoundReward() const
{
    return 40;
}

void RunSession::displayRunStart() const
{
    std::cout << "=================================\n";
    std::cout << "       CARD-RUN GAME START       \n";
    std::cout << "=================================\n";
    std::cout << "Starting money: $" << money << '\n';
}

void RunSession::displayRunEnd() const
{
    std::cout << "\n=================================\n";
    std::cout << "        CARD-RUN GAME END        \n";
    std::cout << "=================================\n";
    std::cout << "Remaining money: $" << money << '\n';
    std::cout << "Modifiers owned: "
        << modifiers.size() << '\n';
}