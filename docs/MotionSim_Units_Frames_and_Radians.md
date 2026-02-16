# Radians, Degrees, and MotionHub Unit & Coordinate Conventions

This document is designed to be paired with `shared/include/motion_types.h`. It explains:
1) what radians are and how to convert radians ↔ degrees
2) the recommended unit standards and coordinate frames for the motion-sim project

---

## 1) What is a Radian?

A **radian (rad)** is an angle unit defined using a circle:

> **1 radian** is the angle subtended at the center of a circle by an arc whose length equals the circle’s radius.

If a circle has radius **r**, its circumference is **2πr**.  
A full revolution is 360° and also **2π radians**.

So:

- **360° = 2π rad**
- **180° = π rad**
- **90°  = π/2 rad**

### Why radians are used in physics/control
Many core formulas (sin/cos derivatives, rigid-body dynamics, control systems) assume angles are in **radians**. Using degrees inside these equations produces incorrect results unless you manually convert everywhere.

---

## 2) Converting Between Degrees and Radians

### Degrees → radians
\[
\text{rad} = \text{deg} \times \frac{\pi}{180}
\]

### Radians → degrees
\[
\text{deg} = \text{rad} \times \frac{180}{\pi}
\]

### Useful reference values

| Degrees | Radians |
|---:|---:|
| 1° | 0.0174533 |
| 30° | 0.523599 |
| 45° | 0.785398 |
| 90° | 1.570796 |
| 180° | 3.141593 |
| 360° | 6.283185 |

A helpful mental anchor:

> **1 rad ≈ 57.3°**

---

## 3) Unit Standard (Internal)

**Project rule:** Use SI units and radians internally.

### Linear units

| Quantity | Unit |
|---|---|
| Position | meters (m) |
| Velocity | m/s |
| Acceleration | m/s² |

If telemetry provides acceleration in **G**:
\[
a = G \times 9.80665\,\text{m/s}^2
\]

### Angular units

| Quantity | Unit |
|---|---|
| Orientation | radians |
| Angular velocity | rad/s |
| Angular acceleration | rad/s² |

**Convert to radians immediately inside the telemetry adapter.**  
Only convert back to degrees at UI boundaries (Unity/plots).

---

## 4) Coordinate Frames

Frame mistakes are as harmful as unit mistakes. Pick conventions once and keep them consistent.

### 4.1 Body Frame (Vehicle frame) — Recommended
**Right-handed aircraft convention:**

| Axis | Direction |
|---|---|
| +X | Forward |
| +Y | Right |
| +Z | Down |

This is a common aerospace convention and is a good fit for flight and space sims.

### Rotations (right-hand rule)

| Rotation | Axis | Positive rotation |
|---|---|---|
| Roll (φ) | +X | right wing down |
| Pitch (θ) | +Y | nose up |
| Yaw (ψ) | +Z | nose right |

Angular rate notation:

| Symbol | Meaning |
|---|---|
| p | roll rate (rad/s) |
| q | pitch rate (rad/s) |
| r | yaw rate (rad/s) |

---

## 5) Platform Pose Frame (Stewart pose request)

For the *platform* pose request, many motion projects prefer a “human intuitive” convention:

| DOF | Axis | Meaning |
|---|---|---|
| Surge | +x | forward |
| Sway | +y | right |
| Heave | +z | up |

This differs from the body frame Z-down convention. That’s OK **if it’s documented and consistent**.

**Recommendation used in `shared/include/motion_types.h`:**
- Body frame: +Z down
- Platform pose: +Z up

If you want platform +Z down instead, change it once and update:
- IK math assumptions
- visualization assumptions
- any frame transforms

---

## 6) Gravity and “Specific Force” (important for motion cueing)

Telemetry sources may provide:
- acceleration including gravity, or
- acceleration with gravity removed

For motion cueing, the key concept is **specific force**:
- what an accelerometer measures
- closely related to what the body “feels”

When integrating new telemetry sources, determine:
- Does the reported acceleration include gravity?
- If yes, subtract gravity in the correct frame (world vs body) before using as “vehicle acceleration.”

---

## 7) Practical Guidance for Implementation

### 7.1 Convert at the boundary
- Game adapters: degrees → radians; g → m/s²; world → body frame
- Core motion logic (cueing, IK): uses SI + radians only
- UI/Unity: radians → degrees for display only

### 7.2 Common failure modes
- mixing degrees and radians (motion appears ~57× too large/small)
- mixing world and body frames (motion in wrong direction)
- treating gravity inconsistently (constant “tilt” or wrong heave)

---

## 8) Suggested Initial Limits (safe starting point)

For a 250 mm stroke Stewart platform (tunable later):

- Pitch: ±10–12° (≈ 0.17–0.21 rad)
- Roll: ±10°
- Heave: ±0.08–0.10 m
- Surge/Sway: ±0.05 m
- Yaw: minimal initially (especially for Stewart)

These limits feel strong in VR while reducing nausea risk.

---

## 9) Files

- `shared/include/motion_types.h` — drop-in header with:
  - constants and conversions
  - MotionState, Pose6D, ActuatorTargets
  - recommended frame comments and flags
- This document — background and rationale
