// team04 - Cinema Multiplex
//
// The cinema building as a tree of local frames (section 6):
//
//   plot frame
//   └── building            T_b  (Layout::building)
//       ├── podium, auditorium block, roof, blade sign
//       ├── storey f        T_f  (up to floor f)
//       │   ├── floor slab, wall, pilasters
//       │   └── window w    T_w  (its bay on the facade)
//       └── entrance        T_e  (the doors on the facade)
//           ├── door d      (drawn every frame by drawEntranceDoors: it
//           │                turns about its hinge, T(p) R(angle(t)) T(-p))
//           ├── steps, ramp
//           └── canopy      (handmade arc) and the marquee sign
//
// A window's matrix is M = T_b * T_f * T_w. Every level is defined only
// against its parent, so changing T_b moves the whole building with all
// its storeys, windows and doors.

#include "Scene.h"

#include <cmath>

namespace team04 {

using namespace citylab;
using namespace building;

namespace {

constexpr float kBayWidth = kWidth / kBays;
constexpr float kLobbyZ = kFrontZ - kLobbyDepth / 2.0f;                       // centre of the lobby
constexpr float kAuditoriumZ = kFrontZ - kLobbyDepth - kAuditoriumDepth / 2.0f;  // centre of the halls
constexpr float kWindowWidth = 3.4f;
constexpr float kWindowHeight = 3.6f;
constexpr float kWindowSill = 1.2f;  // above the storey's floor
constexpr float kRoofY = kPodiumHeight + kStoreys * kStoreyHeight;

constexpr float kDoorWidth = 1.8f;
constexpr float kDoorHeight = 2.95f;
constexpr float kDoorPitch = 1.9f;
constexpr int kDoors = 4;

constexpr int kFinsPerSide = 6;

float bayX(int bay) { return -kWidth / 2.0f + kBayWidth * (bay + 0.5f); }

bool isEntranceBay(int storey, int bay) {
    return storey == 0 && bay >= kEntranceBayFirst && bay <= kEntranceBayLast;
}

// --- Level 2: one storey of the lobby, in the storey's own frame ----------
// (origin at the storey's floor, on the building's centre line)

void drawStorey(int storey) {
    setColour(colour::kFacade);
    if (storey == 0) {
        // The ground floor is the lobby: only its walls, so it can be walked
        // into. The front wall leaves the doors' opening; the back is the
        // wall to the hall (drawAuditorium); the ceiling is the next storey.
        for (float side : {-1.0f, 1.0f}) {
            const float frontWidth = kWidth / 2.0f - kDoorGapHalf;
            glPushMatrix();
            glTranslatef(side * (kDoorGapHalf + frontWidth / 2.0f), 0.0f, kFrontZ - kWall / 2.0f);
            drawBlock(frontWidth, kStoreyHeight, kWall);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(side * (kWidth / 2.0f - kWall / 2.0f), 0.0f, kLobbyZ);
            drawBlock(kWall, kStoreyHeight, kLobbyDepth);
            glPopMatrix();
        }
    } else {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, kLobbyZ);
        drawBlock(kWidth, kStoreyHeight, kLobbyDepth);  // the storey's volume
        setColour(colour::kConcrete);
        drawBlock(kWidth + 0.4f, 0.4f, kLobbyDepth + 0.4f);  // floor slab, showing as a band
        glPopMatrix();
    }

    // Pilasters between the bays.
    for (int i = 0; i <= kBays; ++i) {
        glPushMatrix();
        glTranslatef(-kWidth / 2.0f + i * kBayWidth, 0.0f, kFrontZ);
        drawBlock(0.35f, kStoreyHeight, 0.4f);
        glPopMatrix();
    }

    // Level 3: the windows, each in its bay. T_w = T(bayX, sill, facade).
    for (int bay = 0; bay < kBays; ++bay) {
        if (isEntranceBay(storey, bay)) continue;  // the entrance takes these bays
        glPushMatrix();
        glTranslatef(bayX(bay), kWindowSill, kFrontZ);
        drawWindow(kWindowWidth, kWindowHeight);
        glPopMatrix();
    }
}

// --- The entrance, in its own frame (origin on the facade at floor level) --

void drawDoor() {
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.03f);
    drawBlock(kDoorWidth, kDoorHeight, 0.06f);
    glPopMatrix();
    setColour(colour::kGold);  // push bar
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.1f);
    drawBlock(kDoorWidth * 0.7f, 0.06f, 0.06f);
    glPopMatrix();
}

constexpr float kSignWidth = 8.0f;
constexpr float kBladeHeight = 13.0f;

// The marquee's frame, in its own frame (the bulbs on top are drawn every
// frame by drawSignBulbs).
void drawMarqueeSign(GLuint lettering) {
    setColour(colour::kFrame);
    drawBlock(kSignWidth, 1.5f, 0.3f);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.16f);
    drawTexturedPanel(lettering, kSignWidth - 0.6f, 1.2f);  // CINEMA | سینما
    glPopMatrix();
}

// The marquee's place on the facade: T_e * T(0, 4.65, 4.4) * Rx(-12).
void toMarquee() {
    glTranslatef(0.0f, 4.65f, 4.4f);
    glRotatef(-12.0f, 1.0f, 0.0f, 0.0f);
}

// The blade sign's place in the building's frame.
void toBladeSign() { glTranslatef(-kWidth / 2.0f + 1.5f, 5.0f, kFrontZ + 1.3f); }

// One bulb: lit ones are drawn without lighting, so they glow at full colour.
void drawBulb(bool lit) {
    if (lit) {
        glDisable(GL_LIGHTING);
        setColour(colour::kBulb);
    } else {
        setColour({0.35f, 0.28f, 0.14f});
    }
    drawBlock(0.2f, 0.2f, 0.2f);
    if (lit) glEnable(GL_LIGHTING);
}

void drawEntrance(GLuint marquee) {
    const float entranceWidth = (kEntranceBayLast - kEntranceBayFirst + 1) * kBayWidth;

    // Glass above the doors, and the frame between them.
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, kDoorHeight + 0.25f, 0.05f);
    drawBlock(entranceWidth, kStoreyHeight - kDoorHeight - 0.25f, 0.1f);
    glPopMatrix();
    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, kDoorHeight, 0.1f);
    drawBlock(entranceWidth, 0.25f, 0.2f);  // transom
    glPopMatrix();
    for (int k = 0; k <= kDoors; ++k) {
        glPushMatrix();
        glTranslatef((k - kDoors / 2.0f) * kDoorPitch, 0.0f, 0.1f);
        drawBlock(0.12f, kDoorHeight, 0.15f);  // door post
        glPopMatrix();
    }

    // Three steps down from the podium to the plaza.
    setColour(colour::kConcrete);
    for (int k = 0; k < 3; ++k) {
        glPushMatrix();
        glTranslatef(0.0f, -kPodiumHeight, 0.75f + 0.5f * k);
        drawBlock(10.0f, kPodiumHeight - 0.2f * k, 0.5f);
        glPopMatrix();
    }

    // The accessible ramp beside the steps (handmade wedge).
    glPushMatrix();
    glTranslatef(7.2f, -kPodiumHeight, 0.5f);
    drawRampWedge(1.8f, kPodiumHeight, 6.0f);
    glPopMatrix();

    // The curved canopy over the doors (handmade arc), centred behind the facade.
    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, 4.2f, -2.5f);
    drawArcCanopy(2.5f, 8.0f, 55.0f, 0.45f, 16);
    glPopMatrix();

    // The marquee on the canopy's front, leaning back about x.
    glPushMatrix();
    toMarquee();
    drawMarqueeSign(marquee);
    glPopMatrix();
}

// --- The rest of the building, in the building's frame -------------------

// A wall from x0 to x1 (along x), wall-thick, centred on z, from y0 up by h.
void drawWallX(float x0, float x1, float z, float y0, float h) {
    glPushMatrix();
    glTranslatef((x0 + x1) / 2.0f, y0, z);
    drawBlock(x1 - x0, h, kWall);
    glPopMatrix();
}

void drawAuditorium() {
    // The hall's shell: back and side walls, and the wall to the lobby with
    // the doorway into the hall. The cornice on top is its roof.
    setColour(colour::kAuditorium);
    const float wallZ = kHallFrontZ - kWall / 2.0f;
    drawWallX(-kWidth / 2.0f, kWidth / 2.0f, -kFrontZ + kWall / 2.0f, kPodiumHeight, kAuditoriumHeight);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (kWidth / 2.0f - kWall / 2.0f), kPodiumHeight, kAuditoriumZ);
        drawBlock(kWall, kAuditoriumHeight, kAuditoriumDepth);
        glPopMatrix();
    }
    drawWallX(-kWidth / 2.0f, kHallDoorX0, wallZ, kPodiumHeight, kAuditoriumHeight);
    drawWallX(kHallDoorX1, kWidth / 2.0f, wallZ, kPodiumHeight, kAuditoriumHeight);
    drawWallX(kHallDoorX0, kHallDoorX1, wallZ, kPodiumHeight + kHallDoorHeight, kAuditoriumHeight - kHallDoorHeight);

    setColour(colour::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight + kAuditoriumHeight - 0.6f, kAuditoriumZ);
    drawBlock(kWidth + 0.6f, 0.6f, kAuditoriumDepth + 0.6f);  // cornice and roof
    glPopMatrix();

    // Vertical fins along both side walls.
    setColour(colour::kFin);
    for (float side : {-1.0f, 1.0f}) {
        for (int k = 0; k < kFinsPerSide; ++k) {
            glPushMatrix();
            glTranslatef(side * (kWidth / 2.0f + 0.2f), kPodiumHeight,
                         kAuditoriumZ - kAuditoriumDepth / 2.0f + (k + 0.5f) * kAuditoriumDepth / kFinsPerSide);
            drawBlock(0.4f, kAuditoriumHeight - 0.6f, 0.8f);
            glPopMatrix();
        }
    }

    // Air handlers on the roof.
    setColour(colour::kMetal);
    for (float x : {-12.0f, 10.0f}) {
        glPushMatrix();
        glTranslatef(x, kPodiumHeight + kAuditoriumHeight, kAuditoriumZ);
        drawBlock(5.0f, 1.6f, 3.0f);
        glPopMatrix();
    }
}

void drawLobbyRoof() {
    setColour(colour::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, kRoofY, kLobbyZ);
    drawBlock(kWidth + 0.4f, 0.8f, kLobbyDepth + 0.4f);
    glPopMatrix();
}

// The tall sign on the corner of the facade, standing out towards the street.
void drawBladeSign(GLuint lettering) {
    glPushMatrix();
    toBladeSign();
    setColour(colour::kFrame);
    drawBlock(0.5f, kBladeHeight, 2.4f);
    for (float side : {-1.0f, 1.0f}) {  // C I N E M A down both faces
        glPushMatrix();
        glTranslatef(side * 0.27f, 0.5f, 0.0f);
        glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);  // the panel's +z face turns to +-x
        drawTexturedPanel(lettering, 1.8f, kBladeHeight - 1.0f);
        glPopMatrix();
    }
    glTranslatef(0.0f, kBladeHeight + 0.5f, 0.0f);
    shapes::sphere(0.5f, 8, 6);  // the lamp on top
    glPopMatrix();
}

// --- Inside, in the building's frame (floor at kPodiumHeight) ------------

constexpr Rgb kLobbyFloor{0.32f, 0.10f, 0.12f};
constexpr Rgb kHallFloor{0.16f, 0.07f, 0.09f};
constexpr Rgb kCurtain{0.55f, 0.05f, 0.08f};
constexpr Rgb kCurtainFold{0.42f, 0.03f, 0.06f};
constexpr Rgb kPopcorn{0.98f, 0.86f, 0.45f};

// A light fitting: drawn without lighting, so it glows at full colour.
void drawGlowBlock(float w, float h, float d) {
    glDisable(GL_LIGHTING);
    setColour(colour::kBulb);
    drawBlock(w, h, d);
    glEnable(GL_LIGHTING);
}

// A counter along z, at x, from its centre z.
void drawCounter(float x, float z, float length) {
    glPushMatrix();
    glTranslatef(x, kPodiumHeight, z);
    setColour(colour::kFrame);
    drawBlock(1.2f, 1.1f, length);
    setColour(colour::kGold);
    glTranslatef(0.0f, 1.1f, 0.0f);
    drawBlock(1.4f, 0.06f, length + 0.2f);  // the top
    glPopMatrix();
}

// A panel on a side wall, facing into the room (side -1 = left wall, faces +x).
void drawWallPanel(float side, GLuint texture, float z, float y, float w, float h) {
    glPushMatrix();
    glTranslatef(side * (kWidth / 2.0f - kWall - 0.02f), y, z);
    glRotatef(-side * 90.0f, 0.0f, 1.0f, 0.0f);  // its +z face turns to -side * x
    drawTexturedPanel(texture, w, h);
    glPopMatrix();
}

void drawLobby(const Scene& scene) {
    const float floorY = kPodiumHeight;
    const float lobbyDepth = kLobbyDepth - kWall;
    const float lobbyZ = kHallFrontZ + lobbyDepth / 2.0f;

    setColour(kLobbyFloor);  // the floor, and the red carpet running in from the doors
    glPushMatrix();
    glTranslatef(0.0f, floorY, lobbyZ);
    drawBlock(kWidth - 2.0f * kWall, 0.02f, lobbyDepth);
    setColour(colour::kCarpet);
    drawBlock(3.0f, 0.03f, lobbyDepth);
    glPopMatrix();

    // A ceiling just under the next storey (whose floor slab and volume
    // share that face and would flicker), with two rows of light strips.
    setColour({0.80f, 0.78f, 0.74f});
    glPushMatrix();
    glTranslatef(0.0f, floorY + kStoreyHeight - 0.05f, lobbyZ);
    drawBlock(kWidth - 2.0f * kWall, 0.02f, lobbyDepth);
    glPopMatrix();
    for (float x : {-9.0f, 9.0f})
        for (float z : {8.0f, 14.0f}) {
            glPushMatrix();
            glTranslatef(x, floorY + kStoreyHeight - 0.12f, z);
            drawGlowBlock(10.0f, 0.06f, 0.4f);
            glPopMatrix();
        }

    // The ticket counter on the left, the snack counter on the right with a
    // popcorn machine, and a sign over each.
    drawCounter(-kCounterX, kTicketZ, kTicketLength);
    drawCounter(kCounterX, kSnackZ, kSnackLength);
    glPushMatrix();
    glTranslatef(kCounterX, floorY + 1.16f, kSnackZ - 1.5f);
    setColour(kCurtain);
    drawBlock(0.9f, 0.15f, 0.9f);  // the machine's base
    setColour(kPopcorn);
    glTranslatef(0.0f, 0.15f, 0.0f);
    drawBlock(0.7f, 0.55f, 0.7f);  // popcorn behind the glass
    setColour(kCurtain);
    glTranslatef(0.0f, 0.75f, 0.0f);
    drawBlock(0.9f, 0.2f, 0.9f);  // its roof
    glPopMatrix();
    drawWallPanel(-1.0f, scene.signs[kSignMarquee], kTicketZ, floorY + 3.2f, 7.4f, 1.2f);
    drawWallPanel(1.0f, scene.signs[kSignComingSoon], kSnackZ, floorY + 2.4f, 3.6f, 2.5f);

    // Two round columns either side of the carpet.
    setColour(colour::kConcrete);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * kColumnX, floorY, kColumnZ);
        shapes::cylinder(kColumnRadius, kStoreyHeight, 12, false);
        glPopMatrix();
    }

    // Posters in light boxes on the wall to the hall, and a light over the hall door.
    const Poster wall[] = {kTheKid, kCinemaParadiso, kInterstellar, kTheDeparted};
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glTranslatef(-9.0f + 6.0f * i, floorY + 0.9f, kHallFrontZ);
        setColour(colour::kFrame);
        drawBlock(1.9f, 2.8f, 0.12f);
        glTranslatef(0.0f, 0.2f, 0.07f);
        drawTexturedPanel(scene.posters[wall[i]], 1.6f, 2.4f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef((kHallDoorX0 + kHallDoorX1) / 2.0f, floorY + kHallDoorHeight + 0.2f, kHallFrontZ + 0.05f);
    drawGlowBlock(2.0f, 0.3f, 0.1f);
    glPopMatrix();

    // Benches facing the posters.
    for (float x : {-6.0f, 6.0f}) {
        glPushMatrix();
        glTranslatef(x, floorY, kHallFrontZ + 3.5f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        props::bench();
        glPopMatrix();
    }
}

// A hall seat, simpler than the open-air one (there are 192 of them): a
// seat block and a back, facing -z (the screen).
void drawHallSeat() {
    setColour(colour::kSeat);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.1f);
    drawBlock(0.62f, 0.45f, 0.5f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.22f);
    drawBlock(0.62f, 1.0f, 0.1f);
    glPopMatrix();
}

void drawHall() {
    const float floorY = kPodiumHeight;
    const float hallDepth = kAuditoriumDepth - 2.0f * kWall;

    setColour(kHallFloor);
    glPushMatrix();
    glTranslatef(0.0f, floorY, kAuditoriumZ);
    drawBlock(kWidth - 2.0f * kWall, 0.02f, hallDepth);
    glPopMatrix();

    // Rows on rising platforms. Row r stands r * rise above the floor; the
    // last platform runs back to the wall as a walkway.
    for (int row = 0; row < kHallRows; ++row) {
        const float z = rowZ(row);
        const float rise = row * kRowRise;
        if (row > 0) {
            const float z0 = z - kRowDepth / 2.0f;
            const float z1 = row == kHallRows - 1 ? kHallFrontZ - kWall : z + kRowDepth / 2.0f;
            setColour(kHallFloor);
            glPushMatrix();
            glTranslatef(0.0f, floorY, (z0 + z1) / 2.0f);
            drawBlock(2.0f * kPlatformHalfWidth, rise, z1 - z0);
            glPopMatrix();
        }
        for (float side : {-1.0f, 1.0f})
            for (int seat = 0; seat < kSeatsPerHalfRow; ++seat) {
                glPushMatrix();
                glTranslatef(side * (kAisleHalf + kSeatPitch / 2.0f + seat * kSeatPitch), floorY + rise, z);
                drawHallSeat();
                glPopMatrix();
            }
    }

    // The stage, the screen's black frame and the valance over the curtains.
    const float stageDepth = kStageFrontZ - (-kFrontZ + kWall);
    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, floorY, kStageFrontZ - stageDepth / 2.0f);
    drawBlock(2.0f * kStageHalfWidth, kStageHeight, stageDepth);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, floorY + kScreenBottom - 0.3f, kScreenZ - 0.1f);
    drawBlock(kScreenWidth + 0.6f, kScreenHeight + 0.6f, 0.1f);
    glPopMatrix();
    setColour(kCurtain);
    glPushMatrix();
    glTranslatef(0.0f, floorY + kScreenBottom + kScreenHeight, kScreenZ + 0.5f);
    drawBlock(2.0f * kStageHalfWidth - 6.0f, 1.4f, 0.5f);
    glPopMatrix();

    // Wall lights down both sides, and the projection window high on the wall to the lobby.
    for (float side : {-1.0f, 1.0f})
        for (float z : {-13.0f, -7.0f, -1.0f}) {
            glPushMatrix();
            glTranslatef(side * (kWidth / 2.0f - kWall - 0.08f), floorY + 5.0f, z);
            drawGlowBlock(0.15f, 0.8f, 0.4f);
            glPopMatrix();
        }
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, floorY + 11.0f, kHallFrontZ - kWall - 0.03f);
    drawBlock(3.0f, 1.2f, 0.06f);
    glPopMatrix();
}

}  // namespace

void drawBuilding(const Scene& scene) {
    const Layout& L = scene.layout;
    glPushMatrix();
    glTranslatef(L.building.x, L.building.y, L.building.z);  // T_b

    setColour(colour::kConcrete);
    drawBlock(kWidth + 1.0f, kPodiumHeight, kDepth + 1.0f);  // podium
    drawAuditorium();

    for (int f = 0; f < kStoreys; ++f) {
        glPushMatrix();
        glTranslatef(0.0f, kPodiumHeight + f * kStoreyHeight, 0.0f);  // T_f
        drawStorey(f);
        glPopMatrix();
    }
    drawLobbyRoof();
    drawBladeSign(scene.signs[kSignBlade]);

    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kFrontZ);  // T_e
    drawEntrance(scene.signs[kSignMarquee]);
    glPopMatrix();

    glPopMatrix();
}

void drawInterior(const Scene& scene) {
    const Layout& L = scene.layout;
    glPushMatrix();
    glTranslatef(L.building.x, L.building.y, L.building.z);  // T_b
    drawLobby(scene);
    drawHall();
    glPopMatrix();
}

bool interiorVisible(const Layout& L, const glm::vec3& eye, float doorsOpenDeg) {
    // With the doors shut, the walls hide everything inside from a viewer
    // outside; only a viewer inside the building, or open doors, let it be seen.
    const glm::vec3 local = eye - L.building;
    const bool inside = std::abs(local.x) < kWidth / 2.0f && std::abs(local.z) < kFrontZ &&
                        local.y < kPodiumHeight + kAuditoriumHeight;
    return inside || doorsOpenDeg > 0.0f;
}

void drawEntranceDoors(const Layout& L, float openDeg) {
    glPushMatrix();
    glTranslatef(L.building.x, L.building.y, L.building.z);  // T_b
    glTranslatef(0.0f, kPodiumHeight, kFrontZ);              // T_e

    // Four doors, each turning about its hinge: the two on the left hinge
    // on their left edge, the two on the right on their right edge, so they
    // open outwards like double doors. In a door's own frame its hinge is
    // p = (-+kDoorWidth/2, 0, 0).
    for (int d = 0; d < kDoors; ++d) {
        const bool leftHinge = d < kDoors / 2;
        const glm::vec3 hinge{(leftHinge ? -1.0f : 1.0f) * kDoorWidth / 2.0f, 0.0f, 0.0f};
        const float angle = leftHinge ? -openDeg : openDeg;  // both swing out towards the street
        glPushMatrix();
        glTranslatef((d - (kDoors - 1) / 2.0f) * kDoorPitch, 0.0f, 0.1f);
        glTranslatef(hinge.x, hinge.y, hinge.z);     // T(p): take the hinge back to its place
        glRotatef(angle, 0.0f, 1.0f, 0.0f);          // R: turn about the origin
        glTranslatef(-hinge.x, -hinge.y, -hinge.z);  // T(-p): bring the hinge to the origin
        drawDoor();
        glPopMatrix();
    }
    glPopMatrix();
}

void drawSignBulbs(const Layout& L, int chaseStep) {
    constexpr int kMarqueeBulbs = 12;
    constexpr int kBladeBulbs = 17;
    // Bulb i is lit when (i + step) % 3 == 0: as the step counts up, the lit
    // bulbs move one place along, so the light seems to run around the sign.
    auto lit = [chaseStep](int i) { return (i + chaseStep) % 3 == 0; };

    glPushMatrix();
    glTranslatef(L.building.x, L.building.y, L.building.z);  // T_b

    glPushMatrix();
    glTranslatef(0.0f, kPodiumHeight, kFrontZ);  // T_e
    toMarquee();
    for (int i = 0; i < kMarqueeBulbs; ++i) {  // a row on top of the marquee
        glPushMatrix();
        glTranslatef((i - (kMarqueeBulbs - 1) / 2.0f) * (kSignWidth / kMarqueeBulbs), 1.5f, 0.0f);
        drawBulb(lit(i));
        glPopMatrix();
    }
    glPopMatrix();

    toBladeSign();
    for (int i = 0; i < kBladeBulbs; ++i) {  // down the blade's front edge, top to bottom
        glPushMatrix();
        glTranslatef(0.0f, kBladeHeight - 0.5f - i * 0.75f, 1.25f);
        drawBulb(lit(i));
        glPopMatrix();
    }
    glPopMatrix();
}

// The hall's curtains: each half is 6 pleats in a unit-wide frame, scaled
// to its width about its outer edge, T(edge) S(w) T(-edge), so as it opens
// the pleats bunch up against the side instead of sliding off the stage.
void drawHallShow(const Scene& scene, double time, float curtainOpen) {
    constexpr int kPleats = 6;
    constexpr float kOuterEdge = 11.0f;  // fixed, beside the screen
    constexpr float kHeight = kScreenHeight + kScreenBottom - kStageHeight + 0.2f;
    const Layout& L = scene.layout;
    glPushMatrix();
    glTranslatef(L.building.x, L.building.y + kPodiumHeight, L.building.z);  // T_b, on the hall floor

    if (curtainOpen > 0.02f) {  // the film, only when the curtains let it be seen
        glPushMatrix();
        glTranslatef(0.0f, kScreenBottom, kScreenZ);
        drawSlideshow(scene, time, kScreenWidth, kScreenHeight);
        glPopMatrix();
    }

    const float innerEdge = curtainOpen * (kOuterEdge - 1.4f);  // where the inner edge is now
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * kOuterEdge, kStageHeight, kScreenZ + 0.25f);  // T(edge)
        glScalef(kOuterEdge - innerEdge, 1.0f, 1.0f);                    // S(w)
        for (int k = 0; k < kPleats; ++k) {  // pleat k covers [k, k+1] / kPleats of the unit width, inwards
            setColour(k % 2 == 0 ? kCurtain : kCurtainFold);
            glPushMatrix();
            glTranslatef(-side * (k + 0.5f) / kPleats, 0.0f, k % 2 == 0 ? 0.0f : 0.08f);
            drawBlock(1.0f / kPleats, kHeight, 0.08f);
            glPopMatrix();
        }
        glPopMatrix();
    }
    glPopMatrix();
}

void drawHallBeam(const Layout& L, float alpha) {
    const glm::vec3 b = L.building;
    drawLightBeam(b + glm::vec3(0.0f, kPodiumHeight + 11.4f, kHallFrontZ - kWall - 0.1f),
                  b + glm::vec3(0.0f, kPodiumHeight + kScreenBottom + kScreenHeight / 2.0f, kScreenZ + 0.05f),
                  kScreenWidth / 2.0f, kScreenHeight / 2.0f, alpha);
}

}  // namespace team04
