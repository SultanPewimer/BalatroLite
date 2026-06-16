#pragma once

#include "IModifier.h"

class SquareScoreModifier : public IModifier
{
public:
    int apply(int score) const override;
};