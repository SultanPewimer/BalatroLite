#pragma once

#include <string>

#include "IModifier.h"

class SquareScoreModifier : public IModifier
{
public:
    int apply(int score) const override;
    std::string getName() const override;
};