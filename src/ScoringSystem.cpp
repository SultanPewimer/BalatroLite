#include "ScoringSystem.h"

int ScoringSystem::calculateScore(int baseScore) const
{
    if (baseScore < 0)
    {
        return 0;
    }

    return baseScore;
}