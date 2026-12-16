// team04 - Cinema Multiplex
//
// The structures of the plot. Each draws itself in plot coordinates, using
// the positions in Layout.

#pragma once

#include "Bezier.h"
#include "Crane.h"
#include "Layout.h"
#include "Parts.h"

namespace team04 {

// Everything the drawing needs, computed once in init().
struct Scene {
    Layout layout;
    RevolvedMesh popcornBucket;  // on the kiosk roof
    RevolvedMesh popcornTop;
    GLuint posters[kPosterCount] = {};  // loaded in init() (textures may only be made there)
    GLuint signs[kSignCount] = {};      // the signs' lettering, also loaded in init()
    BezierPath dronePath;               // the camera drone's loop
    std::vector<Keyframe> craneBoomKeys;  // read from assets/crane_keys.txt in init()
};

Scene makeScene(const citylab::PlotInfo& plot);

// Building.cpp: the cinema, a hierarchy of local frames (section 6).
void drawBuilding(const Scene& scene);
void drawEntranceDoors(const Layout& L, float openDeg);  // moving: drawn every frame
void drawSignBulbs(const Layout& L, int chaseStep);      // moving: the chasing bulbs

// Site.cpp: the ground and everything else on the plot.
void drawGround(const Layout& L);
void drawKiosk(const Scene& scene);
void drawLandmark(const Layout& L);
void drawBillboard(const Scene& scene);
void drawOpenAirCinema(const Layout& L);
void drawParking(const Layout& L);
void drawPlazaDetails(const Scene& scene);
void drawVelvetRopes(const Layout& L);
void drawLamps(const Layout& L, float glow);  // drawn every frame: they light up at night
void drawReel(const Layout& L, float angleDeg);        // moving: the landmark's reel
void drawBarrierArm(const Layout& L, float raiseDeg);  // moving: the car-park barrier

// Everything that never moves, in one call (it goes into a display list).
void drawStaticScene(const Scene& scene);

// The solid parts of the plot, for the walking visitor.
void addColliders(citylab::Context& ctx, const Layout& L);

}  // namespace team04
