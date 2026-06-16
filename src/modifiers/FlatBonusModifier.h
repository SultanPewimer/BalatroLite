#pragma once

#include <string>

#include "IModifier.h"

class FlatBonusModifier : public IModifier
{
public:
    explicit FlatBonusModifier(int bonusAmount);

    int apply(int score) const override;
    std::string getName() const override;

private:
    int bonusAmount;
};