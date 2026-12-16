// team04 - Cinema Multiplex
//
// Everything on the plot besides the building: the ground, the ticket kiosk,
// the film-reel landmark, the open-air cinema, the parking and the plaza.

#include <cmath>

#include "Scene.h"

namespace team04 {

using namespace citylab;

// Ground layers each get their own height, so no two are in the same plane.
namespace {
constexpr float kLawnY = 0.01f;
constexpr float kSurfaceY = 0.02f;
constexpr float kMarkingY = 0.03f;
constexpr float kDrivewayY = 0.035f;  // above the plaza bands it crosses
constexpr float kCarpetY = 0.04f;
constexpr float kCarpetEdgeY = 0.05f;
}  // namespace

Scene makeScene(const PlotInfo& plot) {
    Scene scene;
    scene.layout = makeLayout(plot);
    // A popcorn bucket and the popcorn heaped in it, as profiles turned about y.
    scene.popcornBucket = makeRevolvedMesh({{0.0f, 0.0f}, {0.33f, 0.0f}, {0.5f, 0.9f}, {0.54f, 0.95f}, {0.0f, 0.95f}}, 14);
    scene.popcornTop = makeRevolvedMesh(
        {{0.0f, 0.9f}, {0.5f, 0.92f}, {0.5f, 1.04f}, {0.42f, 1.16f}, {0.26f, 1.26f}, {0.0f, 1.3f}}, 14);
    scene.dronePath = BezierPath::catmullRomLoop(scene.layout.droneWaypoints);
    return scene;
}

// ---------------------------------------------------------------------------
// Ground (section 1)
// ---------------------------------------------------------------------------

void drawGround(const Layout& L) {
    setColour(colour::kLawn);
    drawGroundRect({-L.halfWidth, -L.halfDepth, L.halfWidth, L.halfDepth}, kLawnY);

    setColour(colour::kPaving);
    drawGroundRect(L.plaza, kSurfaceY);
    drawGroundRect(L.gateApron, kSurfaceY);
    setColour(colour::kGravel);
    drawGroundRect(L.openAirGround, kSurfaceY);
    setColour(colour::kAsphalt);
    drawGroundRect(L.parking, kSurfaceY);
    drawGroundRect(L.driveway, kDrivewayY);

    setColour(colour::kPavingBand);
    for (float z : L.plazaBandsZ) drawGroundRect({L.plaza.x0, z - 0.2f, L.plaza.x1, z + 0.2f}, kMarkingY);
    setColour(colour::kLawnDark);
    for (const Rect& island : L.lawnIslands) drawGroundRect(island, kCarpetY);

    // Bay lines on both sides of the parking aisle.
    setColour(colour::kLineWhite);
    const float aisleHalf = 2.6f;
    for (int j = 0; j <= L.bays; ++j) {
        const float z = L.bayFirstZ + (j - 0.5f) * L.baySpacing;
        drawGroundRect({L.parking.x0 + 0.5f, z - 0.06f, L.parkingAisleX - aisleHalf, z + 0.06f}, kMarkingY);
        drawGroundRect({L.parkingAisleX + aisleHalf, z - 0.06f, L.parking.x1 - 0.5f, z + 0.06f}, kMarkingY);
    }

    // The red carpet from the gate to the doors, with gold edges.
    setColour(colour::kCarpet);
    drawGroundRect(L.carpet, kCarpetY);
    setColour(colour::kGold);
    drawGroundRect({L.carpet.x0 - 0.15f, L.carpet.z0, L.carpet.x0, L.carpet.z1}, kCarpetEdgeY);
    drawGroundRect({L.carpet.x1, L.carpet.z0, L.carpet.x1 + 0.15f, L.carpet.z1}, kCarpetEdgeY);
}

// ---------------------------------------------------------------------------
// Ticket and popcorn kiosk (a main structure)
// ---------------------------------------------------------------------------

void drawKiosk(const Scene& scene) {
    const Layout& L = scene.layout;
    glPushMatrix();
    glTranslatef(L.kiosk.x, L.kiosk.y, L.kiosk.z);
    glRotatef(L.kioskYaw, 0.0f, 1.0f, 0.0f);

    setColour(colour::kConcrete);
    drawBlock(4.4f, 0.15f, 3.4f);  // floor
    setColour(colour::kStripeRed);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, -1.4f);
    drawBlock(4.0f, 2.7f, 0.2f);  // back wall
    glPopMatrix();
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 1.9f, 0.15f, 0.0f);
        drawBlock(0.2f, 2.7f, 3.0f);  // side wall
        glPopMatrix();
    }
    setColour(colour::kStripeWhite);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 1.3f);
    drawBlock(3.6f, 1.1f, 0.4f);  // counter
    glPopMatrix();
    setColour(colour::kWood);
    glPushMatrix();
    glTranslatef(0.0f, 1.25f, 1.35f);
    drawBlock(3.8f, 0.08f, 0.6f);  // counter top
    glPopMatrix();
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 1.33f, 1.4f);
    drawBlock(3.6f, 1.3f, 0.05f);  // ticket window
    glPopMatrix();
    setColour(colour::kStripeWhite);
    glPushMatrix();
    glTranslatef(0.0f, 2.85f, 0.0f);
    drawBlock(4.6f, 0.3f, 3.6f);  // roof
    glPopMatrix();

    // A striped awning over the counter, tilted down about x.
    constexpr int kStripes = 5;
    for (int i = 0; i < kStripes; ++i) {
        setColour(i % 2 == 0 ? colour::kStripeRed : colour::kStripeWhite);
        glPushMatrix();
        glTranslatef((i - (kStripes - 1) / 2.0f) * 0.9f, 2.85f, 1.8f);
        glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, 0.45f);
        drawBlock(0.9f, 0.05f, 0.9f);
        glPopMatrix();
    }

    // A giant popcorn bucket on the roof (surfaces of revolution).
    glPushMatrix();
    glTranslatef(0.0f, 3.15f, 0.0f);
    glScalef(1.6f, 1.6f, 1.6f);
    setColour(colour::kStripeRed);
    drawRevolvedMesh(scene.popcornBucket);
    setColour({0.98f, 0.92f, 0.65f});
    drawRevolvedMesh(scene.popcornTop);
    glPopMatrix();

    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Landmark: a film reel on a pylon, unrolling a strip of film
// ---------------------------------------------------------------------------

namespace {
constexpr float kReelRadius = 2.8f;
constexpr float kPostHeight = 6.5f;
constexpr int kReelSpokes = 6;
constexpr int kFilmFrames = 5;
}  // namespace

void drawLandmark(const Layout& L) {
    glPushMatrix();
    glTranslatef(L.landmark.x, L.landmark.y, L.landmark.z);

    setColour(colour::kConcrete);
    drawBlock(3.0f, 0.8f, 3.0f);  // plinth
    setColour(colour::kGold);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    drawBlock(2.6f, 0.15f, 2.6f);
    setColour(colour::kMetal);
    glTranslatef(0.0f, 0.15f, 0.0f);
    shapes::cylinder(0.3f, kPostHeight, 10);  // post
    glPopMatrix();

    const float hubY = 0.95f + kPostHeight;
    glPushMatrix();
    glTranslatef(0.0f, hubY, 0.0f);  // the reel's centre; the reel itself turns (drawReel)

    // The film strip hangs from the rim down to the ground, frame by frame.
    // Frame i runs from point i+1 up to point i, tilted to follow the strip.
    const float stepX = 0.35f;
    const float stepY = hubY / kFilmFrames;
    const float tiltDeg = glm::degrees(std::atan2(stepX, stepY));
    const float frameLength = std::sqrt(stepX * stepX + stepY * stepY);
    for (int i = 0; i < kFilmFrames; ++i) {
        glPushMatrix();
        glTranslatef(kReelRadius + 0.1f + stepX * (i + 1), -stepY * (i + 1), 0.0f);
        glRotatef(tiltDeg, 0.0f, 0.0f, 1.0f);
        setColour(colour::kFilm);
        drawBlock(0.9f, frameLength - 0.05f, 0.06f);
        setColour(colour::kScreenWhite);
        glTranslatef(0.0f, frameLength * 0.2f, 0.04f);
        drawBlock(0.6f, frameLength * 0.6f, 0.02f);  // the picture in the frame
        glPopMatrix();
    }
    glPopMatrix();

    glPopMatrix();
}

void drawReel(const Layout& L, float angleDeg) {
    glPushMatrix();
    glTranslatef(L.landmark.x, L.landmark.y + 0.95f + kPostHeight, L.landmark.z);  // the hub
    glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);  // the reel turns about its axle (z), facing the street

    setColour(colour::kFilm);
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // the torus lies in xz; stand it up in xy
    shapes::torus(kReelRadius, 0.25f, 24, 8);
    glPopMatrix();

    setColour(colour::kMetal);
    for (int k = 0; k < kReelSpokes; ++k) {  // spokes, turned about the reel's axis (z)
        glPushMatrix();
        glRotatef(360.0f / kReelSpokes * k, 0.0f, 0.0f, 1.0f);
        drawBlock(0.35f, kReelRadius, 0.2f);
        glPopMatrix();
    }
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // hub: a cylinder along z
    glTranslatef(0.0f, -0.35f, 0.0f);
    shapes::cylinder(0.6f, 0.7f, 12);
    glPopMatrix();

    glPopMatrix();
}

// ---------------------------------------------------------------------------
// A billboard for the next film, leaning forward with a shear (bonus)
// ---------------------------------------------------------------------------

void drawBillboard(const Scene& scene) {
    constexpr float kLegHeight = 3.0f;
    constexpr float kLean = 0.25f;  // x moves 0.25 m for every metre up
    const Layout& L = scene.layout;
    glPushMatrix();
    glTranslatef(L.billboard.x, L.billboard.y, L.billboard.z);

    setColour(colour::kMetal);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 2.5f, 0.0f, 0.0f);
        drawBlock(0.3f, kLegHeight, 0.3f);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0.0f, kLegHeight, 0.0f);
    multShearXByY(kLean);
    setColour(colour::kFrame);
    drawBlock(7.0f, 3.5f, 0.3f);
    glTranslatef(0.0f, 0.2f, 0.16f);
    setColour({0.10f, 0.12f, 0.35f});
    drawBlock(6.6f, 3.1f, 0.02f);  // the board
    glPushMatrix();
    glTranslatef(-2.0f, 0.0f, 0.02f);
    drawTexturedPanel(scene.posters[kAvengersDoomsday], 2.07f, 3.1f);  // the coming film, 2:3
    glPopMatrix();
    glTranslatef(1.2f, 0.15f, 0.02f);
    drawTexturedPanel(scene.signs[kSignComingSoon], 4.0f, 2.8f);  // "coming soon" and the release date
    glPopMatrix();

    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Open-air cinema: a screen and rows of seats (a main structure)
// ---------------------------------------------------------------------------

void drawOpenAirCinema(const Layout& L) {
    constexpr float kScreenWidth = 13.0f;
    constexpr float kScreenHeight = 6.0f;
    constexpr float kScreenBottom = 1.8f;
    constexpr float kPostX = kScreenWidth / 2.0f + 0.4f;

    glPushMatrix();
    glTranslatef(L.screen.x, L.screen.y, L.screen.z);
    setColour(colour::kConcrete);
    drawBlock(kScreenWidth + 1.0f, 0.6f, 1.6f);  // base
    setColour(colour::kFrame);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * kPostX, 0.6f, 0.0f);
        drawBlock(0.5f, 8.0f, 0.5f);  // post
        glPopMatrix();
        glPushMatrix();
        glTranslatef(side * 4.0f, 0.0f, -2.6f);
        glRotatef(22.0f, 1.0f, 0.0f, 0.0f);  // brace, leaning in towards the screen
        drawBlock(0.25f, 7.0f, 0.25f);
        glPopMatrix();
        setColour(colour::kFilm);
        glPushMatrix();
        glTranslatef(side * kPostX, 0.6f, 0.6f);
        drawBlock(1.0f, 1.8f, 0.8f);  // speaker
        glPopMatrix();
        setColour(colour::kFrame);
    }
    glPushMatrix();
    glTranslatef(0.0f, 8.4f, 0.0f);
    drawBlock(kScreenWidth + 1.4f, 0.5f, 0.6f);  // top beam
    glPopMatrix();
    setColour(colour::kScreenWhite);
    glPushMatrix();
    glTranslatef(0.0f, kScreenBottom, 0.1f);
    drawBlock(kScreenWidth, kScreenHeight, 0.15f);  // the screen
    glPopMatrix();
    setColour(colour::kFilm);
    for (float y : {kScreenBottom - 0.2f, kScreenBottom + kScreenHeight - 0.05f}) {
        glPushMatrix();
        glTranslatef(0.0f, y, 0.12f);
        drawBlock(kScreenWidth + 0.3f, 0.25f, 0.18f);  // black masking
        glPopMatrix();
    }
    glPopMatrix();

    // Rows of seats on rising platforms, facing the screen (-z).
    const float rowWidth = L.seatsPerRow * L.seatSpacing + 1.0f;
    for (int row = 0; row < L.seatRows; ++row) {
        const float z = L.firstRowZ + row * L.rowSpacing;
        const float floorY = row * L.rowRise;
        if (row > 0) {
            setColour(colour::kConcrete);
            glPushMatrix();
            glTranslatef(L.screen.x, 0.0f, z);
            drawBlock(rowWidth, floorY, 3.0f);
            glPopMatrix();
        }
        for (int seat = 0; seat < L.seatsPerRow; ++seat) {
            glPushMatrix();
            glTranslatef(L.screen.x + (seat - (L.seatsPerRow - 1) / 2.0f) * L.seatSpacing, floorY, z);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawCinemaSeat();
            glPopMatrix();
        }
    }

    // The projector booth behind the last row, its lens pointing at the screen.
    glPushMatrix();
    glTranslatef(L.screen.x, 0.0f, L.openAirGround.z1 - 2.0f);
    setColour(colour::kFacade);
    drawBlock(2.6f, 2.6f, 2.2f);
    setColour(colour::kConcrete);
    glTranslatef(0.0f, 2.6f, 0.0f);
    drawBlock(3.0f, 0.2f, 2.6f);
    setColour(colour::kMetal);
    glTranslatef(0.0f, -0.8f, -1.1f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);  // the cylinder's axis turned from +y to -z
    shapes::cylinder(0.2f, 0.4f, 10);
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Parking: cars and the barrier at the entrance
// ---------------------------------------------------------------------------

namespace {
constexpr float kBarrierLength = 5.6f;
constexpr int kBarrierStripes = 7;
}  // namespace

void drawParking(const Layout& L) {
    for (const CarSpot& car : L.cars) {
        glPushMatrix();
        glTranslatef(car.spot.x, 0.0f, car.spot.z);
        glRotatef(car.spot.yawDeg, 0.0f, 1.0f, 0.0f);
        drawCar(car.paint);
        glPopMatrix();
    }

    // The attendant's booth and the barrier post, on the right of the aisle.
    const float postX = L.parkingAisleX + 3.0f;
    glPushMatrix();
    glTranslatef(postX + 2.0f, 0.0f, L.barrierZ);
    setColour(colour::kStripeWhite);
    drawBlock(1.8f, 2.6f, 1.8f);
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 1.2f, 0.0f);
    drawBlock(1.9f, 0.9f, 1.4f);  // windows on two sides
    glPopMatrix();
    setColour(colour::kStripeRed);
    glTranslatef(0.0f, 2.6f, 0.0f);
    drawBlock(2.2f, 0.2f, 2.2f);  // roof
    glPopMatrix();

    setColour(colour::kStripeRed);
    glPushMatrix();
    glTranslatef(postX, 0.0f, L.barrierZ);
    drawBlock(0.35f, 1.1f, 0.35f);
    glPopMatrix();
}

void drawBarrierArm(const Layout& L, float raiseDeg) {
    // In its own frame the arm lies along x, centred on the origin; its pivot
    // is the end at the post, p = (len/2, 0.06, 0).
    const float postX = L.parkingAisleX + 3.0f;
    glPushMatrix();
    glTranslatef(postX - kBarrierLength / 2.0f, 1.0f, L.barrierZ);
    const glm::vec3 pivot{kBarrierLength / 2.0f, 0.06f, 0.0f};
    glTranslatef(pivot.x, pivot.y, pivot.z);         // T(p)
    glRotatef(-raiseDeg, 0.0f, 0.0f, 1.0f);          // R: the free end (-x) goes up
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);      // T(-p)
    for (int s = 0; s < kBarrierStripes; ++s) {
        setColour(s % 2 == 0 ? colour::kStripeRed : colour::kStripeWhite);
        glPushMatrix();
        glTranslatef(-kBarrierLength / 2.0f + (s + 0.5f) * kBarrierLength / kBarrierStripes, 0.0f, 0.0f);
        drawBlock(kBarrierLength / kBarrierStripes, 0.12f, 0.12f);
        glPopMatrix();
    }
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Plaza: posters, trees, benches and flower beds
// ---------------------------------------------------------------------------

namespace {
constexpr int kTreeDepth = 3;  // levels of branches above the trunk
}  // namespace

void drawPlazaDetails(const Scene& scene) {
    const Layout& L = scene.layout;
    for (const PosterSpot& p : L.posters) {
        glPushMatrix();
        glTranslatef(p.spot.x, 0.0f, p.spot.z);
        glRotatef(p.spot.yawDeg, 0.0f, 1.0f, 0.0f);
        drawPosterStand(scene.posters[p.poster]);
        glPopMatrix();
    }
    for (const Spot& t : L.trees) {
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glRotatef(t.yawDeg, 0.0f, 1.0f, 0.0f);
        glScalef(t.scale, t.scale, t.scale);
        drawTree(kTreeDepth);
        glPopMatrix();
    }
    for (const Spot& b : L.benches) {
        glPushMatrix();
        glTranslatef(b.x, 0.0f, b.z);
        glRotatef(b.yawDeg, 0.0f, 1.0f, 0.0f);
        props::bench();
        glPopMatrix();
    }
    for (const Spot& f : L.flowerBeds) {
        glPushMatrix();
        glTranslatef(f.x, 0.0f, f.z);
        glRotatef(f.yawDeg, 0.0f, 1.0f, 0.0f);
        props::flowerBed();
        glPopMatrix();
    }
}

void drawLamps(const Layout& L, float glow) {
    for (const Spot& lamp : L.lamps) {
        glPushMatrix();
        glTranslatef(lamp.x, 0.0f, lamp.z);
        glRotatef(lamp.yawDeg, 0.0f, 1.0f, 0.0f);
        props::parkLamp(glow);
        glPopMatrix();
    }
}

// ---------------------------------------------------------------------------
// Velvet ropes along the carpet: gold posts, and ropes that sag between them
// ---------------------------------------------------------------------------

namespace {

constexpr float kRopePostHeight = 0.95f;
constexpr float kRopeSag = 0.3f;  // how far the middle of a rope hangs below its ends
constexpr int kRopeSteps = 8;

// A quadratic Bézier: B(t) = (1-t)^2 P0 + 2(1-t)t P1 + t^2 P2.
glm::vec3 quadraticBezier(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, float t) {
    const float s = 1.0f - t;
    return s * s * p0 + 2.0f * s * t * p1 + t * t * p2;
}

// One rope from a to b, both at the same height. Its middle control point is
// lowered by 2 * sag, because B(0.5) = (P0 + 2 P1 + P2) / 4 only goes half
// of P1's way down. Drawn as two thin ribbons in a cross, so it reads from
// above and from the side.
void drawRope(const glm::vec3& a, const glm::vec3& b) {
    const glm::vec3 mid = (a + b) * 0.5f - glm::vec3(0.0f, 2.0f * kRopeSag, 0.0f);
    constexpr float kHalf = 0.035f;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);  // the flat ribbon (across x)
    for (int j = 0; j <= kRopeSteps; ++j) {
        const glm::vec3 p = quadraticBezier(a, mid, b, static_cast<float>(j) / kRopeSteps);
        glVertex3f(p.x - kHalf, p.y, p.z);
        glVertex3f(p.x + kHalf, p.y, p.z);
    }
    glEnd();
    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);  // the upright ribbon (along y)
    for (int j = 0; j <= kRopeSteps; ++j) {
        const glm::vec3 p = quadraticBezier(a, mid, b, static_cast<float>(j) / kRopeSteps);
        glVertex3f(p.x, p.y - kHalf, p.z);
        glVertex3f(p.x, p.y + kHalf, p.z);
    }
    glEnd();
}

}  // namespace

void drawVelvetRopes(const Layout& L) {
    for (float side : {-1.0f, 1.0f}) {
        const float x = side * L.ropePostX;
        setColour(colour::kGold);
        for (float z : L.ropePostZ) {
            glPushMatrix();
            glTranslatef(x, 0.0f, z);
            drawBlock(0.3f, 0.05f, 0.3f);  // foot
            shapes::cylinder(0.04f, kRopePostHeight, 6, false);
            glTranslatef(0.0f, kRopePostHeight, 0.0f);
            drawBlock(0.12f, 0.1f, 0.12f);  // cap
            glPopMatrix();
        }
        glPushAttrib(GL_ENABLE_BIT);
        glDisable(GL_CULL_FACE);  // a ribbon is seen from both sides
        setColour({0.50f, 0.04f, 0.08f});
        for (size_t i = 0; i + 1 < L.ropePostZ.size(); ++i)
            drawRope({x, kRopePostHeight - 0.05f, L.ropePostZ[i]}, {x, kRopePostHeight - 0.05f, L.ropePostZ[i + 1]});
        glPopAttrib();
    }
}

void drawStaticScene(const Scene& scene) {
    const Layout& L = scene.layout;
    drawGround(L);
    drawBuilding(scene);
    drawKiosk(scene);
    drawLandmark(L);
    drawBillboard(scene);
    drawOpenAirCinema(L);
    drawParking(L);
    drawPlazaDetails(scene);
    drawVelvetRopes(L);
}

// ---------------------------------------------------------------------------
// Colliders
// ---------------------------------------------------------------------------

namespace {

// A collider given by its centre on the ground and its size.
void addBox(Context& ctx, float cx, float cz, float sx, float sz, float height) {
    ctx.addCollider({cx - sx / 2.0f, 0.0f, cz - sz / 2.0f}, {cx + sx / 2.0f, height, cz + sz / 2.0f});
}

}  // namespace

// The building, which can now be walked into: its floor and steps, its
// walls with the openings, and the furniture inside. In the building's frame,
// moved by T_b (a translation, so only its x and z are added).
void addBuildingColliders(Context& ctx, const Layout& L) {
    using namespace building;
    const float bx = L.building.x, bz = L.building.z;
    const float top = kPodiumHeight + kAuditoriumHeight;
    auto box = [&](float x0, float z0, float x1, float z1, float height) {
        ctx.addCollider({bx + x0, 0.0f, bz + z0}, {bx + x1, height, bz + z1});
    };
    const float hw = kWidth / 2.0f;

    box(-hw - 0.5f, -kFrontZ - 0.5f, hw + 0.5f, kFrontZ + 0.5f, kPodiumHeight);  // the podium is the floor
    for (int k = 0; k < 3; ++k)  // the entrance steps, 0.2 m each
        box(-5.0f, kFrontZ + 0.5f + 0.5f * k, 5.0f, kFrontZ + 1.0f + 0.5f * k, kPodiumHeight - 0.2f * k);

    box(-hw, kFrontZ - kWall, -kDoorGapHalf, kFrontZ + 0.2f, top);  // front wall, either side of the doors
    box(kDoorGapHalf, kFrontZ - kWall, hw, kFrontZ + 0.2f, top);
    box(-hw, -kFrontZ, -hw + kWall, kFrontZ, top);  // side walls
    box(hw - kWall, -kFrontZ, hw, kFrontZ, top);
    box(-hw, -kFrontZ, hw, -kFrontZ + kWall, top);  // back wall
    box(-hw, kHallFrontZ - kWall, kHallDoorX0, kHallFrontZ, top);  // lobby / hall, with the doorway
    box(kHallDoorX1, kHallFrontZ - kWall, hw, kHallFrontZ, top);

    // The lobby: counters and columns.
    box(-kCounterX - 0.7f, kTicketZ - kTicketLength / 2.0f, -kCounterX + 0.7f, kTicketZ + kTicketLength / 2.0f, 1.8f);
    box(kCounterX - 0.7f, kSnackZ - kSnackLength / 2.0f, kCounterX + 0.7f, kSnackZ + kSnackLength / 2.0f, 1.8f);
    for (float side : {-1.0f, 1.0f})
        box(side * kColumnX - kColumnRadius, kColumnZ - kColumnRadius, side * kColumnX + kColumnRadius,
            kColumnZ + kColumnRadius, top);

    // The hall: the stage, the platforms (each a walkable step up), and the
    // seats, which leave the centre aisle free for climbing the rows.
    box(-kStageHalfWidth, -kFrontZ, kStageHalfWidth, kStageFrontZ, kPodiumHeight + kStageHeight);
    for (int row = 0; row < kHallRows; ++row) {
        const float z = rowZ(row);
        const float floor = kPodiumHeight + row * kRowRise;
        if (row > 0) {
            const float z1 = row == kHallRows - 1 ? kHallFrontZ - kWall : z + kRowDepth / 2.0f;
            box(-kPlatformHalfWidth, z - kRowDepth / 2.0f, kPlatformHalfWidth, z1, floor);
        }
        const float seatsEnd = kAisleHalf + kSeatsPerHalfRow * kSeatPitch;
        box(-seatsEnd, z - 0.35f, -kAisleHalf, z + 0.3f, floor + 1.0f);
        box(kAisleHalf, z - 0.35f, seatsEnd, z + 0.3f, floor + 1.0f);
    }
}

void addColliders(Context& ctx, const Layout& L) {
    addBuildingColliders(ctx, L);
    addBox(ctx, L.kiosk.x, L.kiosk.z, 3.4f, 4.4f, 3.2f);  // turned by 90 degrees
    addBox(ctx, L.landmark.x, L.landmark.z, 3.0f, 3.0f, 8.0f);
    for (float side : {-1.0f, 1.0f}) addBox(ctx, L.billboard.x + side * 2.5f, L.billboard.z, 0.3f, 0.3f, 3.0f);
    addBox(ctx, L.crane.x, L.crane.z, 2.4f, 1.6f, 2.4f);  // the camera crane's dolly and column
    addBox(ctx, L.screen.x, L.screen.z, 14.0f, 1.6f, 8.9f);
    addBox(ctx, L.screen.x, L.openAirGround.z1 - 2.0f, 2.6f, 2.2f, 2.8f);  // projector booth
    for (int row = 1; row < L.seatRows; ++row)  // the platforms are low enough to step onto
        addBox(ctx, L.screen.x, L.firstRowZ + row * L.rowSpacing, L.seatsPerRow * L.seatSpacing + 1.0f, 3.0f,
               row * L.rowRise);
    for (const CarSpot& car : L.cars) addBox(ctx, car.spot.x, car.spot.z, 4.4f, 1.8f, 1.5f);  // cars face +-x
    addBox(ctx, L.parkingAisleX + 5.0f, L.barrierZ, 1.8f, 1.8f, 2.8f);  // attendant's booth
    for (const PosterSpot& p : L.posters) addBox(ctx, p.spot.x, p.spot.z, 0.5f, 1.4f, 2.7f);  // turned to face the carpet
    for (const Spot& t : L.trees) addBox(ctx, t.x, t.z, 0.6f, 0.6f, 3.0f);
}

}  // namespace team04
