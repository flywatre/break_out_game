#include "powerupsystem.h"
#include "configloader.h"
#include <algorithm>

void PowerUpSystem::addPowerUp(std::unique_ptr<PowerUp> powerup) {
    if (powerup) m_powerUps.push_back(std::move(powerup));
}

void PowerUpSystem::update(float deltaTime) {
    for (auto& p : m_powerUps) {
        p->update(deltaTime);
    }
    int screenHeight = ConfigLoader::getInstance().getScreenHeight();
    m_powerUps.erase(std::remove_if(m_powerUps.begin(), m_powerUps.end(),
        [screenHeight](const auto& p) { return p->getRect().y > screenHeight; }),
        m_powerUps.end());
}

void PowerUpSystem::draw() const {
    for (const auto& p : m_powerUps) {
        p->draw();
    }
}

void PowerUpSystem::clearInactive() {
    m_powerUps.erase(std::remove_if(m_powerUps.begin(), m_powerUps.end(),
        [](const auto& p) { return !p->isActive(); }),
        m_powerUps.end());
}