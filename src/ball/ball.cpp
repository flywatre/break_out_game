#include "ball.h"
#include <cmath>
#include "configloader.h"

Ball::Ball(float radius, Color color, Vector2 position, Vector2 velocity)
    : m_radius(radius), m_color(color), m_position(position), m_velocity(velocity),
      m_trailEnabled(true), m_trailLength(12) {
    // 初始化拖尾队列
    for (int i = 0; i < m_trailLength; ++i) {
        m_trailPositions.push_back(position);
    }
}

void Ball::update(float deltaTime) {
    m_position.x += m_velocity.x * deltaTime;
    m_position.y += m_velocity.y * deltaTime;
    updateTrail();
}

void Ball::draw() const {
    if (m_trailEnabled) {
        int idx = 0;
        for (const auto& pos : m_trailPositions) {
            float t = (float)idx / m_trailLength;          // 0 = 最新, 1 = 最旧
            float alpha = 1.0f - t * 0.9f;                 // 越旧越透明
            // 色相随时间变化，每个拖尾点偏移不同色相，形成彩虹渐变
            float hue = fmod(GetTime() * 180.0f + idx * 30.0f, 360.0f);
            Color trailColor = ColorFromHSV(hue, 1.0f, 1.0f);
            trailColor.a = (unsigned char)(alpha * 255);
            float trailRadius = m_radius * (0.3f + 0.7f * (1.0f - t)); // 越旧越小
            DrawCircleV(pos, trailRadius, trailColor);
            idx++;
        }
    }
    // 绘制当前球（亮白色，带光晕）
    DrawCircleV(m_position, m_radius, WHITE);
    DrawCircleV(m_position, m_radius + 2, ColorAlpha(WHITE, 0.3f));
}

void Ball::updateTrail() {
    if (!m_trailEnabled) return;
    m_trailPositions.push_front(m_position);
    while ((int)m_trailPositions.size() > m_trailLength) {
        m_trailPositions.pop_back();
    }
}

void Ball::bounceOffPaddle(const Rectangle& paddleRect, float maxAngle) {
    float hitPos = (m_position.x - paddleRect.x) / paddleRect.width;
    float angle = (hitPos - 0.5f) * maxAngle * DEG2RAD;
    float speed = sqrtf(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    float newVx = sinf(angle) * speed;
    float newVy = -cosf(angle) * speed;
    m_velocity = { newVx, newVy };
    if (m_velocity.y > 0) m_velocity.y = -m_velocity.y;

    float maxSpeed = ConfigLoader::getInstance().getBallBaseSpeed() * 1.5f;
    speed = sqrtf(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (speed > maxSpeed) {
        m_velocity.x = m_velocity.x / speed * maxSpeed;
        m_velocity.y = m_velocity.y / speed * maxSpeed;
    }
}

void Ball::bounceOffWall(int screenWidth, int screenHeight) {
    if (m_position.x - m_radius <= 0) {
        m_position.x = m_radius;
        m_velocity.x = -m_velocity.x;
    }
    if (m_position.x + m_radius >= screenWidth) {
        m_position.x = screenWidth - m_radius;
        m_velocity.x = -m_velocity.x;
    }
    if (m_position.y - m_radius <= 0) {
        m_position.y = m_radius;
        m_velocity.y = -m_velocity.y;
    }
}