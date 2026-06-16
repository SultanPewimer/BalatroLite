#include "FlatBonusModifier.h"

FlatBonusModifier::FlatBonusModifier(int bonusAmount)
    : bonusAmount(bonusAmount)
{
}

int FlatBonusModifier::apply(int score) const
{
    return score + bonusAmount;
}

std::string FlatBonusModifier::getName() const
{
    return "Flat Bonus Modifier";
}