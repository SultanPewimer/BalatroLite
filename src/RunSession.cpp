#include "RunSession.h"

#include <iostream>

RunSession::RunSession(int totalRounds)
    : currentRound(0), totalRounds(totalRounds)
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
    const int finalScore = scoringSystem.calculateScore(baseScore);

    std::cout << "Base score: " << baseScore << '\n';
    std::cout << "Final score: " << finalScore << '\n';

    std::cout << "Shop system will be added in a later commit.\n";
}

int RunSession::generateBaseScore() const
{
    return currentRound * 100;
}

void RunSession::displayRunStart() const
{
    std::cout << "=================================\n";
    std::cout << "       CARD-RUN GAME START       \n";
    std::cout << "=================================\n";
}

void RunSession::displayRunEnd() const
{
    std::cout << "\n=================================\n";
    std::cout << "        CARD-RUN GAME END        \n";
    std::cout << "=================================\n";
}