#include "brick.h"

Brick::Brick(Rectangle rect, int hitPoints, Color color)
    : m_rect(rect), m_hitPoints(hitPoints), m_color(color) {}

bool Brick::hit() {
    if (m_hitPoints > 0) {
        m_hitPoints--;
        return m_hitPoints == 0;
    }
    return false;
}

void Brick::draw() const {
    if (!isDestroyed()) {
        DrawRectangleRec(m_rect, m_color);
        DrawRectangleLinesEx(m_rect, 1, LIGHTGRAY);
        if (m_hitPoints > 1) {
            char text[2] = { char('0' + m_hitPoints), 0 };
            int fontSize = 16;
            Vector2 textSize = MeasureTextEx(GetFontDefault(), text, fontSize, 1);
            DrawText(text, m_rect.x + m_rect.width/2 - textSize.x/2, m_rect.y + m_rect.height/2 - fontSize/2, fontSize, WHITE);
        }
    }
}

Color Brick::getColor() const {
    return m_color;
}