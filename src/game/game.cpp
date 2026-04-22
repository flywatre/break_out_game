#include "game.h"
#include "configloader.h"
#include "powerupfactory.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <fstream>

Game::Game()
    : m_state(GameState::MENU),
      m_currentLevel(1),
      m_score(0),
      m_lives(0),
      m_globalTimeScale(1.0f),
      m_particleSystem(ConfigLoader::getInstance().getMaxParticles()),
      m_paddleLengthTimer(0.0f),
      m_originalPaddleWidth(0.0f),
      m_slowTimer(0.0f),
      m_originalBallBaseSpeed(0.0f),
      m_showLevelCompleteDialog(false),
      m_showGameOverDialog(false),
      m_showVictoryDialog(false) {
    auto& cfg = ConfigLoader::getInstance();
    m_screenWidth = cfg.getScreenWidth();
    m_screenHeight = cfg.getScreenHeight();
    m_targetFPS = cfg.getTargetFPS();
    srand(static_cast<unsigned>(time(nullptr)));
}

Game::~Game() = default;

void Game::run() {
    InitWindow(m_screenWidth, m_screenHeight, ConfigLoader::getInstance().getWindowTitle().c_str());
    SetTargetFPS(m_targetFPS);

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        handleInput();
        update(deltaTime);
        draw();
    }
    CloseWindow();
}

void Game::handleInput() {
    if (m_state == GameState::MENU) {
        if (IsKeyPressed(KEY_ONE)) {
            m_currentLevel = 1;
            loadLevel(m_currentLevel);
            m_state = GameState::PLAYING;
        } else if (IsKeyPressed(KEY_TWO)) {
            m_currentLevel = 2;
            loadLevel(m_currentLevel);
            m_state = GameState::PLAYING;
        } else if (IsKeyPressed(KEY_ESCAPE)) {
            CloseWindow();
        }
    } else if (m_state == GameState::SELECT_LEVEL) {
        if (IsKeyPressed(KEY_ONE)) { m_currentLevel = 1; loadLevel(1); m_state = GameState::PLAYING; }
        else if (IsKeyPressed(KEY_TWO)) { m_currentLevel = 2; loadLevel(2); m_state = GameState::PLAYING; }
        else if (IsKeyPressed(KEY_ESCAPE)) m_state = GameState::MENU;
    } else if (m_state == GameState::PLAYING) {
        if (IsKeyPressed(KEY_P)) m_state = GameState::PAUSED;
        if (IsKeyPressed(KEY_SPACE) && m_balls.empty()) resetRound();
    } else if (m_state == GameState::PAUSED) {
        if (IsKeyPressed(KEY_P)) m_state = GameState::PLAYING;
        if (IsKeyPressed(KEY_ESCAPE)) m_state = GameState::MENU;
    } else if (m_state == GameState::LEVEL_COMPLETE) {
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
            m_showLevelCompleteDialog = false;
            m_currentLevel++;
            if (m_currentLevel > 2) {
                m_state = GameState::VICTORY;
                m_showVictoryDialog = true;
            } else {
                loadLevel(m_currentLevel);
                m_state = GameState::PLAYING;
            }
        }
    } else if (m_state == GameState::GAME_OVER) {
        if (IsKeyPressed(KEY_SPACE)) {
            m_state = GameState::MENU;
            m_showGameOverDialog = false;
        }
    } else if (m_state == GameState::VICTORY) {
        if (IsKeyPressed(KEY_SPACE)) {
            m_state = GameState::MENU;
            m_showVictoryDialog = false;
        }
    }
}

void Game::update(float deltaTime) {
    if (m_state != GameState::PLAYING) return;

    float scaledDelta = deltaTime * m_globalTimeScale;

    updatePowerUpEffects(deltaTime);

    m_paddle->update(scaledDelta, m_screenWidth);

    for (auto& ball : m_balls) {
        ball->update(scaledDelta);
        ball->bounceOffWall(m_screenWidth, m_screenHeight);
    }

    m_balls.erase(std::remove_if(m_balls.begin(), m_balls.end(),
        [this](const auto& ball) { return ball->getPosition().y + ball->getRadius() > m_screenHeight; }),
        m_balls.end());

    if (m_balls.empty()) {
        m_lives--;
        if (m_lives <= 0) {
            m_state = GameState::GAME_OVER;
            m_showGameOverDialog = true;
            return;
        } else {
            resetRound();
        }
    }

    m_powerUpSystem.update(scaledDelta);

    for (auto& pup : m_powerUpSystem.getPowerUps()) {
        if (pup->isActive() && CheckCollisionRecs(pup->getRect(), m_paddle->getRect())) {
            applyPowerUp(pup->getType(), pup->getEffectValue(), pup->getDuration());
            pup->deactivate();
        }
    }
    m_powerUpSystem.clearInactive();

    checkCollisions();
    m_particleSystem.update(scaledDelta);
}

void Game::checkCollisions() {
    for (auto& ball : m_balls) {
        if (CheckCollisionCircleRec(ball->getPosition(), ball->getRadius(), m_paddle->getRect())) {
            float maxAngle = ConfigLoader::getInstance().getBallMaxBounceAngle();
            ball->bounceOffPaddle(m_paddle->getRect(), maxAngle);
            ball->setPosition({ ball->getPosition().x, m_paddle->getRect().y - ball->getRadius() });
        }
    }

    for (auto& ball : m_balls) {
        for (auto it = m_bricks.begin(); it != m_bricks.end(); ) {
            if ((*it)->isDestroyed()) {
                ++it;
                continue;
            }
            if (CheckCollisionCircleRec(ball->getPosition(), ball->getRadius(), (*it)->getRect())) {
                Rectangle brickRect = (*it)->getRect();
                Vector2 ballPos = ball->getPosition();
                float overlapLeft = (ballPos.x + ball->getRadius()) - brickRect.x;
                float overlapRight = (brickRect.x + brickRect.width) - (ballPos.x - ball->getRadius());
                float overlapTop = (ballPos.y + ball->getRadius()) - brickRect.y;
                float overlapBottom = (brickRect.y + brickRect.height) - (ballPos.y - ball->getRadius());
                bool fromLeft = overlapLeft < overlapRight && overlapLeft < overlapTop && overlapLeft < overlapBottom;
                bool fromRight = overlapRight < overlapLeft && overlapRight < overlapTop && overlapRight < overlapBottom;
                bool fromTop = overlapTop < overlapLeft && overlapTop < overlapRight && overlapTop < overlapBottom;
                if (fromLeft || fromRight) ball->setVelocity({ -ball->getVelocity().x, ball->getVelocity().y });
                else ball->setVelocity({ ball->getVelocity().x, -ball->getVelocity().y });

                bool destroyed = (*it)->hit();
                if (destroyed) {
                    int points = ((*it)->getHitPoints() == 0) ?
                        ConfigLoader::getInstance().getScorePerNormalBrick() :
                        ConfigLoader::getInstance().getScorePerHardBrick();
                    m_score += points;
                    Vector2 brickCenter = { brickRect.x + brickRect.width/2, brickRect.y + brickRect.height/2 };
                    m_particleSystem.emit(brickCenter, (*it)->getColor(), 15);
                    float prob = ConfigLoader::getInstance().getPowerUpDropProbability();
                    if ((rand() % 100) / 100.0f < prob) {
                        spawnPowerUp(brickCenter);
                    }
                    it = m_bricks.erase(it);
                } else {
                    ++it;
                }
                break;
            } else {
                ++it;
            }
        }
    }

    if (m_bricks.empty()) {
        m_state = GameState::LEVEL_COMPLETE;
        m_showLevelCompleteDialog = true;
    }
}

void Game::spawnPowerUp(Vector2 position) {
    auto powerup = PowerUpFactory::createRandomPowerUp(position);
    if (powerup) m_powerUpSystem.addPowerUp(std::move(powerup));
}

void Game::applyPowerUp(const std::string& type, float effectValue, float duration) {
    if (type == "length") {
        m_originalPaddleWidth = m_paddle->getWidth();
        m_paddle->setWidth(m_originalPaddleWidth + effectValue);
        m_paddleLengthTimer = duration;
    } else if (type == "multiball") {
        std::vector<std::unique_ptr<Ball>> newBalls;
        auto& cfg = ConfigLoader::getInstance();
        bool trailEnabled = cfg.getBallTrailEnabled();
        int trailLength = cfg.getBallTrailLength();
        for (auto& ball : m_balls) {
            Vector2 pos = ball->getPosition();
            float speed = sqrtf(ball->getVelocity().x * ball->getVelocity().x + ball->getVelocity().y * ball->getVelocity().y);
            for (int i = 0; i < 2; ++i) {
                float angle = (rand() % 120 - 60) * DEG2RAD;
                float newVx = sinf(angle) * speed;
                float newVy = -cosf(angle) * speed;
                auto newBall = std::make_unique<Ball>(ball->getRadius(), ball->getColor(), pos, Vector2{newVx, newVy});
                newBall->setTrailEnabled(trailEnabled);
                newBall->setTrailLength(trailLength);
                newBalls.push_back(std::move(newBall));
            }
        }
        for (auto& nb : newBalls) {
            m_balls.push_back(std::move(nb));
        }
    } else if (type == "slow") {
        m_globalTimeScale = effectValue;
        m_slowTimer = duration;
    }
}

void Game::updatePowerUpEffects(float deltaTime) {
    if (m_paddleLengthTimer > 0) {
        m_paddleLengthTimer -= deltaTime;
        if (m_paddleLengthTimer <= 0) {
            m_paddle->setWidth(m_originalPaddleWidth);
        }
    }
    if (m_slowTimer > 0) {
        m_slowTimer -= deltaTime;
        if (m_slowTimer <= 0) {
            m_globalTimeScale = 1.0f;
        }
    }
}

void Game::resetRound() {
    auto& cfg = ConfigLoader::getInstance();
    m_balls.clear();
    Vector2 ballPos = {
        m_paddle->getRect().x + m_paddle->getRect().width/2,
        m_paddle->getRect().y - cfg.getBallRadius() - cfg.getPaddleBallStartYOffset()
    };
    Vector2 ballVel = { cfg.getBallInitialSpeedX(), cfg.getBallInitialSpeedY() };
    auto ball = std::make_unique<Ball>(cfg.getBallRadius(), cfg.getBallColor(), ballPos, ballVel);
    ball->setTrailEnabled(cfg.getBallTrailEnabled());
    ball->setTrailLength(cfg.getBallTrailLength());
    m_balls.push_back(std::move(ball));
    if (m_paddleLengthTimer > 0) {
        m_paddle->setWidth(m_originalPaddleWidth);
        m_paddleLengthTimer = 0;
    }
    m_globalTimeScale = 1.0f;
    m_slowTimer = 0;
}

void Game::loadLevel(int level) {
    auto& cfg = ConfigLoader::getInstance();
    std::string filename = "data/config/level_" + std::to_string(level) + ".json";
    std::ifstream file(filename);
    nlohmann::json levelData;
    if (file.is_open()) {
        file >> levelData;
    } else {
        levelData["rows"] = cfg.getBrickRows();
        levelData["cols"] = cfg.getBrickCols();
        levelData["bricks"] = nlohmann::json::array();
        for (int i = 0; i < cfg.getBrickRows(); ++i) {
            std::vector<int> row(cfg.getBrickCols(), 1);
            if (i % 2 == 1) row.assign(cfg.getBrickCols(), 2);
            levelData["bricks"].push_back(row);
        }
    }

    int rows = levelData.value("rows", cfg.getBrickRows());
    int cols = levelData.value("cols", cfg.getBrickCols());
    auto bricksLayout = levelData["bricks"];
    float brickHeight = cfg.getBrickHeight();
    float spacing = cfg.getBrickSpacing();
    float startY = cfg.getBrickStartY();
    float totalWidth = m_screenWidth - spacing * (cols + 1);
    float brickWidth = totalWidth / cols;
    std::vector<Color> colors = cfg.getBrickColors();

    m_bricks.clear();
    for (int row = 0; row < rows && row < (int)bricksLayout.size(); ++row) {
        auto& rowData = bricksLayout[row];
        for (int col = 0; col < cols && col < (int)rowData.size(); ++col) {
            int type = rowData[col];
            int hitPoints = (type == 2) ? cfg.getHardBrickHitPoints() : 1;
            float x = spacing + col * (brickWidth + spacing);
            float y = startY + row * (brickHeight + spacing);
            Rectangle rect = { x, y, brickWidth, brickHeight };
            Color color = colors[row % colors.size()];
            m_bricks.push_back(std::make_unique<Brick>(rect, hitPoints, color));
        }
    }

    m_score = 0;
    m_lives = cfg.getInitialLives();
    m_powerUpSystem.getPowerUps().clear();
    m_particleSystem.clear();

    float paddleWidth = cfg.getPaddleWidth();
    float paddleHeight = cfg.getPaddleHeight();
    m_paddle = std::make_unique<Paddle>(paddleWidth, paddleHeight, cfg.getPaddleColor(), cfg.getPaddleSpeed(),
                                        m_screenWidth, m_screenHeight, cfg.getPaddleYOffsetFromBottom());
    resetRound();
    m_originalPaddleWidth = paddleWidth;
    m_originalBallBaseSpeed = cfg.getBallBaseSpeed();
}

void Game::draw() {
    BeginDrawing();
    ClearBackground(ConfigLoader::getInstance().getBackgroundColor());

    if (m_state == GameState::MENU) {
        DrawText("BREAKOUT", m_screenWidth/2 - MeasureText("BREAKOUT", 40)/2, 100, 40, WHITE);
        DrawText("Press 1 for Level 1", m_screenWidth/2 - MeasureText("Press 1 for Level 1", 20)/2, 200, 20, LIGHTGRAY);
        DrawText("Press 2 for Level 2", m_screenWidth/2 - MeasureText("Press 2 for Level 2", 20)/2, 240, 20, LIGHTGRAY);
        DrawText("ESC to quit", m_screenWidth/2 - MeasureText("ESC to quit", 20)/2, 500, 20, LIGHTGRAY);
    } else if (m_state == GameState::SELECT_LEVEL) {
        DrawText("Select Level (1-2)", m_screenWidth/2 - MeasureText("Select Level (1-2)", 30)/2, 200, 30, WHITE);
    } else {
        m_paddle->draw();
        for (auto& ball : m_balls) ball->draw();
        for (auto& brick : m_bricks) brick->draw();
        m_powerUpSystem.draw();
        m_particleSystem.draw();
        drawUI();

        if (m_state == GameState::PAUSED) {
            DrawRectangle(0, 0, m_screenWidth, m_screenHeight, ColorAlpha(BLACK, 0.7f));
            DrawText("PAUSED", m_screenWidth/2 - MeasureText("PAUSED", 40)/2, m_screenHeight/2, 40, WHITE);
            DrawText("Press P to resume, ESC to menu", m_screenWidth/2 - MeasureText("Press P to resume, ESC to menu", 20)/2, m_screenHeight/2+60, 20, LIGHTGRAY);
        }
        if (m_showLevelCompleteDialog) {
            DrawRectangle(0, 0, m_screenWidth, m_screenHeight, ColorAlpha(BLACK, 0.7f));
            DrawText("LEVEL COMPLETE!", m_screenWidth/2 - MeasureText("LEVEL COMPLETE!", 30)/2, m_screenHeight/2 - 40, 30, GREEN);
            DrawText("Press SPACE to continue", m_screenWidth/2 - MeasureText("Press SPACE to continue", 20)/2, m_screenHeight/2 + 20, 20, WHITE);
        }
        if (m_showGameOverDialog && m_state == GameState::GAME_OVER) {
            DrawRectangle(0, 0, m_screenWidth, m_screenHeight, ColorAlpha(BLACK, 0.7f));
            DrawText("GAME OVER", m_screenWidth/2 - MeasureText("GAME OVER", 40)/2, m_screenHeight/2 - 40, 40, RED);
            DrawText("Press SPACE to return to menu", m_screenWidth/2 - MeasureText("Press SPACE to return to menu", 20)/2, m_screenHeight/2 + 20, 20, WHITE);
        }
        if (m_state == GameState::VICTORY) {
            DrawRectangle(0, 0, m_screenWidth, m_screenHeight, ColorAlpha(BLACK, 0.7f));
            DrawText("YOU WIN!", m_screenWidth/2 - MeasureText("YOU WIN!", 50)/2, m_screenHeight/2 - 50, 50, YELLOW);
            DrawText("Press SPACE to return to menu", m_screenWidth/2 - MeasureText("Press SPACE to return to menu", 20)/2, m_screenHeight/2 + 30, 20, WHITE);
        }
    }

    EndDrawing();
}

void Game::drawUI() const {
    auto& cfg = ConfigLoader::getInstance();
    DrawText(TextFormat("Score: %d", m_score), 10, 10, 20, cfg.getScoreTextColor());
    DrawText(TextFormat("Lives: %d", m_lives), 10, 40, 20, cfg.getScoreTextColor());
    DrawText(TextFormat("Level: %d", m_currentLevel), 10, 70, 20, cfg.getInfoTextColor());
    if (m_paddleLengthTimer > 0) {
        DrawText(TextFormat("Length: %.1f", m_paddleLengthTimer), m_screenWidth - 120, 10, 20, GREEN);
    }
    if (m_slowTimer > 0) {
        DrawText(TextFormat("Slow: %.1f", m_slowTimer), m_screenWidth - 120, 40, 20, BLUE);
    }
}