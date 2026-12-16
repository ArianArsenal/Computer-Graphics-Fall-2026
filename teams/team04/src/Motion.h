// team04 - Cinema Multiplex
//
// Everything on the plot that moves (phase 2). All values that change over
// time live in MotionState. Only advanceMotion() changes them (from
// update(), with frame.dt); the draw functions only read them. reset() (F8)
// replaces the state with startMotion().

#pragma once

#include <vector>

#include "Anim.h"
#include "Particles.h"
#include "Scene.h"

namespace team04 {

struct MotionState {
    double time = 0.0;  // seconds since the zone started or F8

    // Entrance doors: they open by themselves when the visitor comes near
    // (or with key O), eased.
    Tween doors;  // opening angle in degrees, 0 = closed
    bool doorsOpen = false;     // held open with key O
    bool doorsWanted = false;   // the target they are moving to: open or closed

    // The hall's curtains open while the visitor is in the hall.
    Tween curtains;  // 0 = closed, 1 = open
    bool inHall = false;
    bool interiorShown = false;  // the lobby and hall can be seen this frame

    // The film reel on the landmark turns slowly.
    float reelDeg = 0.0f;

    // The valet car and the car-park barrier, on an 18 s cycle.
    float valetZ = 0.0f;         // the car's position along the aisle
    float valetWheelDeg = 0.0f;  // its wheels turn with the distance it drives
    float barrierDeg = 0.0f;     // 0 = down, 70 = up

    // The camera crane's joints (an animated hierarchy).
    CraneAngles crane;

    // Popcorn bursting out of the bucket on the kiosk.
    ParticleSystem popcorn;

    // Banners on the carpet lamps, swinging in the breeze (one per lamp).
    std::vector<Oscillator> bannerSwings;
    std::vector<float> bannerDeg;

    // The marquee and blade-sign bulbs: which third of them is lit.
    int chaseStep = 0;

    // The two searchlights sweep left and right, half a swing apart.
    std::vector<Oscillator> searchSweeps;
    std::vector<float> searchYawDeg;

    // The camera drone on its Bézier loop.
    float droneDistance = 0.0f;  // metres along the loop
    float rotorDeg = 0.0f;

    // Display toggles.
    bool showPath = false;      // key P: the drone's curve and control polygon
    bool showMidpoint = false;  // key M: the hand-computed B(0.5) of segment 0
};

MotionState startMotion(const Scene& scene);
void advanceMotion(MotionState& m, const Scene& scene, const citylab::Frame& frame);
void onMotionKey(MotionState& m, int key);
// night: 0 by day, 1 at night (the searchlights only show in the dark).
void drawMotion(const Scene& scene, const MotionState& m, float night);

}  // namespace team04
