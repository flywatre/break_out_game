#include "particle.h"
#include <cstdlib>
#include <cmath>

ParticleSystem::ParticleSystem(int maxParticles) : m_maxParticles(maxParticles) {
    m_particles.reserve(maxParticles);
}

void ParticleSystem::emit(const Vector2& position, const Color& color, int count) {
    for (int i = 0; i < count && (int)m_particles.size() < m_maxParticles; ++i) {
        Particle p;
        p.position = position;
        float angle = (rand() % 360) * DEG2RAD;
        float speed = 50 + rand() % 150;
        p.velocity = { cosf(angle) * speed, sinf(angle) * speed };
        p.color = color;
        p.maxLife = 0.3f + (rand() % 50) / 100.0f;
        p.life = p.maxLife;
        m_particles.push_back(p);
    }
}

void ParticleSystem::update(float deltaTime) {
    for (auto it = m_particles.begin(); it != m_particles.end(); ) {
        it->life -= deltaTime;
        if (it->life <= 0.0f) {
            it = m_particles.erase(it);
        } else {
            it->position.x += it->velocity.x * deltaTime;
            it->position.y += it->velocity.y * deltaTime;
            ++it;
        }
    }
}

void ParticleSystem::draw() const {
    for (const auto& p : m_particles) {
        float alpha = p.life / p.maxLife;
        DrawCircleV(p.position, 2.0f, ColorAlpha(p.color, alpha));
    }
}

void ParticleSystem::clear() {
    m_particles.clear();
}