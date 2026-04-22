#pragma once
#include "powerup.h"
#include <memory>

class PowerUpFactory {
public:
    static std::unique_ptr<PowerUp> createRandomPowerUp(Vector2 position);
};