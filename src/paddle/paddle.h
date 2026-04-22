#pragma once
#include <raylib.h>

class Paddle {
public:
    Paddle(float width, float height, Color color, float speed, float screenWidth, float screenHeight, float yOffsetFromBottom);
    void update(float deltaTime, int screenWidth);
    void draw() const;
    Rectangle getRect() const { return m_rect; }
    void setWidth(float width) { m_rect.width = width; }
    float getWidth() const { return m_rect.width; }
    void resetPosition(float screenWidth, float screenHeight, float yOffsetFromBottom);

private:
    Rectangle m_rect;
    Color m_color;
    float m_speed;
    float m_screenWidth;
    float m_screenHeight;
    float m_yOffsetFromBottom;
};