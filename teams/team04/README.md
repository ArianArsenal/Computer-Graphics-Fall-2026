# team04 · Cinema Multiplex

This folder belongs to your team alone. Do not change anything outside
`teams/team04/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Arian Mohseni | 40131902 | ArianArsenal |
| Mohammad Hossein Fayyaz | 40131031 | mHoseinFayaz |

## Place

- Plot: CU-4 (Culture & Education district), 80 × 100 m
- Place from `city/places.json`: `cinema` · سینما · Cinema Multiplex
- The idea in one paragraph: a night-out cinema on a public plaza. A red
  carpet runs from the street gate straight to the glass lobby of a
  two-storey multiplex, under a curved canopy with a marquee. A giant film
  reel on a pylon marks the plot from the street; a striped ticket and
  popcorn kiosk, poster stands and a leaning billboard line the plaza. Behind
  the plaza, an open-air cinema (screen, rising rows of seats, projector
  booth) sits on the left and a car park with a raised barrier on the right.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | The plot modelled with transformations: building hierarchy, reusable parts, handmade shapes | done |
| 2 | The plot animated: camera crane, eased doors and barrier, a Bézier drone loop, popcorn particles, a walkable lobby and hall | done |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| O | Hold the entrance doors open / let them close (they also open by themselves within 6 m) |
| P | Show the drone's Bézier path with its control polygon and control points |
| M | Show a magenta sphere on the hand-computed B(0.5) of the path's first segment |
| L | Display list off / on (compare the draw time with F3) |
| V | Show a magenta marker on the hand-computed canopy vertex |
| F8 | Put every motion back to its start |

## Sources and licences

We made every part ourselves. The benches, flower beds and park lamps are
`citylab::props` from the course SDK.

The film posters in `assets/posters/` are not ours. We resized them to
256 × 384 px and show them on the poster stands and the billboard, as a
cinema would, for this course project only.

| File | Film | Source | Licence |
|---|---|---|---|
| `the-kid.jpg` | The Kid (1921) | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:The_Kid_(1921)_poster.jpg) | Public domain |
| `12-angry-men.jpg` | 12 Angry Men (1957) | [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:12_Angry_Men_(1957_film_poster).jpg) | Public domain |
| `cinema-paradiso.jpg` | Cinema Paradiso (1988) | [Wikipedia](https://en.wikipedia.org/wiki/File:CinemaParadiso.jpg) | © the distributor; non-free, used under fair use |
| `children-of-heaven.jpg` | Children of Heaven (1997) | [Wikipedia](https://en.wikipedia.org/wiki/File:Children_of_heaven.jpg) | © the distributor; non-free, used under fair use |
| `eternal-sunshine.jpg` | Eternal Sunshine of the Spotless Mind (2004) | [Wikipedia](https://en.wikipedia.org/wiki/File:Eternal_Sunshine_of_the_Spotless_Mind.png) | © Focus Features; non-free, used under fair use |
| `the-departed.jpg` | The Departed (2006) | [Wikipedia](https://en.wikipedia.org/wiki/File:Departed234.jpg) | © Warner Bros.; non-free, used under fair use |
| `interstellar.jpg` | Interstellar (2014) | [Wikipedia](https://en.wikipedia.org/wiki/File:Interstellar_film_poster.jpg) | © Paramount / Warner Bros.; non-free, used under fair use |
| `avengers-doomsday.jpg` | Avengers: Doomsday (2026) | [Wikipedia](https://en.wikipedia.org/wiki/File:Avengers_Doomsday_poster.jpg) | © Marvel Studios; non-free, used under fair use |

The sign lettering in `assets/signs/` (`coming-soon.png`, `marquee.png`,
`blade.png`) is our own, drawn with a small script.

---

# Phase 1 report · Build the Plot

## Plan of the plot

![Top view of the plot with the structures named](report/map.jpg)

```
z = -50  ┌─────────────────────────────────────────────────────────┐  (back)
         │ screen          ┌──────────────────────────┐   P  P    │
         │ ═════           │   auditorium block       │   car park │
         │ seats ▪▪▪▪▪▪▪   │   (16 m)                  │   ▭ │ ▭    │
         │ seats ▪▪▪▪▪▪▪   ├──────────────────────────┤   ▭ │ ▭    │
         │  (open-air)     │   lobby, 2 storeys (12 m) │   ▭ │ ▭    │
         │ projector ■     └──────╮ doors/canopy ╭────┘  barrier ╱ │
z ≈ -11  │═══════════════ plaza ══╡ red carpet ╞═════════════════│
         │   lawn island          ║            ║    lawn island    │
         │                  poster║            ║poster   kiosk ▣   │
         │   lawn island          ║            ║                   │
         │       film reel ◎      ║            ║    billboard ▱    │
         │  trees                 ║            ║            trees  │
z = +50  └───────────────────────── gate ─────────────────────────┘  (street)
       x = -40                                                 x = +40
```

The code: `src/Layout.*` (all positions, derived from `plot()`),
`src/Parts.*` (reusable parts and handmade shapes), `src/Building.cpp`
(the building hierarchy), `src/Site.cpp` (ground, kiosk, landmark, open-air
cinema, parking, plaza), `src/CinemaZone.cpp` (the zone, display list,
keys).

## Table 1: minimums

| Item | Required | In our plot | Where |
|---|---|---|---|
| Ground and paths | whole plot designed, no empty area > 20 × 20 m, paths to every main structure | lawn, paved plaza with bands and three lawn islands, red carpet gate → doors, gravel open-air area and asphalt car park, both opening onto the plaza | `drawGround` (Site.cpp) |
| Main structures | ≥ 3, each ≥ 8 parts, one ≥ 2 storeys or > 8 m | (1) cinema building: 2 storeys, 16.6 m, > 100 parts; (2) kiosk: 16 parts; (3) open-air cinema: screen 11 parts + booth 3 + 42 seats; (4) car park: 9 cars, booth, barrier | `drawBuilding`, `drawKiosk`, `drawOpenAirCinema`, `drawParking` |
| Landmark | ≥ 5 parts, ≥ 4 m, seen from the street | film reel on a pylon: plinth, gold ring, post, rim, 6 spokes, hub, 5 film frames with pictures (20 parts), 10.5 m high, near the gate | `drawLandmark` (Site.cpp) |
| Base transforms | T, R, S in many places; non-uniform S in ≥ 3 parts; a rotation about an axis other than y | `drawBlock` scales a unit cube by `glScalef(w, h, d)` for every wall, slab, column, screen and step; rotations about x (reel rim, marquee −12°, awning 25°, braces 22°, seat backs −10°, projector lens) and about z (reel spokes, film frames, barrier arm) | `Parts.cpp`, `Building.cpp`, `Site.cpp` |
| Rotation about a point | ≥ 2 parts, T(p)·R·T(−p) | the half-open entrance door (hinge on its left edge, Ry −70°); the raised car-park barrier (pivot at the post, Rz −70°) | `drawEntrance` (Building.cpp), `drawParking` (Site.cpp) |
| Reused geometry | ≥ 3 own geometries × ≥ 5 instances, placed by data or rule | `drawCinemaSeat` × 42 (nested loop over rows and seats), `drawWindow` × 18 (loop over bays), `drawTree` × 10, `drawPosterStand` × 6, `drawCar` × 9 (arrays in `Layout`) | `Parts.cpp`, `Layout.cpp` |
| Handmade shapes | ≥ 2 closed shapes, one with ≥ 10 faces | curved canopy (ring sector slab, 4·16 + 2 = 66 faces, `GL_QUAD_STRIP` + `GL_QUADS`); ramp wedge (5 faces, `GL_QUADS` + `GL_TRIANGLES`); also the popcorn bucket (bonus 4) | `drawArcCanopy`, `drawRampWedge`, `drawRevolvedMesh` |
| Hierarchy | 3 levels, ≥ 12 parts at the last level | building → storey → window: 18 windows and 22 pilasters at the last level; building → entrance → doors, steps, ramp, canopy, marquee | `drawBuilding` (Building.cpp) |

## The hierarchy

```
plot frame (set by the city)
└── building                    T_b = T(0, 0, −29)
    ├── podium, auditorium (fins, cornice, air handlers), lobby roof, blade sign
    ├── storey f (f = 0, 1)     T_f = T(0, 0.6 + 6f, 0)
    │   ├── volume, floor slab, 11 pilasters
    │   └── window w            T_w = T(−19.8 + 4.4w, 1.2, 17)
    │       └── pane, 2 jambs, head, mullion, transom, sill
    └── entrance                T_e = T(0, 0.6, 17)
        ├── door d              T(−2.85 + 1.9d, 0, 0.1)   (door 1: · T(p) · Ry(−70°) · T(−p))
        ├── 3 steps, ramp       T(7.2, −0.6, 0.5)
        ├── canopy              T(0, 4.2, −2.5)
        └── marquee             T(0, 4.65, 4.4) · Rx(−12°)
```

A window's matrix is the product of the matrices on its path from the root:
**M = T_b · T_f · T_w**. Each level is written only against its parent.
Parent-move test: change only `L.building` in `Layout.cpp`, here from
`x = 0` to `x = 8`. The podium, auditorium, storeys, windows, doors,
canopy, marquee and blade sign all move 8 m together; nothing else on the
plot changes.

| Before (x = 0) | After (x = 8, only T_b changed) |
|---|---|
| ![](report/move-before.jpg) | ![](report/move-after.jpg) |

## Math in code

**The open door** (Building.cpp, `drawEntrance`). In the door's own frame
the panel spans x ∈ [−0.9, 0.9] and the hinge is p = (−0.9, 0, 0):

```
M_door = T_b · T_e · T(x_d, 0, 0.1) · T(p) · Ry(−70°) · T(−p)
```

Read right to left on a vertex: T(−p) brings the hinge to the origin,
Ry(−70°) turns the leaf about the origin (negative, so it swings out
towards the street), T(p) takes the hinge back. The hinge is a fixed point:
T(p) · Ry · T(−p) · p = T(p) · Ry · 0 = T(p) · 0 = p.

**The barrier** (Site.cpp, `drawParking`). The arm lies along x, centred on
its origin; the pivot is its end at the post, p = (2.8, 0.06, 0):

```
M_arm = T(x_post − 2.8, 1, z_barrier) · T(p) · Rz(−70°) · T(−p)
```

The free end (−2.8, 0.06, 0) → T(−p) → (−5.6, 0, 0) → Rz(−70°) →
(−5.6 cos 70°, 5.6 sin 70°, 0) = (−1.92, 5.26, 0): the arm points up.

**The leaning billboard** (bonus 2). `multShearXByY(0.25)` multiplies the
current matrix by

```
| 1  0.25  0  0 |
| 0  1     0  0 |      x' = x + 0.25 y
| 0  0     1  0 |
| 0  0     0  1 |
```

stored column-major for `glMultMatrixf`:
`{1,0,0,0,  0.25,1,0,0,  0,0,1,0,  0,0,0,1}`.

## Hand calculation of a vertex

The canopy (`drawArcCanopy(2.5, 8, 55°, 0.45, 16)`) puts its vertices at
(r sin a, y, r cos a). Take the outer top corner at a = +55°:

```
v_local = (8 sin 55°, 0.45, 8 cos 55°) = (6.553, 0.450, 4.589)
T(0, 4.2, −2.5)  → (6.553, 4.650, 2.089)     canopy in the entrance frame
T_e = T(0, 0.6, 17) → (6.553, 5.250, 19.089)   entrance in the building frame
T_b = T(0, 0, −29)  → (6.553, 5.250, −9.911)   building in the plot frame
```

Press **V** at the plot: a magenta sphere is drawn at (6.553, 5.25, −9.911).
It sits exactly on the right front corner of the canopy, so the calculation
matches what OpenGL computes.

![The V marker on the canopy corner](report/marker-v.jpg)

## Order experiment

In `drawEntrance`, swap T(p) and T(−p) for the open door
(`T(−p) · Ry(−70°) · T(p)`). The point that stays fixed is now
−p = (0.9, 0, 0), the door's **right** edge, not its hinge:
T(−p) · Ry · T(p) · (0.9, 0, 0) = T(−p) · Ry · 0 = (0.9, 0, 0).
The free left edge (−0.9, 0, 0) → T(p) → (−1.8, 0, 0) → Ry(−70°) →
(−0.62, 0, −1.69) → T(−p) → (0.28, 0, −1.69): the door swings 1.69 m
**into** the lobby instead of out to the street, through its neighbour,
and disappears behind the glass. Matrix products do not commute; the order
decides which point stays fixed.

| Before: T(p) · R · T(−p), the door opens out | After: T(−p) · R · T(p), the door swings into the lobby |
|---|---|
| ![](report/order-before.jpg) | ![](report/order-after.jpg) |

## Bonus

1. **Display list (3).** `init()` records everything static once
   (`drawStaticScene`); `draw()` calls the list. **L** switches it off to
   compare the draw time with F3. Measured with `check` (three runs each,
   Intel Iris Plus): **with the list 3.15 / 3.17 / 3.23 ms**, **without it
   3.64 / 3.40 / 3.40 ms** per `draw()`, about 8 % faster with the list.
   The vertex count is the same either way (56 016 per frame): a display
   list saves the CPU from re-issuing every call, it does not draw less.
2. **Shear with `glMultMatrixf` (2).** The leaning billboard; the matrix is
   above.
3. **Recursive tree (3).** `drawBranch` draws one branch and calls itself
   twice at its tip, the children turned 180° apart about y, tilted 35°
   about z, 0.7 × as long and 0.65 × as thick. Depth 3: 1 + 2 + 4 + 8 = 15
   branches and 8 leaf clusters per tree; ≈ 1 200 vertices each, 10 trees.
4. **Surface of revolution (2).** The popcorn bucket on the kiosk:
   `makeRevolvedMesh` turns a profile (r, y) about y with our own
   Ry(φ) = [cos φ 0 sin φ; 0 1 0; −sin φ 0 cos φ], 14 steps, once in
   `init()`.

## Check

`py tools\citylab.py check team04` on plot CU-4: **0 failed, 0 warnings**.
Vertex budget 56 016 of 100 000; draw() ≈ 3.2 ms; 38 colliders; gate open;
every vertex inside the plot; push/pop and glBegin/glEnd balanced. `lint`:
no rule broken.

## Screenshots

From the gate at eye height, from above, and close to the landmark (taken
with the city's screenshot option at fixed camera positions):

![From the gate](report/gate-eye.jpg)

![From above](report/top.jpg)

![The film reel](report/reel-close.jpg)

## Contributions and tools

- **Arian Mohseni and Mohammad Hossein Fayyaz** worked together on every
  part of the project, on the same laptop: the idea and design of the plot,
  the code, the checks, the screenshots and this report. Both of us can
  explain any part of it.
- **Tools used:** Claude Code (Anthropic) as an AI coding assistant for the
  code, the report text and debugging.
- **Outside sources:** none besides the course SDK (`citylab::shapes`,
  `citylab::props`) and the phase document.

---

# Phase 2 report · Animate the Plot

The cinema comes alive for a premiere night:
- A camera crane films the red carpet, and a drone films the plaza from the air.
- Popcorn bursts out of the giant bucket on the kiosk.
- The doors open for visitors, a valet car parks behind its barrier, and the screens play films.
- Searchlights sweep the night sky.

The new code:
- **`src/Motion.h/.cpp`:** every moving value lives in one struct, `MotionState`. Only `advanceMotion()` changes it
  (called from `update()`, with `frame.dt`); the draw functions only read it. `reset()` (F8) replaces it with
  `startMotion()`.
- **`src/Anim.h`:** the oscillator, smoothstep and `Tween`.
- **`src/Bezier.*`:** our cubic Bézier, the Catmull-Rom loop and the arc-length table.
- **`src/Crane.*`:** the animated hierarchy and the keyframes from the file.
- **`src/Particles.*`:** the popcorn.

Every speed, duration and angle is a named constant with its unit (`kDoorsSeconds`, `kDroneSpeed` in m/s,
`kReelDegPerSecond`, …).

## Table 1: minimums

| Item | Required | In our plot | Where |
|---|---|---|---|
| Moving elements | ≥ 6 in ≥ 3 areas, one seen from the gate | 12 moving elements (table below) in 6 areas: entrance, plaza, car park, open-air cinema, roof/sky, inside the building. From the gate you see the crane, the drone, the banners, the popcorn and the reel. | `drawMotion` (Motion.cpp) |
| Moving hierarchy | 3 nested levels, 2 joints at once, each ≥ 30° or 1 m | The camera crane: dolly → column → boom → head → reels. 3 joints move together: yaw ±35° (70°), boom 20°…58° (38°), head tilt ±25° (50°). | `drawCameraCrane`, `craneAnglesAt` (Crane.cpp) |
| Easing | 2 eased motions ≥ 1 s, one on a key, one on time; one a ≥ 45° rotation about a point | **Doors**: key O or the sensor, 0 → 70° about each hinge, 1.5 s, smoothstep, `Tween` (restarts from where it is). **Barrier**: on the 18 s valet cycle, 0 → 70° about its post, 1.5 s. Also the car (5 s), the curtains (3 s) and the slide crossfades (1 s). | `drawEntranceDoors` (Building.cpp), `valetTimeline` (Motion.cpp), `drawBarrierArm` (Site.cpp), `Tween` (Anim.h) |
| Bézier path | ≥ 3 cubic segments, ≥ 30 m, C1 joints, object facing its motion, shown with a key | A closed loop of 7 cubic segments, 187.1 m long, C1 at all 7 joints (numbers below). The drone faces B′(t). Key P shows the curve, the control polygons and the points. | `BezierPath`, `CubicBezier` (Bezier.cpp), `drawDrone`, `drawPath` (Motion.cpp) |
| Particle system | ≥ 100 at once; gravity + another acceleration; random direction, speed, life; size or colour with age | 150 popcorn kernels. Gravity + air drag. Random direction in a 35° cone, speed 4–6 m/s, life 1.4–2.4 s. Each kernel grows 0.05 → 0.14 m and turns yellow → white with age. | `ParticleSystem` (Particles.cpp) |
| Phase 1 plot | all phase 1 minimums kept, feedback fixed; F8 resets | All phase 1 structures are still there. The TA's feedback was that `draw()` took ≈ 10 ms on CI; see *Phase 1 feedback* below. F8 calls `startMotion()`, which rebuilds the whole state (the particles use the same seed). | `CinemaZone::reset` |

## Moving elements

| # | Element | What it means at a cinema | Motion | Parameters | Starts | Principle |
|---|---|---|---|---|---|---|
| 1 | Entrance doors (4) | the doors open for arriving guests | rotation about each hinge, T(p)·Ry·T(−p) | 0 → 70°, 1.5 s, smoothstep | **sensor**: eye within 6 m; **O** holds them open | slow in / slow out; reverses from where it is |
| 2 | Camera crane | films the stars on the red carpet | 3 joints of a hierarchy | yaw ±35° / 14 s; boom from keyframes 20…58°; head −20° ± 25° / 6 s; reels 180°/s | always | arcs: the camera head moves on arcs |
| 3 | Camera drone | aerial shots of the premiere | Bézier loop, constant speed, faces B′(t) | 6 m/s, loop 31.2 s; rotors 1 800°/s | always | — |
| 4 | Popcorn | the kiosk's giant bucket pops | particles, Euler steps | 150, g = 9.81, drag 1.2/s | always | — |
| 5 | Valet car | a valet parks a guest's car | translation down the aisle; the wheels roll | 31.5 m in 5 s (6.3 m/s on average, 9.5 m/s at its fastest), waits, backs out; wheel angle = distance / 0.33 m | time, 18 s cycle | slow in / slow out |
| 6 | Car-park barrier | lets the valet in and out | rotation about its post, T(p)·Rz·T(−p) | 0 → 70°, 1.5 s | time, same cycle | **anticipation**: it lifts 1 s before the car moves |
| 7 | Lamp banners (8) | premiere banners in the breeze | x = c + A sin(2πt/T + φ) about the bracket | ±12°, T = 2.6 s, 4 phases | always | secondary action |
| 8 | Film-reel landmark | the cinema's sign turns | rotation about its hub | 36°/s (6 rpm) | always | — |
| 9 | Searchlights (2) | the classic premiere searchlights | rotation about y (oscillator) | ±35°, T = 9 s, half a swing apart; beams after dusk | always (seen at night) | — |
| 10 | Open-air screen | the open-air cinema plays a show | each slide grows about its centre, T(c)·S·T(−c); crossfade | 8 posters × 6 s; ×1.00 → 1.03; fade 1 s smoothstep | always | slow in / slow out (fade) |
| 11 | Hall curtains | the curtains open when you take your seat | the pleats scale about the outer edge, T(e)·S(w)·T(−e) | width 11 m → 1.4 m, 3 s, smoothstep | visitor enters the hall | slow in / slow out |
| 12 | Hall screen | the film in the hall | the same slideshow, shown only while the curtains are open | as 10 | the curtains open | — |
| 13 | Sign bulbs, projector beams | the marquee's chasing bulbs and the projector light | colour and brightness only (not counted as moving) | 6 steps/s; flicker = two sines | always | — |

Parts that work together:
- **Wheels and car:** the wheels turn by the distance the car drives divided by their radius, so they roll without
  slipping.
- **Barrier and car:** the barrier is up before the car reaches it, and drops only after the car has passed.
- **Visitor, doors and curtains:** the doors follow the visitor's distance, and the curtains follow the visitor
  entering the hall. The hall film only plays while the curtains are open.
- **Crane head and boom:** the head subtracts the boom's pitch, so the camera stays aimed at the carpet whatever
  the boom does.

## The crane's tree

```
plot frame
└── dolly        T(11, 0, 27)                                      the base, on the plaza
    └── column   Ry(θ1(t))                                          joint 1
        └── boom T(0, 2.4, 0) · Rz(θ2(t))                           joint 2, the pivot on top of the column
            └── head  T(6, 0, 0) · Rz(θ3(t))                        joint 3, at the boom's tip
                └── 2 film reels  T(±0.2, …) · Rz(180° · t)          the magazine
```

The joint angles over time (t in seconds):
- θ1(t) = 180° + 35° · sin(2πt / 14)
- θ2(t) = the keyframes in `assets/crane_keys.txt`, eased (bonus 4)
- θ3(t) = −θ2(t) − 20° + 25° · sin(2πt / 6)

The head's matrix is M(t) = T(dolly) · Ry(θ1) · T(0, 2.4, 0) · Rz(θ2) · T(6, 0, 0) · Rz(θ3).
- Each joint turns about its own pivot: the translation before each rotation moves the origin to that pivot.
- The final coordinates of the parts are never computed by hand.
- Changing only `L.crane` in `Layout.cpp` moves the whole crane, with all its motion.

| t = 1 s: θ1 ≈ 195°, boom low (θ2 ≈ 27°) | t = 8.5 s: θ1 ≈ 158°, boom high (θ2 ≈ 56°) |
|---|---|
| ![](report/p2-crane-1.jpg) | ![](report/p2-crane-2.jpg) |

## Easing

We use smoothstep, s(u) = u²(3 − 2u) = 3u² − 2u³, with u = (t − t₀) / D clamped to [0, 1] (`Anim.h`).

- **Slope:** s′(u) = 6u − 6u² = 6u(1 − u), so **s′(0) = 0** and **s′(1) = 0**.
- **Speed:** a part moving from A to B is at A + (B − A)·s(u), so its speed is (B − A)·s′(u) / D. That speed is 0
  at both ends: the part starts from rest, speeds up, and comes to rest again without a jolt.
- **Fastest point:** the middle, s′(½) = 1.5, so 1.5 times the speed of a linear motion.
- **Compared with linear:** a linear motion (s′ = 1 everywhere) would jump from 0 to full speed at the start and
  stop dead at the end.

`Tween` handles a key pressed mid-motion. `retarget()` takes the current value as the new start, so a door caught
half-open turns back from where it is instead of jumping.

The doors turn about their hinges (`Building.cpp`, `drawEntranceDoors`):
`T_b · T_e · T(x_d, 0, 0.1) · T(p) · Ry(±θ(t)) · T(−p)`, with the hinge p = (∓0.9, 0, 0) in the door's own frame.

## Math in code: the Bézier path

The drone flies a closed loop through 7 points:
- W0 (0, 16, 38) over the front of the plaza;
- W1 (22, 15, 28) and W2 (26, 19, 2) along the right;
- W3 (12, 24, −22) and W4 (−12, 24, −22) over the building;
- W5 (−26, 21, 2) and W6 (−22, 15, 28) back along the left.

**Catmull-Rom (bonus 3).** Each piece of the loop is turned into a cubic Bézier:
- P0 = Wᵢ, P1 = Wᵢ + (Wᵢ₊₁ − Wᵢ₋₁)/6, P2 = Wᵢ₊₁ − (Wᵢ₊₂ − Wᵢ)/6, P3 = Wᵢ₊₁.
- **Why /6:** the Catmull-Rom tangent at Wᵢ is mᵢ = (Wᵢ₊₁ − Wᵢ₋₁)/2. A cubic Bézier leaves P0 with velocity
  3(P1 − P0), so P1 = P0 + mᵢ/3.

The control points:

| Segment | P0 | P1 | P2 | P3 |
|---|---|---|---|---|
| 0 | (0, 16, 38) | (7.333, 16, 38) | (17.667, 14.5, 34) | (22, 15, 28) |
| 1 | (22, 15, 28) | (26.333, 15.5, 22) | (27.667, 17.5, 10.333) | (26, 19, 2) |
| 2 | (26, 19, 2) | (24.333, 20.5, −6.333) | (18.333, 23.167, −18) | (12, 24, −22) |
| 3 | (12, 24, −22) | (5.667, 24.833, −26) | (−5.667, 24.5, −26) | (−12, 24, −22) |
| 4 | (−12, 24, −22) | (−18.333, 23.5, −18) | (−24.333, 22.5, −6.333) | (−26, 21, 2) |
| 5 | (−26, 21, 2) | (−27.667, 19.5, 10.333) | (−26.333, 15.833, 22) | (−22, 15, 28) |
| 6 | (−22, 15, 28) | (−17.667, 14.167, 34) | (−7.333, 16, 38) | (0, 16, 38) |

**C1 at every joint.** Two segments meet with C1 continuity when P3 = Q0 and P3 − P2 = Q1 − Q0:

| Joint | P3 − P2 (end of segment i) | Q1 − Q0 (start of segment i+1) |
|---|---|---|
| 0 → 1 at W1 | (4.333, 0.5, −6) | (4.333, 0.5, −6) |
| 1 → 2 at W2 | (−1.667, 1.5, −8.333) | (−1.667, 1.5, −8.333) |
| 2 → 3 at W3 | (−6.333, 0.833, −4) | (−6.333, 0.833, −4) |
| 3 → 4 at W4 | (−6.333, −0.5, 4) | (−6.333, −0.5, 4) |
| 4 → 5 at W5 | (−1.667, −1.5, 8.333) | (−1.667, −1.5, 8.333) |
| 5 → 6 at W6 | (4.333, −0.833, 6) | (4.333, −0.833, 6) |
| 6 → 0 at W0 (closes the loop) | (7.333, 0, 0) | (7.333, 0, 0) |

They are equal by construction: both are (Wᵢ₊₁ − Wᵢ₋₁)/6. The joint is the midpoint of P2 and Q1, and the drone
never turns suddenly.

**B(0.5) of segment 0 by de Casteljau, by hand** (our own `CubicBezier::at` does the same lerps):

```
level 1   a = (P0 + P1)/2 = (3.6667, 16,    38)
          b = (P1 + P2)/2 = (12.5,   15.25, 36)
          c = (P2 + P3)/2 = (19.8333, 14.75, 31)
level 2   d = (a + b)/2   = (8.0833, 15.625, 37)
          e = (b + c)/2   = (16.1667, 15,   33.5)
level 3   B(0.5) = (d + e)/2 = (12.125, 15.3125, 35.25)
```

Check with Bernstein: (P0 + 3P1 + 3P2 + P3)/8 = (97, 122.5, 282)/8 = (12.125, 15.3125, 35.25).

**Key M** draws a magenta sphere at exactly (12.125, 15.3125, 35.25), which is `kHandMidpoint` in Motion.cpp. In
the picture it sits on the yellow curve that **P** draws.

| Key P: the curve (yellow), control polygons (grey), joints (magenta), inner control points (cyan) | Key M: the sphere at B(0.5) on the curve |
|---|---|
| ![](report/p2-path.jpg) | ![](report/p2-midpoint.jpg) |

**The direction of motion.** B′(t) = 3[(1−t)²(P1−P0) + 2(1−t)t(P2−P1) + t²(P3−P2)] (`CubicBezier::tangent`).
- The drone turns about y to its heading: yaw = atan2(d.x, d.z).
- It pitches its nose to the climb: −asin(d.y), with d = B′ / |B′|.
- Its nose is +z in its own frame.

**Constant speed (bonus 2).** `catmullRomLoop` samples each segment at 48 equal steps of t and stores the
cumulative chord length (an arc-length table, 336 entries, 187.1 m).
- Every frame the drone advances its distance by 6 m/s × dt.
- `locate()` binary-searches the table and interpolates between the two neighbouring samples to get (segment, t).
- **Before / after:** at the same loop time (31.2 s), equal steps in t (4.45 s per segment) would make the drone's
  speed |B′(t)| / 4.45 s vary between **4.94 and 7.05 m/s**. The segments differ in length (24.9 to 28.8 m), and so
  does the speed inside each one. With the table it flies at **6.0 m/s** everywhere.

## Particle system

Popcorn from the bucket's mouth on the kiosk roof, centred at (16, 5, 14). The update in
`ParticleSystem::advance` is, for every particle, every frame:

```
a = g − k·v          g = (0, −9.81, 0) m/s²,  k = 1.2 1/s (air drag on light popcorn)
v = v + a·Δt
p = p + v·Δt         (semi-implicit Euler: the new velocity moves the particle)
age = age + Δt;  if age ≥ life or it lands on the kiosk roof / ground → respawn
```

- **New particles (emitter):**
  - direction: uniform in a cone of 35° about +y;
  - speed: 4–6 m/s;
  - life: 1.4–2.4 s;
  - start point: random on the 0.5 m mouth.
- **Randomness:** `std::mt19937` with seed 4, so F8 gives the same burst.
- **Count:** 150 particles, always. A dead particle is reborn in place, so the count never grows, and at the start
  they are spread over their lives.
- **Age:**
  - size 0.05 → 0.14 m over the first 0.3 s (the kernel pops);
  - colour yellow → white over 0.5 s.
- **Drawing:** all 150 cubes are drawn in one `glBegin(GL_QUADS)`.

**One particle, two steps of Δt = 0.1 s**, from p₀ = (16, 5, 14) with v₀ = (1, 5, 0):

```
step 1  a₀ = (0, −9.81, 0) − 1.2·(1, 5, 0)        = (−1.2, −15.81, 0)
        v₁ = v₀ + 0.1·a₀                          = (0.88, 3.419, 0)
        p₁ = p₀ + 0.1·v₁                          = (16.088, 5.3419, 14)
step 2  a₁ = (0, −9.81, 0) − 1.2·(0.88, 3.419, 0) = (−1.056, −13.9128, 0)
        v₂ = v₁ + 0.1·a₁                          = (0.7744, 2.02772, 0)
        p₂ = p₁ + 0.1·v₂                          = (16.16544, 5.544672, 14)
```

The drag slows it sideways (1 → 0.77 m/s) and gravity plus drag brake the climb (5 → 2.03 m/s).

![Popcorn bursting from the kiosk's bucket](report/p2-popcorn.jpg)

## Bonus

1. **Periodic motion (2).** `Oscillator` in `Anim.h`, x(t) = c + A sin(2πt/T + φ).
   - **Banners:** 8 banners on the carpet lamps, A = 12°, T = 2.6 s, φ = 0, π/2, π, 3π/2. Each pair across the
     carpet shares one phase, a quarter of a turn behind the pair before, so a wave runs down the carpet
     (`startMotion`, `drawBanners`).
   - **Also periodic:** the crane's yaw and tilt, and the searchlights.
2. **Constant speed on the path (3).** The arc-length table, explained above.
3. **Catmull-Rom (3).** The loop through 7 given points, converted to Bézier segments. Control points and the C1
   check are above (`BezierPath::catmullRomLoop`).
4. **Keyframes from a file (2).** `assets/crane_keys.txt` holds 6 keys of (time, boom angle).
   - `loadKeyframes(ctx.assetPath(...))` reads them in `init()`.
   - `sampleKeyframes` eases between neighbouring keys with smoothstep, looping over the last key's time.
   - Editing the file changes the crane's motion after a restart, without a rebuild.

## The interior and other additions

The building can now be entered:
- **Walls:** the ground floor and the hall are walls, not solid blocks; from outside it looks the same as in
  phase 1.
- **Lobby:** ticket and snack counters, a popcorn machine, poster light boxes, columns and benches.
- **Hall:** 8 rows × 24 seats on platforms 0.35 m apart (each one a walkable step), a centre aisle to climb the
  rows, a stage, curtains and an 18 × 8 m screen.
- **Colliders:** the walls have openings for the doors and the hall doorway, and there are colliders for the
  podium, the steps, the counters, the stage and the seat rows (79 colliders in all).

Outside, there are also:
- velvet ropes on gold posts along the carpet. Each rope is a quadratic Bézier; its middle control point is
  lowered by 2 × 0.3 m, because B(0.5) = (P0 + 2P1 + P2)/4 only goes half of P1's way down, so the rope sags 0.3 m;
- the chasing bulbs and the searchlights;
- lettering on the marquee, the blade sign and the billboard: "COMING SOON · 18 DEC 2026" next to Avengers:
  Doomsday.

| The doors open as you come near | The lobby |
|---|---|
| ![](report/p2-doors.jpg) | ![](report/p2-lobby.jpg) |

| The hall: the curtains have opened and the film plays | Night: searchlights, chasing bulbs, lamps |
|---|---|
| ![](report/p2-hall.jpg) | ![](report/p2-night.jpg) |

| The open-air screen's slideshow | The velvet ropes |
|---|---|
| ![](report/p2-openair.jpg) | ![](report/p2-ropes.jpg) |

## Phase 1 feedback and performance

The TA's phase 1 check on CI measured `draw()` at ≈ 10 ms (a warning; the limit is 6 ms). Locally it was 3.2 ms,
so the CI machine is slower. This phase adds a lot of motion, so we cut the cost per frame:
- **Two display lists:** everything that does not move is in a display list. The interior is a **second list**,
  drawn only when it can be seen: from inside the building, or through open doors (`interiorVisible`). With the
  doors shut the walls hide it completely, so skipping it changes nothing on screen. This is occlusion culling.
  Outside the building, a frame has 73 974 vertices instead of about 90 000.
- **Popcorn in one batch:** the 150 kernels are drawn in one `glBegin/glEnd`, with the cube corners computed
  directly, instead of 150 matrix push / translate / pop calls.

## Check

`py tools\citylab.py check team04` on plot CU-4: **PASS, 0 failed, 0 warnings**.
- `draw()` takes 3.9–4.4 ms on average on our laptop.
- 73 974 of 100 000 vertices from the check's camera.
- Every vertex stays inside the plot, including the searchlight beams (22 m, ending at y ≈ 35 m).
- *Moving geometry* is detected.
- The gate is open.
- 11 of 16 textures; 79 colliders.
- OpenGL usage is balanced.

`lint`: no rule broken.

## Screenshots

Taken with the city's screenshot option (the same image as F12) at fixed cameras and a fixed time step. P and M
were switched on for the two path pictures.

![From the gate at eye height](report/p2-gate.jpg)

The crane at two moments, the path with its control points, and the popcorn are shown in their sections above.

## Contributions and tools

- **Arian Mohseni and Mohammad Hossein Fayyaz** designed and tested the phase together and can both explain all of
  it. In the commit history:
  - **Fayyaz** committed the camera crane (with the keyframe file), and the popcorn particle system with the
    swaying banners.
  - **Arian** committed the posters, the motion framework (doors, valet car and barrier, reel, the Bézier drone),
    the signs, the searchlights, ropes and slideshows, the interior, and this report.
- **Tools used:** Claude Code (Anthropic) as an AI coding assistant for the code, the report text and debugging.
- **Outside sources:** the film posters (listed under *Sources and licences*), the course SDK and the phase
  document.
