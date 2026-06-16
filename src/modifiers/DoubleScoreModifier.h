#pragma once

#include "IModifier.h"

class DoubleScoreModifier : public IModifier
{
public:
    int apply(int score) const override;
};