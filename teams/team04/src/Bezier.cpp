// team04 - Cinema Multiplex

#include "Bezier.h"

#include <algorithm>
#include <cmath>

namespace team04 {

namespace {
glm::vec3 lerp(const glm::vec3& a, const glm::vec3& b, float t) { return a + (b - a) * t; }
}  // namespace

glm::vec3 CubicBezier::at(float t) const {
    // de Casteljau: lerp between neighbouring control points until one is left.
    const glm::vec3 a = lerp(p[0], p[1], t), b = lerp(p[1], p[2], t), c = lerp(p[2], p[3], t);
    const glm::vec3 d = lerp(a, b, t), e = lerp(b, c, t);
    return lerp(d, e, t);
}

glm::vec3 CubicBezier::tangent(float t) const {
    // B'(t) = 3 [ (1-t)^2 (P1 - P0) + 2 (1-t) t (P2 - P1) + t^2 (P3 - P2) ]
    const float s = 1.0f - t;
    return 3.0f * (s * s * (p[1] - p[0]) + 2.0f * s * t * (p[2] - p[1]) + t * t * (p[3] - p[2]));
}

BezierPath BezierPath::catmullRomLoop(const std::vector<glm::vec3>& points, int samplesPerSegment) {
    BezierPath path;
    const int n = static_cast<int>(points.size());
    auto P = [&](int i) { return points[((i % n) + n) % n]; };  // the loop wraps around
    for (int i = 0; i < n; ++i) {
        // The segment from P[i] to P[i+1]. Catmull-Rom tangent at P[i]:
        // m_i = (P[i+1] - P[i-1]) / 2. A cubic Bézier leaves P0 with tangent
        // 3 (P1 - P0), so P1 = P[i] + m_i / 3, and P2 = P[i+1] - m_(i+1) / 3.
        CubicBezier b;
        b.p[0] = P(i);
        b.p[1] = P(i) + (P(i + 1) - P(i - 1)) / 6.0f;
        b.p[2] = P(i + 1) - (P(i + 2) - P(i)) / 6.0f;
        b.p[3] = P(i + 1);
        path.segments.push_back(b);
    }

    // Arc-length table: the length of the loop measured at equal steps of t.
    path.samplesPerSegment = samplesPerSegment;
    path.arcLength.push_back(0.0f);
    glm::vec3 previous = path.segments[0].at(0.0f);
    for (const CubicBezier& b : path.segments) {
        for (int j = 1; j <= samplesPerSegment; ++j) {
            const glm::vec3 point = b.at(static_cast<float>(j) / samplesPerSegment);
            path.arcLength.push_back(path.arcLength.back() + glm::length(point - previous));
            previous = point;
        }
    }
    path.length = path.arcLength.back();
    return path;
}

void BezierPath::locate(float distance, int& segment, float& t) const {
    distance = std::fmod(distance, length);
    if (distance < 0.0f) distance += length;
    // The first sample at or past this distance, then a lerp back to the one before.
    const auto it = std::lower_bound(arcLength.begin(), arcLength.end(), distance);
    const int k = std::max(1, static_cast<int>(it - arcLength.begin()));
    const float span = arcLength[k] - arcLength[k - 1];
    const float frac = span > 0.0f ? (distance - arcLength[k - 1]) / span : 0.0f;
    const float u = (k - 1 + frac) / samplesPerSegment;  // in segments, from the start of the loop
    segment = std::min(static_cast<int>(u), static_cast<int>(segments.size()) - 1);
    t = u - segment;
}

}  // namespace team04
