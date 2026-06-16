#pragma once

class IModifier
{
public:
    virtual ~IModifier() = default;

    virtual int apply(int score) const = 0;
};