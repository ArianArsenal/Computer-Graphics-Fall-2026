// team04 - Cinema Multiplex

#include "Crane.h"

#include <cmath>
#include <fstream>
#include <sstream>

#include "Anim.h"
#include "Layout.h"
#include "Parts.h"

namespace team04 {

using namespace citylab;

namespace {

constexpr float kPivotHeight = 2.4f;  // the boom's joint on top of the column
constexpr float kBoomLength = 6.0f;   // from the joint to the camera head
constexpr float kBoomTail = 1.5f;     // behind the joint, to the counterweight

constexpr float kYawSwingDeg = 35.0f;  // the crane turns 35 degrees each way ...
constexpr float kYawPeriod = 14.0f;    // ... once every 14 s
constexpr float kTiltBaseDeg = -20.0f;  // the camera looks down at the carpet ...
constexpr float kTiltSwingDeg = 25.0f;  // ... and tilts 25 degrees each way ...
constexpr float kTiltPeriod = 6.0f;     // ... every 6 s
constexpr float kReelDegPerSecond = 180.0f;

const Rgb kCraneGrey{0.22f, 0.23f, 0.26f};
const Rgb kCraneRed{0.75f, 0.12f, 0.10f};

constexpr float kTwoPi = 6.28318530718f;

}  // namespace

std::vector<Keyframe> loadKeyframes(const std::string& path) {
    std::vector<Keyframe> keys;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream in(line);
        Keyframe k{};
        if (in >> k.time >> k.value) keys.push_back(k);
    }
    return keys;
}

float sampleKeyframes(const std::vector<Keyframe>& keys, float t) {
    if (keys.empty()) return 0.0f;
    if (keys.size() == 1 || keys.back().time <= 0.0f) return keys.front().value;
    t = std::fmod(t, keys.back().time);
    for (size_t i = 0; i + 1 < keys.size(); ++i) {
        const Keyframe& a = keys[i];
        const Keyframe& b = keys[i + 1];
        if (t <= b.time) {
            const float u = (t - a.time) / (b.time - a.time);
            return a.value + (b.value - a.value) * smoothstep(u);  // eased between the two keys
        }
    }
    return keys.back().value;
}

CraneAngles craneAnglesAt(const std::vector<Keyframe>& boomKeys, double t) {
    const float time = static_cast<float>(t);
    CraneAngles a;
    a.baseYaw = 180.0f + kYawSwingDeg * std::sin(kTwoPi * time / kYawPeriod);
    a.boomPitch = boomKeys.empty() ? 20.0f : sampleKeyframes(boomKeys, time);
    // The head first cancels the boom's pitch (so the camera stays level),
    // then tilts down at the carpet and sways.
    a.headTilt = -a.boomPitch + kTiltBaseDeg + kTiltSwingDeg * std::sin(kTwoPi * time / kTiltPeriod);
    a.reelDeg = std::fmod(kReelDegPerSecond * time, 360.0f);
    return a;
}

namespace {

// Level 3 and 4: the camera, in the head's frame (origin at the boom's tip).
void drawCameraHead(float reelDeg) {
    setColour(colour::kMetal);
    glPushMatrix();
    glTranslatef(0.0f, -0.6f, 0.0f);
    drawBlock(0.08f, 0.6f, 0.08f);  // bracket hanging from the tip
    glPopMatrix();

    setColour(kCraneGrey);
    glPushMatrix();
    glTranslatef(0.0f, -0.95f, 0.0f);
    drawBlock(0.7f, 0.45f, 0.35f);  // camera body
    glPopMatrix();

    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.35f, -0.72f, 0.0f);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);  // the cylinder's axis turned from +y to +x
    shapes::cylinder(0.11f, 0.35f, 10);  // lens
    glPopMatrix();

    // The film magazine: two reels on top of the camera, turning about z.
    for (float x : {-0.17f, 0.17f}) {
        glPushMatrix();
        glTranslatef(x, -0.32f, 0.0f);
        glRotatef(reelDeg, 0.0f, 0.0f, 1.0f);
        setColour(colour::kFilm);
        glPushMatrix();
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // a disc facing z
        glTranslatef(0.0f, -0.04f, 0.0f);
        shapes::cylinder(0.18f, 0.08f, 12);
        glPopMatrix();
        setColour(colour::kMetal);
        glTranslatef(0.0f, -0.15f, 0.0f);
        drawBlock(0.05f, 0.3f, 0.1f);  // a spoke shows the turning
        glPopMatrix();
    }
}

}  // namespace

void drawCameraCrane(const glm::vec3& position, const CraneAngles& a) {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);  // the dolly stands on the plaza

    setColour(kCraneGrey);
    drawBlock(2.4f, 0.3f, 1.6f);  // dolly
    setColour(colour::kFrame);
    for (float sx : {-1.0f, 1.0f})
        for (float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * 1.0f, 0.0f, sz * 0.75f);
            drawBlock(0.3f, 0.25f, 0.15f);  // wheels
            glPopMatrix();
        }

    glRotatef(a.baseYaw, 0.0f, 1.0f, 0.0f);  // joint 1: the column turns
    setColour(colour::kMetal);
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    drawBlock(0.4f, kPivotHeight - 0.3f, 0.4f);  // column
    glPopMatrix();

    glTranslatef(0.0f, kPivotHeight, 0.0f);
    glRotatef(a.boomPitch, 0.0f, 0.0f, 1.0f);  // joint 2: the boom lifts (+x goes up)
    setColour(kCraneRed);
    glPushMatrix();
    glTranslatef((kBoomLength - kBoomTail) / 2.0f, -0.1f, 0.0f);
    drawBlock(kBoomLength + kBoomTail, 0.2f, 0.2f);  // boom
    glPopMatrix();
    setColour(kCraneGrey);
    glPushMatrix();
    glTranslatef(-kBoomTail, -0.35f, 0.0f);
    drawBlock(0.7f, 0.7f, 0.7f);  // counterweight
    glPopMatrix();

    glTranslatef(kBoomLength, 0.0f, 0.0f);
    glRotatef(a.headTilt, 0.0f, 0.0f, 1.0f);  // joint 3: the camera tilts
    drawCameraHead(a.reelDeg);

    glPopMatrix();
}

}  // namespace team04
