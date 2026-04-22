#pragma once
#include "powerup.h"
#include <vector>
#include <memory>

class PowerUpSystem {
public:
    void addPowerUp(std::unique_ptr<PowerUp> powerup);
    void update(float deltaTime);
    void draw() const;
    void clearInactive();
    const std::vector<std::unique_ptr<PowerUp>>& getPowerUps() const { return m_powerUps; }
    std::vector<std::unique_ptr<PowerUp>>& getPowerUps() { return m_powerUps; }

private:
    std::vector<std::unique_ptr<PowerUp>> m_powerUps;
};