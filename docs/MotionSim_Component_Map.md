# Motion Simulator Platform — Component Map (Chart + Cross-References)

This document maps each system component to:
- what it does
- where it is specified in the Implementation List
- the primary docs that reference it

Legend:
- **IL** = Implementation List (`MotionSim_Implementation_List.md`)
- **CN** = Context Notes (`MotionSim_Context_Notes.md`)

---

## System-Level Chart

| Component | Runs Where | What It Does | Interfaces | References |
|---|---|---|---|---|
| Telemetry Adapters (SC/DCS/Racing) | Windows (MotionHub) | Convert game outputs to canonical MotionState, normalize units, set confidence flags | Inputs: UDP/plugin/shared memory; Output: MotionState | IL §2.1, CN §3 |
| MotionState Schema | Shared | Canonical, game-agnostic state (rates, accel, orientation, flags) | Used by cueing + logs | IL §1.1, CN §2–§4 |
| Cueing Engine | Windows (MotionHub) | Washout + tilt coordination + onset shaping; profiles per game | Input: MotionState; Output: Pose6D @ 200 Hz | IL §2.2, CN §5–§7 |
| Stewart IK | Windows (MotionHub) | Pose→leg lengths, workspace checks, clamps | Input: Pose6D; Output: 6 leg targets | IL §2.3, CN §6 |
| Trajectory Smoothing | Windows (MotionHub) | Jerk/accel limiting at 200 Hz; stable targets | Input: raw pose/legs; Output: smoothed targets | IL §2.4, CN §7 |
| ActuatorTargets Packet | Shared | The real-time contract Windows→Pi (6 legs) | UDP stream + seq/time | IL §1.3–§1.4, §2.5, CN §8 |
| RTMaster State Machine | Pi 5 | DISABLED/HOME/READY/RUN/FAULT/ESTOP logic | Local IO + drive status + watchdog | IL §3.2, CN §9 |
| UDP Receiver + Watchdog | Pi 5 | Receives targets, validates, times out safely | UDP in; status out | IL §3.3, CN §9 |
| Interpolator (200→1000 Hz) | Pi 5 | Converts coarse targets into EtherCAT-rate setpoints with final safety clamps | Ring buffer → setpoints | IL §3.4, CN §8–§9 |
| EtherCAT Master Loop | Pi 5 | Cyclic PDO exchange with drives; CSP mode | EtherCAT @ 500–1000 Hz | IL §3.5, CN §8–§9 |
| Servo Drives (off-platform) | Fixed base | Close motor loops, expose CiA402 state/status | EtherCAT slaves | IL §3.5, CN §10 |
| Safety IO (E-stop, limits) | Fixed base + Pi | Hardware safety; limit switches; enable gating | Hard circuits + GPIO | IL §3.6, CN §9 |
| Status Telemetry | Pi→Windows | Sends state/positions/faults/jitter back | UDP status | IL §3.7, CN §8 |
| Logging + Replay | Windows | Records all key streams; replays MotionState for tuning | Files + tools | IL §2.6, CN §11 |
| Unity Viewer/Tuner (optional) | Windows | Visualization, live plots, parameter tuning | UDP/gRPC | IL §2.7, CN §12 |
| Desk Prototype Rig | Physical | Validates architecture, filters, timing, safety before full build | Same stack, scaled | IL §4.2, CN §13 |
| Full-Size Rig | Physical | Wide stance, 250 mm stroke, ball-screw actuators, VR cockpit | Same stack, scaled | IL §4.1, CN §13 |

---

## Doc Index (Where to Read What)

- Implementation tasks and deliverables: **IL**
- Rationale, design decisions, terminology, and constraints: **CN**
