#include "powerup.h"
#include "configloader.h"

PowerUp::PowerUp(const std::string& type, const Color& color, float duration, float effectValue, Vector2 position)
    : m_type(type), m_color(color), m_duration(duration), m_effectValue(effectValue), m_position(position), m_active(true) {
    auto& cfg = ConfigLoader::getInstance();
    m_size = cfg.getPowerUpSize();
    m_speed = cfg.getPowerUpSpeed();
}

void PowerUp::update(float deltaTime) {
    if (m_active) {
        m_position.y += m_speed * deltaTime;
    }
}

void PowerUp::draw() const {
    if (m_active) {
        DrawRectangleV(m_position, { m_size, m_size }, m_color);
        DrawRectangleLinesEx({ m_position.x, m_position.y, m_size, m_size }, 1, Fade(m_color, 0.8f));
    }
}

Rectangle PowerUp::getRect() const {
    return { m_position.x, m_position.y, m_size, m_size };
}