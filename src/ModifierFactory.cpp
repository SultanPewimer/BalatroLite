#include "ModifierFactory.h"

#include <memory>
#include <stdexcept>

#include "modifiers/DoubleScoreModifier.h"
#include "modifiers/FlatBonusModifier.h"
#include "modifiers/SquareScoreModifier.h"

std::unique_ptr<IModifier> ModifierFactory::createModifier(
    ModifierType type
)
{
    switch (type)
    {
    case ModifierType::FlatBonus:
        return std::make_unique<FlatBonusModifier>(50);

    case ModifierType::DoubleScore:
        return std::make_unique<DoubleScoreModifier>();

    case ModifierType::SquareScore:
        return std::make_unique<SquareScoreModifier>();

    default:
        throw std::invalid_argument("Unknown modifier type");
    }
}