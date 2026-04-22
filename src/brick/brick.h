#pragma once
#include <raylib.h>

class Brick {
public:
    Brick(Rectangle rect, int hitPoints, Color color);
    bool hit();  // returns true if destroyed
    void draw() const;
    Rectangle getRect() const { return m_rect; }
    bool isDestroyed() const { return m_hitPoints <= 0; }
    int getHitPoints() const { return m_hitPoints; }
    Color getColor() const;

private:
    Rectangle m_rect;
    int m_hitPoints;
    Color m_color;
};