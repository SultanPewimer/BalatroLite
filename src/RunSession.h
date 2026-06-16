#pragma once

#include "ScoringSystem.h"

class RunSession
{
public:
    explicit RunSession(int totalRounds = 3);

    void start();

private:
    int currentRound;
    int totalRounds;
    ScoringSystem scoringSystem;

    void playRound();
    int generateBaseScore() const;
    void displayRunStart() const;
    void displayRunEnd() const;
};