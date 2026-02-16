# Motion Simulator Project Reference

This document provides a glossary of terms and concise explanations of key concepts used in the logic and implementation of the 6DoF motion simulator project.

---

## Glossary of Terms

**6DoF (Six Degrees of Freedom)**  
The ability to move in three translational axes (X, Y, Z) and three rotational axes (roll, pitch, yaw).

**ActuatorTargets**  
A protobuf message containing the desired extension (length) for each actuator/leg, along with sequence and timestamp metadata.

**Body Frame / Platform Frame**  
Reference coordinate systems. The body frame is fixed to the moving platform; the platform frame is typically the simulator's base.

**CMake**  
A cross-platform build system used to configure and build the C++ components of the project.

**Conversion Helpers**  
C++ functions that convert between internal types (e.g., `ActuatorTargets`, `MotionState`) and their protobuf representations.

**EtherCAT**  
A real-time industrial Ethernet protocol used to communicate with servo drives and actuators.

**IK (Inverse Kinematics)**  
Mathematical process to compute actuator lengths from a desired platform pose (position and orientation).

**MotionHub**  
The Windows-side application responsible for generating motion cues and sending `ActuatorTargets` to the RTMaster.

**MotionState**  
A structure or message representing the current or desired state of the platform, including position, orientation, and velocities.

**Pose6D**  
A 6-dimensional pose: 3 for position (X, Y, Z) and 3 for orientation (roll, pitch, yaw or Euler angles).

**PREEMPT_RT**  
A Linux kernel patch that enables real-time scheduling, used for deterministic timing on the Pi RTMaster.

**Protocol Buffers (protobuf)**  
A language-neutral, platform-neutral serialization format used for efficient binary communication between components.

**Real-Time Ring Buffer**  
A circular buffer used in RTMaster to store incoming `ActuatorTargets` for deterministic, low-latency access by the EtherCAT loop.

**RTMaster**  
The real-time controller (typically on a Raspberry Pi) that receives `ActuatorTargets`, interpolates them, and drives actuators via EtherCAT.

**Sequence Number (seq)**  
A monotonically increasing integer used to track the order of messages and detect drops or reordering.

**Shared Types**  
Canonical C++ types defined in `shared/include/motion_types.h` for consistent data representation across components.

**SOEM**  
Simple Open EtherCAT Master, a user-space EtherCAT master library used for prototyping.

**StatusTelemetry**  
A protobuf message containing status and telemetry data from RTMaster to MotionHub.

**UDP (User Datagram Protocol)**  
A connectionless network protocol used for fast, low-latency communication between MotionHub and RTMaster in the prototype.

---

## Key Concepts

- **Canonical Data Flow:**  
  MotionHub computes desired platform motion, solves IK for actuator lengths, and sends `ActuatorTargets` via UDP (protobuf) to RTMaster. RTMaster buffers, interpolates, and outputs to EtherCAT.

- **Unit Consistency:**  
  All internal types use SI units (meters, radians, seconds). Conversions to/from protobuf ensure network messages are consistent and unambiguous.

- **Frame Conventions:**  
  All positions and orientations are defined relative to the body/platform frame. Adapters must convert to actuator or world frames as needed.

- **Real-Time Scheduling:**  
  RTMaster uses PREEMPT_RT to ensure deterministic timing for EtherCAT cycles (target: 1 kHz loop).

- **Safety:**  
  Physical E-stop and software state machines are required for safe operation. See `docs/SAFETY.md` for details.

- **Extensibility:**  
  The architecture is modular: proto schema, shared types, and conversion helpers allow for easy extension and adaptation to new hardware or control strategies.

---

For more details, see the main README, `shared/include/motion_types.h`, and the Protocol Buffers schema in `shared/proto/motionsim.proto`.
