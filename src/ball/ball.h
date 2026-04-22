#pragma once
#include <raylib.h>
#include <deque>

class Ball {
public:
    Ball(float radius, Color color, Vector2 position, Vector2 velocity);
    void update(float deltaTime);
    void draw() const;
    void setPosition(Vector2 pos) { m_position = pos; }
    void setVelocity(Vector2 vel) { m_velocity = vel; }
    Vector2 getPosition() const { return m_position; }
    Vector2 getVelocity() const { return m_velocity; }
    float getRadius() const { return m_radius; }
    Color getColor() const { return m_color; }
    void bounceOffPaddle(const Rectangle& paddleRect, float maxAngle);
    void bounceOffWall(int screenWidth, int screenHeight);
    Rectangle getRect() const { return { m_position.x - m_radius, m_position.y - m_radius, m_radius * 2, m_radius * 2 }; }

    // 拖尾配置
    void setTrailEnabled(bool enabled) { m_trailEnabled = enabled; }
    void setTrailLength(int length) { 
        m_trailLength = length;
        // 重新初始化拖尾队列，防止历史数据过多或过少
        m_trailPositions.clear();
        for (int i = 0; i < m_trailLength; ++i) {
            m_trailPositions.push_back(m_position);
        }
    }
    bool isTrailEnabled() const { return m_trailEnabled; }
    int getTrailLength() const { return m_trailLength; }

private:
    void updateTrail();

    float m_radius;
    Color m_color;
    Vector2 m_position;
    Vector2 m_velocity;

    bool m_trailEnabled;
    int m_trailLength;
    std::deque<Vector2> m_trailPositions;
};