#pragma once

#include <memory>
#include <vector>

#include "ScoringSystem.h"
#include "modifiers/IModifier.h"

class RunSession
{
public:
    explicit RunSession(int totalRounds = 3);

    void start();

private:
    int currentRound;
    int totalRounds;

    ScoringSystem scoringSystem;
    std::vector<std::unique_ptr<IModifier>> modifiers;

    void setupModifiers();
    void playRound();
    int generateBaseScore() const;
    void displayRunStart() const;
    void displayRunEnd() const;
};