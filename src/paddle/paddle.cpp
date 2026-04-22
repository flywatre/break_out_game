#include "paddle.h"

Paddle::Paddle(float width, float height, Color color, float speed, float screenWidth, float screenHeight, float yOffsetFromBottom)
    : m_color(color), m_speed(speed), m_screenWidth(screenWidth), m_screenHeight(screenHeight), m_yOffsetFromBottom(yOffsetFromBottom) {
    resetPosition(screenWidth, screenHeight, yOffsetFromBottom);
    m_rect.height = height;
    m_rect.width = width;
}

void Paddle::update(float deltaTime, int screenWidth) {
    if (IsKeyDown(KEY_LEFT)) m_rect.x -= m_speed * deltaTime;
    if (IsKeyDown(KEY_RIGHT)) m_rect.x += m_speed * deltaTime;
    if (m_rect.x < 0) m_rect.x = 0;
    if (m_rect.x + m_rect.width > screenWidth) m_rect.x = screenWidth - m_rect.width;
}

void Paddle::draw() const {
    DrawRectangleRec(m_rect, m_color);
}

void Paddle::resetPosition(float screenWidth, float screenHeight, float yOffsetFromBottom) {
    m_rect.x = (screenWidth - m_rect.width) / 2;
    m_rect.y = screenHeight - yOffsetFromBottom;
}