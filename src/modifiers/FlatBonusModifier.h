#pragma once

#include "IModifier.h"

class FlatBonusModifier : public IModifier
{
public:
    explicit FlatBonusModifier(int bonusAmount);

    int apply(int score) const override;

private:
    int bonusAmount;
};