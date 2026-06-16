#pragma once

#include <memory>
#include <vector>

#include "modifiers/IModifier.h"

class ShopSystem
{
public:
    void visit(
        int& money,
        std::vector<std::unique_ptr<IModifier>>& modifiers
    ) const;

private:
    int readChoice() const;
};