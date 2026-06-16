#include "DoubleScoreModifier.h"

int DoubleScoreModifier::apply(int score) const
{
    return score * 2;
}

std::string DoubleScoreModifier::getName() const
{
    return "Double Score Modifier";
}