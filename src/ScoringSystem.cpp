#include "ScoringSystem.h"

#include <iostream>

int ScoringSystem::calculateScore(
    int baseScore,
    const std::vector<std::unique_ptr<IModifier>>& modifiers
) const
{
    int score = baseScore;

    if (score < 0)
    {
        score = 0;
    }

    if (modifiers.empty())
    {
        std::cout << "No modifiers applied.\n";
    }

    for (const auto& modifier : modifiers)
    {
        if (modifier)
        {
            const int scoreBeforeModifier = score;
            score = modifier->apply(score);

            std::cout
                << "Applying "
                << modifier->getName()
                << ": "
                << scoreBeforeModifier
                << " -> "
                << score
                << '\n';
        }
    }

    return score;
}