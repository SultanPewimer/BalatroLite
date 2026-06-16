#pragma once

#include <memory>
#include <vector>

#include "ScoringSystem.h"
#include "ShopSystem.h"
#include "modifiers/IModifier.h"

class RunSession
{
public:
    explicit RunSession(int totalRounds = 3);

    void start();

private:
    int currentRound;
    int totalRounds;
    int money;

    ScoringSystem scoringSystem;
    ShopSystem shopSystem;

    std::vector<std::unique_ptr<IModifier>> modifiers;

    void playRound();
    int generateBaseScore() const;
    int calculateRoundReward() const;
    void displayRunStart() const;
    void displayRunEnd() const;
};