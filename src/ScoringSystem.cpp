#include "ScoringSystem.h"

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

    for (const auto& modifier : modifiers)
    {
        if (modifier)
        {
            score = modifier->apply(score);
        }
    }

    return score;
}