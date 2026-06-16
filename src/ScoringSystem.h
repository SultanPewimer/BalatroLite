#pragma once

#include <memory>
#include <vector>

#include "modifiers/IModifier.h"

class ScoringSystem
{
public:
    int calculateScore(
        int baseScore,
        const std::vector<std::unique_ptr<IModifier>>& modifiers
    ) const;
};