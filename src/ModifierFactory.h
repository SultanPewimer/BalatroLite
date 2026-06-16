#pragma once

#include <memory>

#include "modifiers/IModifier.h"

enum class ModifierType
{
    FlatBonus,
    DoubleScore,
    SquareScore
};

class ModifierFactory
{
public:
    static std::unique_ptr<IModifier> createModifier(
        ModifierType type
    );
};