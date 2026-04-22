#pragma once
#include <raylib.h>
#include <vector>
#include <memory>
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "powerupsystem.h"
#include "particle.h"

enum class GameState {
    MENU,
    SELECT_LEVEL,
    PLAYING,
    PAUSED,
    GAME_OVER,
    LEVEL_COMPLETE,
    VICTORY
};

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    void loadLevel(int level);
    void update(float deltaTime);
    void draw();
    void handleInput();
    void resetRound();
    void applyPowerUp(const std::string& type, float effectValue, float duration);
    void updatePowerUpEffects(float deltaTime);
    void checkCollisions();
    void spawnPowerUp(Vector2 position);
    void drawUI() const;

    int m_screenWidth, m_screenHeight;
    int m_targetFPS;
    GameState m_state;
    int m_currentLevel;
    int m_score;
    int m_lives;
    float m_globalTimeScale;

    std::unique_ptr<Paddle> m_paddle;
    std::vector<std::unique_ptr<Ball>> m_balls;
    std::vector<std::unique_ptr<Brick>> m_bricks;
    PowerUpSystem m_powerUpSystem;
    ParticleSystem m_particleSystem;          // 需要显式构造

    float m_paddleLengthTimer;
    float m_originalPaddleWidth;
    float m_slowTimer;
    float m_originalBallBaseSpeed;

    bool m_showLevelCompleteDialog;
    bool m_showGameOverDialog;
    bool m_showVictoryDialog;
};