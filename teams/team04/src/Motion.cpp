// team04 - Cinema Multiplex
//
// The moving parts of the plot: how each one advances with time, and how
// it is drawn from the state.

#include "Motion.h"

#include <cmath>

namespace team04 {

using namespace citylab;

namespace {

// --- Speeds and timings, in seconds, degrees and metres -------------------

constexpr float kDoorsOpenDeg = 70.0f;
constexpr float kDoorsSeconds = 1.5f;

constexpr float kReelDegPerSecond = 36.0f;  // 6 turns a minute

// The valet car's cycle. The barrier lifts before the car reaches it
// (anticipation) and drops once it has passed; the car drives in, waits,
// and backs out.
constexpr float kValetCycle = 18.0f;
constexpr float kBarrierUpDeg = 70.0f;
constexpr float kBarrierSeconds = 1.5f;
constexpr float kDriveSeconds = 5.0f;
constexpr float kBarrierUpIn = 0.0f, kDriveIn = 1.0f, kBarrierDownIn = 6.0f;
constexpr float kBarrierUpOut = 9.0f, kDriveOut = 10.0f, kBarrierDownOut = 15.0f;
const Rgb kValetPaint{0.10f, 0.10f, 0.12f};

constexpr float kDroneSpeed = 6.0f;            // metres per second along the loop
constexpr float kRotorDegPerSecond = 1800.0f;  // 5 turns a second
constexpr float kDroneScale = 1.6f;

constexpr float kChaseStepsPerSecond = 6.0f;

constexpr float kSearchSweepDeg = 35.0f;    // each beam swings 35 degrees each way ...
constexpr float kSearchPeriod = 9.0f;       // ... every 9 s
constexpr float kSearchTiltDeg = 20.0f;     // from straight up, towards the street
constexpr float kBeamLength = 22.0f;        // ends at y ~ 34 m: inside the plot's 40 m
constexpr float kBeamAlpha = 0.35f;

constexpr int kPopcornCount = 150;
constexpr unsigned kPopcornSeed = 4;     // the same burst after every F8
constexpr float kBucketMouthY = 5.0f;   // the popcorn bucket on the kiosk roof
constexpr float kKioskRoofY = 3.15f;

constexpr float kBannerSwingDeg = 12.0f;  // each banner swings 12 degrees each way ...
constexpr float kBannerPeriod = 2.6f;     // ... every 2.6 s, a quarter of a turn behind its neighbour

// B(0.5) of the drone path's first segment, computed by hand with de
// Casteljau (README.md) for a plot of 80 x 100 m. Key M draws a sphere there.
constexpr float kHandMidpoint[3] = {12.125f, 15.3125f, 35.25f};

// Where the valet car is and how far the barrier is raised, at time t of
// the cycle. Each motion is an eased window; adding and subtracting them
// gives a value that is continuous, and the same at the end of the cycle as
// at its start, so the loop never jumps.
void valetTimeline(float t, const Layout& L, float& carZ, float& barrierDeg) {
    barrierDeg = kBarrierUpDeg * (easedProgress(t, kBarrierUpIn, kBarrierSeconds) -
                                  easedProgress(t, kBarrierDownIn, kBarrierSeconds) +
                                  easedProgress(t, kBarrierUpOut, kBarrierSeconds) -
                                  easedProgress(t, kBarrierDownOut, kBarrierSeconds));
    const float in = easedProgress(t, kDriveIn, kDriveSeconds) - easedProgress(t, kDriveOut, kDriveSeconds);
    carZ = L.valetWaitZ + (L.valetParkZ - L.valetWaitZ) * in;
}

}  // namespace

// ---------------------------------------------------------------------------
// Advancing the state
// ---------------------------------------------------------------------------

MotionState startMotion(const Scene& scene) {
    MotionState m;
    m.doors.duration = kDoorsSeconds;
    m.valetZ = scene.layout.valetWaitZ;
    m.crane = craneAnglesAt(scene.craneBoomKeys, 0.0);

    const Layout& L = scene.layout;
    m.popcorn.roofMin = {L.kiosk.x - 1.8f, 0.0f, L.kiosk.z - 2.3f};  // the roof, turned with the kiosk
    m.popcorn.roofMax = {L.kiosk.x + 1.8f, kKioskRoofY, L.kiosk.z + 2.3f};
    m.popcorn.start({L.kiosk.x, kBucketMouthY, L.kiosk.z}, kPopcornCount, kPopcornSeed);

    for (size_t i = 0; i < L.lamps.size(); ++i) {
        const float phase = 0.25f * 6.28318530718f * static_cast<float>(i / 2);  // pairs across the carpet swing together
        m.bannerSwings.push_back({0.0f, kBannerSwingDeg, kBannerPeriod, phase});
        m.bannerDeg.push_back(m.bannerSwings.back().at(0.0));
    }
    for (size_t i = 0; i < L.searchlights.size(); ++i) {
        m.searchSweeps.push_back({0.0f, kSearchSweepDeg, kSearchPeriod, 3.14159265f * static_cast<float>(i)});
        m.searchYawDeg.push_back(m.searchSweeps.back().at(0.0));
    }
    return m;
}

void advanceMotion(MotionState& m, const Scene& scene, float dt) {
    m.time += dt;
    m.doors.advance(dt);
    m.reelDeg = std::fmod(m.reelDeg + kReelDegPerSecond * dt, 360.0f);

    // The car faces -z, so driving forward makes z smaller. Its wheels turn
    // by the distance driven over their radius (rolling without slipping).
    const float previousZ = m.valetZ;
    valetTimeline(static_cast<float>(std::fmod(m.time, kValetCycle)), scene.layout, m.valetZ, m.barrierDeg);
    const float forward = previousZ - m.valetZ;
    m.valetWheelDeg = std::fmod(m.valetWheelDeg - glm::degrees(forward / kCarWheelRadius), 360.0f);

    m.crane = craneAnglesAt(scene.craneBoomKeys, m.time);
    m.popcorn.advance(dt);
    for (size_t i = 0; i < m.bannerSwings.size(); ++i) m.bannerDeg[i] = m.bannerSwings[i].at(m.time);
    m.chaseStep = static_cast<int>(m.time * kChaseStepsPerSecond);
    for (size_t i = 0; i < m.searchSweeps.size(); ++i) m.searchYawDeg[i] = m.searchSweeps[i].at(m.time);

    m.droneDistance = std::fmod(m.droneDistance + kDroneSpeed * dt, scene.dronePath.length);
    m.rotorDeg = std::fmod(m.rotorDeg + kRotorDegPerSecond * dt, 360.0f);
}

void onMotionKey(MotionState& m, int key) {
    if (key == 'o') {  // the doors: open or close, from wherever they are now
        m.doorsOpen = !m.doorsOpen;
        m.doors.retarget(m.doorsOpen ? kDoorsOpenDeg : 0.0f);
    }
    if (key == 'p') m.showPath = !m.showPath;
    if (key == 'm') m.showMidpoint = !m.showMidpoint;
}

// ---------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------

namespace {

void drawValetCar(const Layout& L, const MotionState& m) {
    glPushMatrix();
    glTranslatef(L.parkingAisleX, 0.0f, m.valetZ);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);  // it faces -z, down the aisle
    drawCar(kValetPaint, m.valetWheelDeg);
    glPopMatrix();
}

// The drone in its own frame: centred on the origin, nose towards +z.
void drawDroneBody(float rotorDeg) {
    setColour(colour::kFilm);
    glPushMatrix();
    glTranslatef(0.0f, -0.12f, 0.0f);
    drawBlock(0.7f, 0.24f, 0.9f);  // body
    glPopMatrix();

    setColour(colour::kMetal);
    for (float diagonal : {45.0f, -45.0f}) {  // two arms in an X
        glPushMatrix();
        glRotatef(diagonal, 0.0f, 1.0f, 0.0f);
        drawBlock(0.08f, 0.06f, 1.6f);
        glPopMatrix();
    }

    const float r = 0.56f;  // the motors sit at the ends of the arms
    const float motors[4][2] = {{r, r}, {-r, r}, {-r, -r}, {r, -r}};
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(motors[i][0], 0.0f, motors[i][1]);
        setColour(colour::kFrame);
        shapes::cylinder(0.07f, 0.12f, 8);
        glTranslatef(0.0f, 0.12f, 0.0f);
        glRotatef(i % 2 == 0 ? rotorDeg : -rotorDeg, 0.0f, 1.0f, 0.0f);  // neighbours turn opposite ways
        setColour({0.80f, 0.82f, 0.85f});
        drawBlock(0.9f, 0.02f, 0.07f);  // the two-bladed rotor
        glPopMatrix();
    }

    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, -0.3f, 0.32f);
    shapes::sphere(0.12f, 8, 6);  // camera on its gimbal
    setColour(colour::kGlass);
    glTranslatef(0.0f, 0.0f, 0.1f);
    drawBlock(0.08f, 0.08f, 0.06f);  // lens
    glPopMatrix();

    glColor3f(0.9f, 0.1f, 0.1f);  // navigation lights: red left, green right
    glPushMatrix();
    glTranslatef(-0.3f, 0.0f, 0.45f);
    drawBlock(0.06f, 0.06f, 0.06f);
    glColor3f(0.1f, 0.9f, 0.2f);
    glTranslatef(0.6f, 0.0f, 0.0f);
    drawBlock(0.06f, 0.06f, 0.06f);
    glPopMatrix();
}

void drawDrone(const BezierPath& path, const MotionState& m) {
    int segment = 0;
    float t = 0.0f;
    path.locate(m.droneDistance, segment, t);
    const glm::vec3 position = path.segments[segment].at(t);
    const glm::vec3 direction = glm::normalize(path.segments[segment].tangent(t));

    // Face the direction of motion: turn about y to its heading, then pitch
    // the nose up or down to its climb (Rx by a negative angle lifts +z).
    const float yaw = glm::degrees(std::atan2(direction.x, direction.z));
    const float pitch = -glm::degrees(std::asin(direction.y));

    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glRotatef(pitch, 1.0f, 0.0f, 0.0f);
    glScalef(kDroneScale, kDroneScale, kDroneScale);
    drawDroneBody(m.rotorDeg);
    glPopMatrix();
}

// A banner on each carpet lamp, on the side away from the carpet. It hangs
// from a bracket and swings about the bracket's line (x): the bracket is the
// pivot, so the rotation is drawn in the bracket's frame.
void drawBanners(const Layout& L, const MotionState& m) {
    constexpr float kBracketY = 3.3f, kBracketLength = 0.75f;
    constexpr float kBannerWidth = 0.5f, kBannerHeight = 1.2f;
    for (size_t i = 0; i < L.lamps.size() && i < m.bannerDeg.size(); ++i) {
        const Spot& lamp = L.lamps[i];
        const float out = lamp.x < 0.0f ? -1.0f : 1.0f;  // away from the carpet
        glPushMatrix();
        glTranslatef(lamp.x, kBracketY, lamp.z);
        setColour(colour::kFrame);
        glPushMatrix();
        glTranslatef(out * kBracketLength / 2.0f, 0.0f, 0.0f);
        drawBlock(kBracketLength, 0.05f, 0.05f);  // bracket
        glPopMatrix();

        glRotatef(m.bannerDeg[i], 1.0f, 0.0f, 0.0f);  // swing about the bracket
        setColour(i % 2 == 0 ? colour::kCarpet : colour::kGold);
        glPushMatrix();
        glTranslatef(out * (0.15f + kBannerWidth / 2.0f), -kBannerHeight, 0.0f);
        drawBlock(kBannerWidth, kBannerHeight, 0.03f);
        setColour(colour::kStripeWhite);
        glTranslatef(0.0f, kBannerHeight * 0.55f, 0.0f);
        drawBlock(kBannerWidth * 0.7f, 0.12f, 0.04f);  // a stripe
        glPopMatrix();
        glPopMatrix();
    }
}

// A searchlight on the roof: a base, and a drum that turns about y (its
// sweep) and leans towards the street. Its frame: T(lamp) * Ry(yaw) * Rx(tilt);
// the drum and the beam point along that frame's +y.
void drawSearchlight(const glm::vec3& at, float yawDeg) {
    glPushMatrix();
    glTranslatef(at.x, at.y, at.z);
    setColour(colour::kMetal);
    drawBlock(1.0f, 0.5f, 1.0f);  // base
    glTranslatef(0.0f, 0.9f, 0.0f);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(kSearchTiltDeg, 1.0f, 0.0f, 0.0f);  // +y leans towards +z
    setColour(colour::kFrame);
    glTranslatef(0.0f, -0.4f, 0.0f);
    shapes::cylinder(0.45f, 0.8f, 12);  // the drum
    glPopMatrix();
}

// Its beam: a cone open at both ends, widening from the lens, drawn with
// additive blending (it brightens what is behind it) and without writing
// depth, so it does not hide the things behind it.
void drawSearchBeam(const glm::vec3& at, float yawDeg, float alpha) {
    constexpr int kSides = 16;
    constexpr float kLensRadius = 0.4f, kEndRadius = 2.6f;
    glPushMatrix();
    glTranslatef(at.x, at.y + 0.9f, at.z);
    glRotatef(yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(kSearchTiltDeg, 1.0f, 0.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);
    for (int k = 0; k <= kSides; ++k) {
        const float a = 6.28318530718f * k / kSides;
        const float c = std::cos(a), s = std::sin(a);
        glColor4f(1.0f, 0.95f, 0.80f, alpha);  // bright at the lens ...
        glVertex3f(kLensRadius * c, 0.4f, kLensRadius * s);
        glColor4f(1.0f, 0.95f, 0.80f, 0.0f);   // ... fading out at the far end
        glVertex3f(kEndRadius * c, kBeamLength, kEndRadius * s);
    }
    glEnd();
    glPopMatrix();
}

// The drone's curve, its control polygons and control points (key P).
void drawPath(const BezierPath& path) {
    constexpr int kSamples = 24;
    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);

    glColor3f(1.0f, 0.85f, 0.1f);  // the curve
    glBegin(GL_LINE_STRIP);
    for (const CubicBezier& b : path.segments)
        for (int j = 0; j <= kSamples; ++j) {
            const glm::vec3 p = b.at(static_cast<float>(j) / kSamples);
            glVertex3f(p.x, p.y, p.z);
        }
    glEnd();

    glColor3f(0.55f, 0.55f, 0.6f);  // control polygons
    for (const CubicBezier& b : path.segments) {
        glBegin(GL_LINE_STRIP);
        for (const glm::vec3& p : b.p) glVertex3f(p.x, p.y, p.z);
        glEnd();
    }

    glPointSize(8.0f);  // control points: joints magenta, inner points cyan
    glBegin(GL_POINTS);
    for (const CubicBezier& b : path.segments) {
        glColor3f(1.0f, 0.1f, 0.9f);
        glVertex3f(b.p[0].x, b.p[0].y, b.p[0].z);
        glColor3f(0.1f, 0.9f, 1.0f);
        glVertex3f(b.p[1].x, b.p[1].y, b.p[1].z);
        glVertex3f(b.p[2].x, b.p[2].y, b.p[2].z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

}  // namespace

void drawMotion(const Scene& scene, const MotionState& m, float night) {
    const Layout& L = scene.layout;
    drawEntranceDoors(L, m.doors.value);
    drawSignBulbs(L, m.chaseStep);
    for (size_t i = 0; i < L.searchlights.size(); ++i) drawSearchlight(L.searchlights[i], m.searchYawDeg[i]);
    drawReel(L, m.reelDeg);
    drawBarrierArm(L, m.barrierDeg);
    drawValetCar(L, m);
    drawCameraCrane(L.crane, m.crane);
    drawDrone(scene.dronePath, m);
    drawParticles(m.popcorn);
    drawBanners(L, m);

    if (m.showPath) drawPath(scene.dronePath);
    if (m.showMidpoint) {
        glColor3f(1.0f, 0.0f, 1.0f);
        glPushMatrix();
        glTranslatef(kHandMidpoint[0], kHandMidpoint[1], kHandMidpoint[2]);
        shapes::sphere(0.4f, 8, 6);
        glPopMatrix();
    }

    // The beams last: they are see-through, so everything solid must already
    // be in the depth buffer.
    const float beamAlpha = kBeamAlpha * night;
    if (beamAlpha > 0.01f) {
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        for (size_t i = 0; i < L.searchlights.size(); ++i) drawSearchBeam(L.searchlights[i], m.searchYawDeg[i], beamAlpha);
        glPopAttrib();
    }
}

}  // namespace team04
