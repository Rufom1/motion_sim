# Safety and Test Procedures

This file lists high-level safety constraints and minimum steps before powering actuators.

- Always use a physical E-stop that cuts drive enable / contactor power.
- Keep a visible emergency kill switch near the rig and an assistant during initial tests.
- Start with conservative motion limits: small angles, low velocities, low accelerations.
- Validate limit switches and homing logic before enabling drives.
- Use the `sim/` virtual plant to validate control loops before connecting hardware.
- Do not run full-power tests without verified wiring, rated contactors, and PPE.
