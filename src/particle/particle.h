#pragma once
#include <raylib.h>
#include <vector>

struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float life;
    float maxLife;
};

class ParticleSystem {
public:
    ParticleSystem(int maxParticles);
    void emit(const Vector2& position, const Color& color, int count = 10);
    void update(float deltaTime);
    void draw() const;
    void clear();

private:
    std::vector<Particle> m_particles;
    int m_maxParticles;
};