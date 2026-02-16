MotionSim — 6DoF Motion Simulator (prototype)

Repository scaffold for MotionHub (Windows/Linux), RTMaster (Pi PREEMPT_RT), shared schemas, and simulator tools.

See `docs/MotionSim_Implementation_List.md` and `docs/MotionSim_Context_Notes.md` for design and priorities.

Quick start (Linux host):

1. Install CMake (>=3.22), gcc/clang, Python 3.10+
2. Build a component: run the CMake build in the component directory. Example:

```bash
mkdir -p build && cd build
cmake ../motionhub
cmake --build .
```

This repo is a work-in-progress scaffold. Use issues/pull requests for design changes.

Current status (what is implemented in this scaffold):

- `shared/proto/motionsim.proto` — canonical protobuf messages (`MotionState`, `Pose6D`, `ActuatorTargets`, `StatusTelemetry`).
- `motionhub/` — C++ skeleton with protobuf integration, `udp_sender` that streams `ActuatorTargets` at 200 Hz for local testing.
- `rtmaster/` — C++ skeleton with protobuf integration, `udp_receiver` that listens and parses `ActuatorTargets`.
- `sim/` — simple simulator skeleton.
- `.github/workflows/ci.yml` — CI skeleton that builds components and runs smoke invocations.

Planned implementation (next milestones):

- Centralize protobuf code generation in `shared/` CMake targets and export a `motionsim_proto` target.
- Implement MotionHub: telemetry adapters, cueing engine, Stewart IK, trajectory smoothing, logging/replay.
- Implement RTMaster: real-time UDP receiver, interpolation to EtherCAT cycle rate, CiA402 PDO mapping, safety state machine.
- Add `sim/` virtual plant with actuator dynamics for offline tuning and tests.
- Add Unity viewer/tuner and logging/plotting tools under `tools/`.

Contributing and development notes:

- Use the `docs/` files as the single source of design truth while implementing features.
- For protobuf development install `protoc` and `libprotobuf-dev`.
- For Pi development, prepare a PREEMPT_RT image and validate timing on a Pi 5.

---

## Repository Setup

1. **Clone the repository:**
   ```bash
   git clone https://github.com/<your-username>/<repo-name>.git
   cd <repo-name>
   ```
2. **Build instructions:** See above quick start or component-specific README sections.

3. **Connect your local project to GitHub (if not already):**
   ```bash
   git remote add origin https://github.com/<your-username>/<repo-name>.git
   git branch -M main
   git push -u origin main
   ```

---

## License

This project is licensed under the MIT License. See the LICENSE file for details.

---

## Additional Recommendations

- Add repository topics/tags (e.g., motion-simulator, EtherCAT, C++, robotics, real-time).
- Enable Issues and Discussions for collaboration.
- Set up branch protection rules for main.
- Add a CONTRIBUTING.md and CODE_OF_CONDUCT.md if you want to encourage contributions.
