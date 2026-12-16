// team04 - Cinema Multiplex
//
// Popcorn bursting out of the giant bucket on the kiosk: a particle system
// (slide 17), moved with Euler steps.
//
// Each frame, for every particle:   a = g - k v      (gravity and air drag)
//                                   v = v + a dt
//                                   p = p + v dt
// A particle lives a random time; when it dies (or lands) it is born again
// at the bucket with a new random direction, speed and life, so the number
// of particles never changes.

#pragma once

#include <random>
#include <vector>

#include <glm/glm.hpp>

namespace team04 {

struct Particle {
    glm::vec3 position{0.0f};
    glm::vec3 velocity{0.0f};
    float age = 0.0f;   // seconds since it was born
    float life = 1.0f;  // seconds it lives
};

struct ParticleSystem {
    std::vector<Particle> particles;
    std::mt19937 random;
    glm::vec3 emitter{0.0f};  // the bucket's mouth, in plot coordinates
    glm::vec3 roofMin{0.0f}, roofMax{0.0f};  // the kiosk roof: popcorn that falls on it lands there

    // count particles at the emitter, already spread over their lives; the
    // same seed gives the same start (for F8).
    void start(const glm::vec3& emitterPosition, int count, unsigned seed);
    void advance(float dt);

private:
    void respawn(Particle& p);
    bool landed(const Particle& p) const;
};

// Kernels grow as they pop and turn from yellow to white with age.
void drawParticles(const ParticleSystem& system);

}  // namespace team04
