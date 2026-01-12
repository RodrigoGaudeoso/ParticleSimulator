#pragma once
#include <cstdint>
#include "raylib.h"

class Particle
{
public:
    enum class Type : uint8_t
    {
        Empty = 0,
        Sand,
        Water,
        Rock,
    };

    Particle() = default;
    explicit Particle(Type t) : type(t) {}

    Type GetType() const { return type; }
    void SetType(Type t) { type = t; }
    void SetColorVariant() { colorVariant = (GetRandomValue(0, 1) == 0); }
    bool GetColorVariant() const { return colorVariant; }
    bool IsEmpty() const { return type == Type::Empty; }

private:
    Type type = Type::Empty;
    bool colorVariant{ false };
};