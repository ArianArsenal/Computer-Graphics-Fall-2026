// team04 - Cinema Multiplex
//
// The zone the city calls. init() works out the plan and records everything
// that never moves in a display list. update() moves the moving parts
// forward with frame.dt; draw() only draws (the list, then the moving parts
// from their state). reset() (F8) puts every motion back to its start.
//
//     py tools\citylab.py run team04      build and walk straight to the plot
//     py tools\citylab.py check team04    the same checks the graders run
//
// Keys at the plot:
//   O  hold the entrance doors open / let them close (they also open by
//      themselves when the visitor comes near; eased, a swing can reverse)
//   P  show the drone's Bézier path with its control polygon
//   M  marker on the hand-computed B(0.5) of the path's first segment
//   L  display list off / on, to compare the draw time (F3)
//   V  marker on the hand-computed canopy vertex (phase 1)

#include "Motion.h"

namespace team04 {

using namespace citylab;

namespace {
// The outer top corner of the canopy at +55 degrees, carried by hand through
// T_b * T_e * T_canopy into plot coordinates (on a 100 m deep plot).
constexpr float kHandVertex[3] = {6.553f, 5.25f, -9.911f};
}  // namespace

class CinemaZone : public Zone {
public:
    void init(Context& ctx) override {
        scene_ = makeScene(ctx.plot());
        for (int i = 0; i < kPosterCount; ++i) scene_.posters[i] = ctx.loadTexture(kPosterFiles[i]);
        for (int i = 0; i < kSignCount; ++i) scene_.signs[i] = ctx.loadTexture(kSignFiles[i]);
        scene_.craneBoomKeys = loadKeyframes(ctx.assetPath("assets/crane_keys.txt"));
        if (scene_.craneBoomKeys.size() < 2) ctx.log("assets/crane_keys.txt is missing or empty; the crane's boom stays still");

        staticList_ = glGenLists(2);
        glNewList(staticList_, GL_COMPILE);
        drawStaticScene(scene_);
        glEndList();
        interiorList_ = staticList_ + 1;  // drawn only when it can be seen
        glNewList(interiorList_, GL_COMPILE);
        drawInterior(scene_);
        glEndList();

        motion_ = startMotion(scene_);
        addColliders(ctx, scene_.layout);
        ctx.log("Cinema Multiplex on plot " + ctx.plot().id);
    }

    void update(const Frame& frame) override { advanceMotion(motion_, scene_, frame); }

    void draw(const Context& ctx) const override {
        if (useList_)
            glCallList(staticList_);
        else
            drawStaticScene(scene_);
        if (motion_.interiorShown) {
            if (useList_)
                glCallList(interiorList_);
            else
                drawInterior(scene_);
        }
        drawLamps(scene_.layout, 1.0f - ctx.frame().daylight);
        drawMotion(scene_, motion_, 1.0f - ctx.frame().daylight);

        if (showMarker_) {
            glColor3f(1.0f, 0.0f, 1.0f);
            glPushMatrix();
            glTranslatef(kHandVertex[0], kHandVertex[1], kHandVertex[2]);
            shapes::sphere(0.25f, 8, 6);
            glPopMatrix();
        }
    }

    void reset() override { motion_ = startMotion(scene_); }

    void onKey(int key) override {
        if (key == 'l') useList_ = !useList_;
        if (key == 'v') showMarker_ = !showMarker_;
        onMotionKey(motion_, key);
    }

private:
    Scene scene_;
    MotionState motion_;
    GLuint staticList_ = 0;
    GLuint interiorList_ = 0;
    bool useList_ = true;
    bool showMarker_ = false;
};

}  // namespace team04

CITYLAB_REGISTER_ZONE(team04::CinemaZone);
