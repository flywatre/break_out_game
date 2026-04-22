#pragma once
#include "json.hpp"
#include <string>
#include <vector>
#include <raylib.h>

class ConfigLoader {
public:
    static ConfigLoader& getInstance();
    bool load(const std::string& filepath);

    // Window
    int getScreenWidth() const;
    int getScreenHeight() const;
    std::string getWindowTitle() const;
    int getTargetFPS() const;
    int getMaxParticles() const;

    // Ball
    float getBallRadius() const;
    Color getBallColor() const;
    float getBallInitialSpeedX() const;
    float getBallInitialSpeedY() const;
    float getBallMaxBounceAngle() const;
    float getBallBaseSpeed() const;
    bool getBallTrailEnabled() const;
    int getBallTrailLength() const;

    // Paddle
    float getPaddleWidth() const;
    float getPaddleHeight() const;
    Color getPaddleColor() const;
    float getPaddleSpeed() const;
    float getPaddleYOffsetFromBottom() const;
    float getPaddleBallStartYOffset() const;

    // Bricks
    int getBrickRows() const;
    int getBrickCols() const;
    float getBrickHeight() const;
    float getBrickSpacing() const;
    float getBrickStartY() const;
    std::vector<Color> getBrickColors() const;

    // Game
    int getScorePerNormalBrick() const;
    int getScorePerHardBrick() const;
    int getHardBrickHitPoints() const;
    Color getBackgroundColor() const;
    Color getScoreTextColor() const;
    Color getWinTextColor() const;
    Color getLoseTextColor() const;
    Color getInfoTextColor() const;
    int getInitialLives() const;

    // PowerUps
    float getPowerUpSize() const;
    float getPowerUpSpeed() const;
    float getPowerUpDropProbability() const;
    struct PowerUpType {
        std::string name;
        Color color;
        float duration;
        float effectValue;
    };
    std::vector<PowerUpType> getPowerUpTypes() const;

private:
    ConfigLoader() = default;
    nlohmann::json m_config;
};