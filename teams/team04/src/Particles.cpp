// team04 - Cinema Multiplex

#include "Particles.h"

#include <cmath>

#include "Anim.h"
#include "Parts.h"

namespace team04 {

namespace {

constexpr float kGravity = 9.81f;         // m/s^2, down
constexpr float kDrag = 1.2f;             // 1/s: popcorn is light, the air slows it
constexpr float kConeHalfAngleDeg = 35.0f;  // directions within 35 degrees of straight up
constexpr float kSpeedMin = 4.0f, kSpeedMax = 6.0f;  // m/s
constexpr float kLifeMin = 1.4f, kLifeMax = 2.4f;    // s
constexpr float kMouthRadius = 0.5f;      // born anywhere on the bucket's mouth
constexpr float kPreRollStep = 0.05f;     // s, to spread the particles out at the start

constexpr float kKernelSize = 0.05f, kPoppedSize = 0.14f;  // m
constexpr float kPopSeconds = 0.3f;    // a kernel pops in its first 0.3 s
constexpr float kWhitenSeconds = 0.5f;
const glm::vec3 kKernelColour{0.95f, 0.78f, 0.25f};
const glm::vec3 kPoppedColour{1.00f, 0.97f, 0.88f};

constexpr float kTwoPi = 6.28318530718f;

float uniform(std::mt19937& random, float lo, float hi) {
    return std::uniform_real_distribution<float>(lo, hi)(random);
}

}  // namespace

void ParticleSystem::start(const glm::vec3& emitterPosition, int count, unsigned seed) {
    emitter = emitterPosition;
    random.seed(seed);
    particles.assign(count, Particle{});
    for (Particle& p : particles) {
        respawn(p);
        // Spread them out: let each one already have lived part of its life.
        const float preRoll = uniform(random, 0.0f, p.life);
        for (float t = 0.0f; t < preRoll; t += kPreRollStep) {
            const glm::vec3 a{-kDrag * p.velocity.x, -kGravity - kDrag * p.velocity.y, -kDrag * p.velocity.z};
            p.velocity += a * kPreRollStep;
            p.position += p.velocity * kPreRollStep;
            p.age += kPreRollStep;
        }
        if (p.age >= p.life || landed(p)) respawn(p);
    }
}

void ParticleSystem::respawn(Particle& p) {
    // A random direction inside a cone around +y, a random speed and life.
    const float azimuth = uniform(random, 0.0f, kTwoPi);
    const float tilt = glm::radians(uniform(random, 0.0f, kConeHalfAngleDeg));
    const glm::vec3 direction{std::sin(tilt) * std::cos(azimuth), std::cos(tilt), std::sin(tilt) * std::sin(azimuth)};
    const float r = kMouthRadius * std::sqrt(uniform(random, 0.0f, 1.0f));
    const float spot = uniform(random, 0.0f, kTwoPi);
    p.position = emitter + glm::vec3{r * std::cos(spot), 0.0f, r * std::sin(spot)};
    p.velocity = direction * uniform(random, kSpeedMin, kSpeedMax);
    p.age = 0.0f;
    p.life = uniform(random, kLifeMin, kLifeMax);
}

bool ParticleSystem::landed(const Particle& p) const {
    if (p.velocity.y > 0.0f) return false;  // still going up
    const bool overRoof = p.position.x > roofMin.x && p.position.x < roofMax.x &&
                          p.position.z > roofMin.z && p.position.z < roofMax.z;
    return p.position.y < (overRoof ? roofMax.y : 0.0f);
}

void ParticleSystem::advance(float dt) {
    for (Particle& p : particles) {
        // Euler: acceleration from the forces now, then velocity, then position.
        const glm::vec3 a = glm::vec3{0.0f, -kGravity, 0.0f} - kDrag * p.velocity;
        p.velocity += a * dt;
        p.position += p.velocity * dt;
        p.age += dt;
        if (p.age >= p.life || landed(p)) respawn(p);  // reuse it: the count stays the same
    }
}

void drawParticles(const ParticleSystem& system) {
    for (const Particle& p : system.particles) {
        const float size = kKernelSize + (kPoppedSize - kKernelSize) * smoothstep(p.age / kPopSeconds);
        const glm::vec3 c = glm::mix(kKernelColour, kPoppedColour, smoothstep(p.age / kWhitenSeconds));
        glColor3f(c.r, c.g, c.b);
        glPushMatrix();
        glTranslatef(p.position.x, p.position.y - size / 2.0f, p.position.z);
        drawBlock(size, size, size);
        glPopMatrix();
    }
}

}  // namespace team04
