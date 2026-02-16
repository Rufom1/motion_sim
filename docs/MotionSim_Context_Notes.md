# Motion Simulator Platform — Context Notes (From Chat)

Purpose: Provide thorough context for Copilot/VS Code workflows. This captures goals, constraints, and design choices made during the conversation.

---

## 1) High-Level Goal
Build a DIY **6DoF Stewart platform** motion simulator using consumer-accessible hardware with custom motion logic. Primary game target: **Star Citizen** (Aegis Gladius). Secondary targets: **DCS** (F/A-18) and racing sims. Priorities:
- “Organic” motion that matches perceived in-game physics as closely as possible
- Interoperable platform across multiple sims (telemetry adapters per game, shared canonical state)
- Start with a desk-scale prototype that mirrors the full-size architecture (not a toy)

---

## 2) Terminology Clarification: Telemetry vs Specs
- **Telemetry** (for motion rigs): time-varying runtime state (angular rates, acceleration/velocity, orientation, events).
- **Ship stats/specs** (e.g., max G, max roll rate): capability limits. Useful for normalization and fallback estimation, but not the primary motion input.
- For Star Citizen, community tooling may provide partial telemetry (rates/derived cues). Missing fields can be estimated/derived but flagged.

---

## 3) Cross-Game Interop Strategy
Use a 3-layer architecture:
1) **Telemetry ingestion** (game-specific)
2) **Canonical MotionState** (game-agnostic)
3) **Motion cueing + rig control** (hardware-specific)

This prevents rework when adding new games.

---

## 4) Canonical MotionState Concept
MotionState is a normalized state stream with units:
- angular rates (rad/s)
- linear acceleration (m/s²)
- optional orientation and velocity
- flags (boost, on-ground)
- confidence/provenance (measured vs derived)

This enables consistent cueing regardless of the game’s telemetry richness.

---

## 5) Motion Cueing Philosophy (“1:1” realism correctly framed)
A Stewart platform cannot replicate sustained acceleration or unlimited rotation due to limited travel. “Realism” should target:
- Onset/offset cues (high-pass)
- Rate changes
- Impulses (collisions/boost engage)
- Tilt coordination for sustained acceleration illusion
- Washout to re-center below perception threshold

This matches human perception (vestibular sensitivity) rather than literal physics replication.

---

## 6) Rotation / Re-homing Concept (Pitch Dominant)
User proposed simulating continuous rotation by “inverting rotation and rehoming.”
Guidance:
- Abrupt inversion is likely to feel wrong / nauseating.
- Correct approach is rotational high-pass cueing + slow washout (imperceptible re-centering).
- Yaw is not a priority for Star Citizen; pitch dominates, so pure Stewart is sufficient.

---

## 7) Control Approach: Pose vs Dynamic / Physics Control
Two paradigms:
- **Pose control**: cueing outputs platform pose; IK → leg lengths; drives track positions.
- **Dynamic/physics control**: aims to match target specific force/accel with sensors/feedback.

Practical roadmap:
- Start with pose-based CSP control (stable).
- Add IMU feedback as an outer loop to improve “dynamic” feel without rewriting everything.
- Consider torque/force control (CST) later if desired.

---

## 8) Two-Box Architecture (Windows + Pi RT)
Decision: two-box setup.
- **Windows box** runs games + MotionHub (C++) + optional Unity viewer/tuner.
- **Pi 5 (8GB)** runs Linux PREEMPT_RT and the EtherCAT master cyclic loop.

Why:
- Keeps deterministic control loop isolated from game/UI jitter.
- Scales from desk prototype to full rig.

EtherCAT plan:
- Use **CiA402 CSP** mode initially.
- MotionHub outputs targets at ~200 Hz.
- Pi interpolates to 500 Hz → 1 kHz EtherCAT cycle.
- Pi sends status back to Windows (faults, positions, jitter).

Pi notes:
- Use built-in GigE; avoid USB Ethernet for EtherCAT.
- Start 500 Hz, then push to 1 kHz after jitter tuning.

---

## 9) Safety Requirements (Non-negotiable)
- Hardware E-stop that cuts drive enable/contactor power (not software-only).
- Watchdog: if target stream stalls, quick stop + disable.
- Limit switches (homing + end-of-travel).
- State machine: DISABLED → HOMING → READY → RUNNING; FAULT/ESTOP overrides.
- Soft limits + workspace checks in MotionHub + final clamps in Pi.

---

## 10) Drives Off-Platform
Decision: servo drives off-platform to reduce moving mass and improve cooling/serviceability.
Implications:
- Design a robust cable umbilical (central mast, strain relief, slack loop).
- Keep power and signal separated.
- Keep interactive controls (sticks/pedals) ON-platform to avoid relative-motion mismatch in VR.

---

## 11) Logging & Replay is Essential
For tuning and stability:
- Log MotionState, filter outputs, pose, leg targets, Pi feedback.
- Add replay pipeline to tune filters offline.
- Add dropout/fault injection tests.

---

## 12) Unity / Engine Interop
Unity should be a viewer/tuner, not part of the realtime control loop:
- visualize pose
- plot channels
- adjust profile params
- inspect logs/replay

MotionHub exports data via UDP/gRPC; EtherCAT control remains isolated on Pi.

---

## 13) Hardware Direction (Full-Size + Prototype)
Full-size goals:
- wide stance Stewart
- **250 mm stroke**
- moving mass estimate: **~325 lb**
- “fighter-jet punch” onset cues
- VR-only (no monitor on platform)
- controls on platform; heavy compute/drives off platform

Actuation direction:
- ball-screw linear actuators preferred for speed + payload.
- lead around 10 mm/rev.
- conservative baseline discussed: **2510 ball screws + ~1.5 kW servos** for headroom with full cockpit-on-platform (tunable down).

Prototype goals:
- replicate architecture/control mode (ball-screw + closed-loop feedback) rather than RC servos.
- smaller stroke ok; focus on timing, cueing, safety, determinism.

Cockpit layout:
- formula-style tendencies initially, then refined:
  - VR-only, no center stick, mild recline
  - seat positioning adjustable to keep CG near 0
  - consider mounting small hardware under seat; keep heavy compute/drives off platform

---

## 14) Priorities and Integration Order
- Build software pipeline and safety with simulated inputs first.
- Integrate DCS or racing telemetry first (cleaner) to validate.
- Integrate Star Citizen telemetry once pipeline is stable.

---

## 15) Open Questions (Design Inputs Needed Later)
- Final platform dimensions (top/base radius) and joint limits
- Specific drive/servo ecosystem selection within EtherCAT CiA402
- Detailed workspace + comfort limits for pitch/roll/heave
- Exact telemetry availability for Star Citizen adapter
