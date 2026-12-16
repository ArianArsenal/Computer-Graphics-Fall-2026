// team04 - Cinema Multiplex
//
// Cubic Bézier curves and a closed path made of them (slides 14-16). We
// evaluate the curves ourselves (de Casteljau); no ready-made spline code.

#pragma once

#include <vector>

#include <glm/glm.hpp>

namespace team04 {

// One cubic Bézier segment with control points p[0..3].
struct CubicBezier {
    glm::vec3 p[4];

    // The point at t in [0, 1], by de Casteljau: three lerps, two, one.
    glm::vec3 at(float t) const;
    // The derivative B'(t): the direction of motion at t.
    glm::vec3 tangent(float t) const;
};

// A closed loop of cubic segments, walked at constant speed with an
// arc-length table.
struct BezierPath {
    std::vector<CubicBezier> segments;
    std::vector<float> arcLength;  // length from the start to each table sample
    int samplesPerSegment = 0;
    float length = 0.0f;

    // A Catmull-Rom loop through the points, converted to one Bézier segment
    // per pair of neighbouring points. The tangent at point i is
    // (P[i+1] - P[i-1]) / 2, shared by the segments on both sides, so the
    // path is C1 at every joint, including the last-to-first one.
    static BezierPath catmullRomLoop(const std::vector<glm::vec3>& points, int samplesPerSegment = 48);

    // Where the point `distance` metres along the loop is: which segment and
    // which t (the distance wraps around the loop).
    void locate(float distance, int& segment, float& t) const;
};

}  // namespace team04
