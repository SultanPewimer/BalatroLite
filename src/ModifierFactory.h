#pragma once

#include <memory>

#include "modifiers/IModifier.h"

enum class ModifierType
{
    FlatBonus,
    DoubleScore
};

class ModifierFactory
{
public:
    static std::unique_ptr<IModifier> createModifier(
        ModifierType type
    );
};