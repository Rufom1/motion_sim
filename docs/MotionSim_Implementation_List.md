# Motion Simulator Platform — Implementation List (C++ / Two‑Box / EtherCAT)

Scope: A VR-first, wide‑stance 6DoF Stewart platform motion simulator with drives off-platform. Two-box setup:
- **Windows Game Box**: runs games + MotionHub (C++) + Unity tuning/visualization (optional).
- **Pi 5 RT/EtherCAT Box**: runs Linux PREEMPT_RT, EtherCAT master loop, safety state machine, interpolation.

This document is written to be “task-ready” for VS Code and Copilot.

---

## 0) Project Structure (Repo-Level)

- `motionhub/` (C++): game adapters → canonical state → cueing → IK → actuator targets → networking/logging
- `rtmaster/` (C++ or C): UDP receiver → RT scheduler → interpolation → EtherCAT master → CiA402 + safety IO
- `shared/` (schemas + utilities): units, serialization, messages, common math
- `tools/` (Unity viewer, plotter, log replay tools, converters)
- `docs/` (these markdown files + diagrams)
- `sim/` (virtual plant / platform simulator for bench testing)

Deliverables:
- Running MotionHub with simulated telemetry producing stable actuator targets
- Running RTMaster on Pi with simulated drives (or loopback)
- End-to-end streaming + watchdog safety behavior
- Log/replay + tuning workflow

---

## 1) Core Data Contracts (Shared)

### 1.1 Canonical MotionState (game-agnostic)
Implement `MotionState` with:
- Timestamp (monotonic + wall clock)
- Orientation (optional): roll, pitch, yaw (rad)
- Angular velocity: p, q, r (rad/s)
- Linear acceleration (body frame): ax, ay, az (m/s²) *(optional, can be derived)*
- Linear velocity (body frame): vx, vy, vz (m/s) *(optional)*
- Auxiliary cues: boost flag, on-ground flag, impact impulse (optional), etc.
- Confidence flags / provenance: “measured vs derived vs estimated”

### 1.2 Platform Pose Targets
Implement `Pose6D`:
- Translations: x, y, z (m)
- Rotations: roll, pitch, yaw (rad)
- Optional derivatives: v, a, jerk (for smoothing / feedforward)

### 1.3 Actuator Targets (6 legs)
Implement `ActuatorTargets`:
- Leg lengths (m) or encoder counts
- Optional velocity/accel feedforward
- Sequence number + timestamp
- Limits metadata (max vel/accel/jerk per leg or per pose)

### 1.4 UDP Message Formats
Define binary (preferred) or compact JSON for:
- `ActuatorTargets` Windows→Pi
- `StatusTelemetry` Pi→Windows (drive state, faults, measured positions, latency)

Minimum robustness:
- sequence numbers
- monotonic timestamps
- checksum/CRC (optional but recommended)
- watchdog timeout behavior spec

---

## 2) Windows Game Box — MotionHub (C++)

### 2.1 Telemetry Adapters (per game)
Implement adapters that produce MotionState:
- **Star Citizen**: use existing telemetry tooling (e.g., SimTools plugin output) → adapter converts to MotionState.
- **DCS**: `Export.lua` → UDP → adapter.
- **Racing**: UDP/shared memory (game-specific) → adapter.

Each adapter should:
- expose a unified `ITelemetrySource` interface
- normalize units (rad/s, m/s²)
- mark missing fields via confidence flags
- optionally derive acceleration from velocity deltas

### 2.2 Motion Cueing Engine (core IP)
Implement cueing modules:
- High-pass (onset) filters for linear accel + angular rate
- Tilt coordination (small pitch/roll to simulate sustained accel)
- Washout (slow return-to-neutral below perception threshold)
- Limiters: amplitude, rate, acceleration, jerk
- Profile system: SC (space), DCS (flight), Racing (ground)

Outputs: `Pose6D target_pose` at **200 Hz**.

### 2.3 Stewart Platform Kinematics (IK)
Implement:
- Platform geometry config (base/top joint coordinates)
- Inverse kinematics: pose → 6 leg lengths
- Workspace checks: max/min leg length, joint angle limits, singularity proximity
- Soft clamps: shrink pose to feasible workspace when near limits
- Unit tests with known geometry/poses

Outputs: `ActuatorTargets` (6 leg lengths) at **200 Hz**.

### 2.4 Trajectory Smoothing at 200 Hz
Implement jerk-limited smoothing (pose or leg-space):
- limit transitions to avoid spikes
- ensure continuity (position/velocity at minimum)
- output stable targets for RT interpolation

### 2.5 Networking (Windows→Pi)
Implement UDP sender:
- send `ActuatorTargets` at 200 Hz
- include sequence/timestamp
- resend behavior: none (real-time stream), rely on next packet
- include heartbeat even when “neutral pose”

Implement UDP receiver for Pi status:
- drive state, faults, measured position
- latency/packet loss counters
- surface to UI/logs

### 2.6 Logging + Replay (must-have for tuning)
Implement:
- binary log of MotionState, cue outputs, pose targets, leg targets, Pi feedback
- replay mode: feed recorded MotionState into cueing/IK
- offline plot export (CSV) for analysis

### 2.7 Unity (optional but recommended)
Implement a simple viewer/tuner:
- receive live pose + leg lengths + basic telemetry via UDP/gRPC
- show 3D platform pose
- plot channels (pitch rate, accel, filtered outputs)
- modify profile params (gain/limits) sent back to MotionHub

---

## 3) Pi 5 RT/EtherCAT Box — RTMaster

### 3.1 OS + RT Setup
Tasks:
- Install Linux + **PREEMPT_RT**
- Disable CPU frequency scaling on RT core
- Pin RT loop to isolated core (CPU isolation)
- Run headless (no GUI)
- Use **built-in GigE** (avoid USB Ethernet for EtherCAT)

### 3.2 Real-Time State Machine
Implement states:
- DISABLED (drives not enabled)
- HOMING
- READY
- RUNNING
- FAULT
- ESTOP

Transitions triggered by:
- operator enable/arm
- homing completion
- watchdog timeout
- limit switch hit
- drive faultword
- IK out-of-bounds flag from Windows (optional)

### 3.3 UDP Receiver (Targets In)
Implement:
- non-blocking UDP receive into ring buffer
- validate sequence/timestamp
- drop detection
- watchdog: if no valid packet within N ms → quick stop + disable

### 3.4 Interpolation (200 Hz → 1 kHz)
Implement:
- interpolate leg targets to EtherCAT cycle rate (e.g., 500 Hz → 1 kHz)
- apply jerk/accel limits as final safety layer
- smooth transitions on resume after dropout

### 3.5 EtherCAT Master Loop
Implement cyclic loop:
- start at **500 Hz**, target **1 kHz**
- PDO mapping for CiA402 drives
- set mode: **CSP** (Cyclic Synchronous Position)
- write target position each cycle
- read actual position, statusword, error codes
- implement quick stop and disable safely

### 3.6 Safety IO (hardware)
Implement:
- hard E-stop (cuts enable/contactor)
- limit switches (home + end-of-travel)
- optional door/arm switch
- watchdog output (optional)

### 3.7 Status Telemetry Back to Windows
Send periodic status packets (e.g., 50–100 Hz):
- state machine state
- drive ready/fault
- actual positions
- following error (if available)
- cycle time stats/jitter counters
- last received target sequence

---

## 4) Hardware Design Tasks (Full-Size + Desk Prototype)

### 4.1 Full-Size Actuation Baseline (from chat)
- Wide stance Stewart
- Drives off-platform
- Ball screw lead around **10 mm/rev**
- Conservative baseline for “fighter punch” with ~325 lb moving mass, 250 mm stroke:
  - **2510 ball screws + ~1.5 kW servos** (headroom-first)
- Controls (hands/feet) ON-platform; heavy compute/drives OFF-platform
- VR-only (no monitor on platform)

### 4.2 Desk Prototype “1:1 architecture” goals
- Use mini **ball-screw linear actuators** with closed-loop feedback (servo/closed-loop stepper)
- Drives off-platform if possible
- Same data contracts + safety state machine
- Smaller stroke (50–100 mm) ok; focus on control behavior equivalence

### 4.3 Cable Umbilical
Design:
- central mast / strain relief
- separate power vs signal routing
- full envelope slack loop (no snags)

---

## 5) Validation & Test Plan (Engineering-First)

### 5.1 Software-only tests
- Unit tests for units, filters, IK
- “Virtual platform” simulation: apply pose → simulate leg lengths and actuator lag
- Dropout tests: packet loss, delayed packets, stale packets
- Safety tests: watchdog → quick stop, limit switch, fault injection

### 5.2 Bench tests (desk model)
- Manual pose sweeps (sinusoids)
- Step response with jerk limits
- Verify latency (Windows→Pi→drive feedback)
- Tune washout thresholds (avoid perceivable recentering)

### 5.3 Game integration order
- Racing or DCS first (clean telemetry)
- Star Citizen after pipeline is proven

---

## 6) “Definition of Done” (MVP)
- MotionHub runs at 200 Hz producing stable actuator targets from simulated input
- Pi RTMaster runs EtherCAT CSP at 500 Hz with interpolation, then 1 kHz
- Safety state machine + watchdog works (verified)
- Logs + replay available
- Basic Unity viewer shows pose + plots (optional but recommended)
