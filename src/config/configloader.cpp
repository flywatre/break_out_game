#include "configloader.h"
#include <fstream>
#include <iostream>

ConfigLoader& ConfigLoader::getInstance() {
    static ConfigLoader instance;
    return instance;
}

bool ConfigLoader::load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open config file: " << filepath << std::endl;
        return false;
    }
    try {
        file >> m_config;
    } catch (const std::exception& e) {
        std::cerr << "JSON parse error: " << e.what() << std::endl;
        return false;
    }
    return true;
}

int ConfigLoader::getScreenWidth() const { return m_config.value("screenWidth", 800); }
int ConfigLoader::getScreenHeight() const { return m_config.value("screenHeight", 600); }
std::string ConfigLoader::getWindowTitle() const { return m_config.value("windowTitle", "Breakout"); }
int ConfigLoader::getTargetFPS() const { return m_config.value("targetFPS", 60); }
int ConfigLoader::getMaxParticles() const { return m_config.value("maxParticles", 200); }

float ConfigLoader::getBallRadius() const { return m_config["ball"].value("radius", 8.0f); }
Color ConfigLoader::getBallColor() const {
    auto& a = m_config["ball"]["color"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return WHITE;
}
float ConfigLoader::getBallInitialSpeedX() const { return m_config["ball"].value("initialSpeedX", 200.0f); }
float ConfigLoader::getBallInitialSpeedY() const { return m_config["ball"].value("initialSpeedY", -200.0f); }
float ConfigLoader::getBallMaxBounceAngle() const { return m_config["ball"].value("maxBounceAngle", 75.0f); }
float ConfigLoader::getBallBaseSpeed() const { return m_config["ball"].value("baseSpeed", 400.0f); }
bool ConfigLoader::getBallTrailEnabled() const { return m_config["ball"].value("trailEnabled", true); }
int ConfigLoader::getBallTrailLength() const { return m_config["ball"].value("trailLength", 12); }

float ConfigLoader::getPaddleWidth() const { return m_config["paddle"].value("width", 120.0f); }
float ConfigLoader::getPaddleHeight() const { return m_config["paddle"].value("height", 15.0f); }
Color ConfigLoader::getPaddleColor() const {
    auto& a = m_config["paddle"]["color"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return LIGHTGRAY;
}
float ConfigLoader::getPaddleSpeed() const { return m_config["paddle"].value("speed", 500.0f); }
float ConfigLoader::getPaddleYOffsetFromBottom() const { return m_config["paddle"].value("yOffsetFromBottom", 40.0f); }
float ConfigLoader::getPaddleBallStartYOffset() const { return m_config["paddle"].value("ballStartYOffset", 100.0f); }

int ConfigLoader::getBrickRows() const { return m_config["bricks"].value("rows", 5); }
int ConfigLoader::getBrickCols() const { return m_config["bricks"].value("cols", 8); }
float ConfigLoader::getBrickHeight() const { return m_config["bricks"].value("height", 20.0f); }
float ConfigLoader::getBrickSpacing() const { return m_config["bricks"].value("spacing", 4.0f); }
float ConfigLoader::getBrickStartY() const { return m_config["bricks"].value("startY", 50.0f); }
std::vector<Color> ConfigLoader::getBrickColors() const {
    std::vector<Color> colors;
    for (auto& arr : m_config["bricks"]["colors"]) {
        if (arr.size() >= 4) {
            colors.push_back(Color{(unsigned char)arr[0], (unsigned char)arr[1], (unsigned char)arr[2], (unsigned char)arr[3]});
        } else {
            colors.push_back(WHITE);
        }
    }
    return colors;
}

int ConfigLoader::getScorePerNormalBrick() const { return m_config["game"].value("scorePerNormalBrick", 10); }
int ConfigLoader::getScorePerHardBrick() const { return m_config["game"].value("scorePerHardBrick", 20); }
int ConfigLoader::getHardBrickHitPoints() const { return m_config["game"].value("hardBrickHitPoints", 2); }
Color ConfigLoader::getBackgroundColor() const {
    auto& a = m_config["game"]["backgroundColor"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return BLACK;
}
Color ConfigLoader::getScoreTextColor() const {
    auto& a = m_config["game"]["scoreTextColor"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return WHITE;
}
Color ConfigLoader::getWinTextColor() const {
    auto& a = m_config["game"]["winTextColor"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return GREEN;
}
Color ConfigLoader::getLoseTextColor() const {
    auto& a = m_config["game"]["loseTextColor"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return RED;
}
Color ConfigLoader::getInfoTextColor() const {
    auto& a = m_config["game"]["infoTextColor"];
    if (a.size() >= 4) {
        return Color{(unsigned char)a[0], (unsigned char)a[1], (unsigned char)a[2], (unsigned char)a[3]};
    }
    return GRAY;
}
int ConfigLoader::getInitialLives() const { return m_config["game"].value("initialLives", 3); }

float ConfigLoader::getPowerUpSize() const { return m_config["powerups"].value("size", 20.0f); }
float ConfigLoader::getPowerUpSpeed() const { return m_config["powerups"].value("speed", 150.0f); }
float ConfigLoader::getPowerUpDropProbability() const { return m_config["powerups"].value("dropProbability", 0.3f); }
std::vector<ConfigLoader::PowerUpType> ConfigLoader::getPowerUpTypes() const {
    std::vector<PowerUpType> types;
    for (auto& t : m_config["powerups"]["types"]) {
        PowerUpType p;
        p.name = t.value("name", "");
        auto& col = t["color"];
        if (col.size() >= 4) {
            p.color = Color{(unsigned char)col[0], (unsigned char)col[1], (unsigned char)col[2], (unsigned char)col[3]};
        } else {
            p.color = WHITE;
        }
        p.duration = t.value("duration", -1.0f);
        p.effectValue = t.value("effectValue", 0.0f);
        types.push_back(p);
    }
    return types;
}