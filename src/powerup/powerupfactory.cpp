#include "powerupfactory.h"
#include "configloader.h"
#include <cstdlib>

std::unique_ptr<PowerUp> PowerUpFactory::createRandomPowerUp(Vector2 position) {
    auto& cfg = ConfigLoader::getInstance();
    auto types = cfg.getPowerUpTypes();
    if (types.empty()) return nullptr;
    int idx = rand() % types.size();
    const auto& t = types[idx];
    return std::make_unique<PowerUp>(t.name, t.color, t.duration, t.effectValue, position);
}