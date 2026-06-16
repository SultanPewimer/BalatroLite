#include "FlatBonusModifier.h"

FlatBonusModifier::FlatBonusModifier(int bonusAmount)
    : bonusAmount(bonusAmount)
{
}

int FlatBonusModifier::apply(int score) const
{
    return score + bonusAmount;
}