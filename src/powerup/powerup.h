#pragma once
#include <raylib.h>
#include <string>

class PowerUp {
public:
    PowerUp(const std::string& type, const Color& color, float duration, float effectValue, Vector2 position);
    void update(float deltaTime);
    void draw() const;
    Rectangle getRect() const;
    bool isActive() const { return m_active; }
    void deactivate() { m_active = false; }
    const std::string& getType() const { return m_type; }
    float getDuration() const { return m_duration; }
    float getEffectValue() const { return m_effectValue; }

private:
    std::string m_type;
    Color m_color;
    float m_duration;
    float m_effectValue;
    Vector2 m_position;
    float m_size;
    float m_speed;
    bool m_active;
};