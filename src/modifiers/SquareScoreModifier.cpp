#include "SquareScoreModifier.h"

int SquareScoreModifier::apply(int score) const
{
    return score * score;
}

std::string SquareScoreModifier::getName() const
{
    return "Square Score Modifier";
}