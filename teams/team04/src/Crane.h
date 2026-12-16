// team04 - Cinema Multiplex
//
// The camera crane that films the red carpet: an animated hierarchy
// (phase 2, section 2). Each joint's angle is a function of time; the
// matrices of the tree carry every child along with its parent:
//
//   plot frame
//   └── dolly        T(crane position)
//       └── column   Ry(baseYaw(t))                  joint 1: the crane turns
//           └── boom T(0, kPivotHeight, 0) Rz(boomPitch(t))   joint 2: the boom lifts
//               └── head  T(kBoomLength, 0, 0) Rz(headTilt(t))  joint 3: the camera tilts
//                   └── film reels  Rz(reelDeg(t))           the magazine turns
//
// The boom's angle comes from keyframes in assets/crane_keys.txt, read in
// init() and eased between keys (bonus 4).

#pragma once

#include <string>
#include <vector>

#include <glm/glm.hpp>

namespace team04 {

// One keyframe: at `time` seconds the value is `value`.
struct Keyframe {
    float time, value;
};

// Reads "time value" lines (# starts a comment). Empty if the file is missing.
std::vector<Keyframe> loadKeyframes(const std::string& path);

// The value at time t, played in a loop over the keys (the last key's time
// is the loop's length), eased with smoothstep between neighbouring keys.
float sampleKeyframes(const std::vector<Keyframe>& keys, float t);

// The crane's joint angles, in degrees.
struct CraneAngles {
    float baseYaw = 180.0f;  // about y; 180 points the boom at -x, towards the carpet
    float boomPitch = 20.0f;  // about z; up from level
    float headTilt = -20.0f;  // about z; relative to the boom
    float reelDeg = 0.0f;     // the film magazine's reels
};

CraneAngles craneAnglesAt(const std::vector<Keyframe>& boomKeys, double t);

void drawCameraCrane(const glm::vec3& position, const CraneAngles& a);

}  // namespace team04
