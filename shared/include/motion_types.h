// shared/include/motion_types.h
// Shared types and unit/frame conventions for MotionHub / RTMaster
// This header is the canonical source for motion data types used across
// components. It mirrors the conventions documented in docs/MotionSim_Units_Frames_and_Radians.md

#pragma once

#include <cstdint>
#include <cmath>
#include <limits>
#include <array>

namespace motion {

// Unit conversion constants
constexpr double kPi        = 3.1415926535897932384626433832795;
constexpr double kDegToRad  = kPi / 180.0;
constexpr double kRadToDeg  = 180.0 / kPi;
constexpr double kG0        = 9.80665; // standard gravity (m/s^2)

constexpr inline double deg_to_rad(double deg) noexcept { return deg * kDegToRad; }
constexpr inline double rad_to_deg(double rad) noexcept { return rad * kRadToDeg; }
constexpr inline double g_to_mps2(double g) noexcept    { return g * kG0; }

// Time helpers (monotonic time conversion)
inline uint64_t seconds_to_ns(double s) noexcept { return static_cast<uint64_t>(s * 1e9); }
inline double ns_to_seconds(uint64_t ns) noexcept { return static_cast<double>(ns) * 1e-9; }

// Small helpers
constexpr inline double clamp(double x, double lo, double hi) noexcept {
    return (x < lo) ? lo : (x > hi) ? hi : x;
}

inline double wrap_pi(double rad) noexcept {
    double x = std::fmod(rad + kPi, 2.0 * kPi);
    if (x < 0) x += 2.0 * kPi;
    return x - kPi;
}

// Flags for MotionState
enum MotionFlags : std::uint32_t {
    kNone       = 0u,
    kBoost      = 1u << 0,
    kOnGround   = 1u << 1,
    kImpact     = 1u << 2,
    kStall      = 1u << 3,
};

// Confidence/provenance flags
enum Confidence : std::uint8_t {
    kUnknown    = 0,
    kMeasured   = 1,
    kDerived    = 2,
    kEstimated  = 3
};

// Core vector + pose types
struct Vec3 {
    double x{0.0};
    double y{0.0};
    double z{0.0};
};

struct EulerZYX {
    double roll{0.0};
    double pitch{0.0};
    double yaw{0.0};
};

struct AngularRates {
    double p{0.0};
    double q{0.0};
    double r{0.0};
};

// MotionState: canonical telemetry
struct MotionState {
    double t_mono_s{0.0};
    double t_wall_s{0.0};

    EulerZYX attitude_rad{};
    AngularRates omega_rad_s{};
    Vec3 vel_m_s{};
    Vec3 acc_m_s2{};

    std::uint32_t flags{kNone};
    Confidence attitude_conf{kUnknown};
    Confidence omega_conf{kUnknown};
    Confidence vel_conf{kUnknown};
    Confidence acc_conf{kUnknown};
};

// Pose6D
struct Pose6D {
    Vec3 pos_m{};           // meters (surge, sway, heave)
    EulerZYX rpy_rad{};     // radians
};

// ActuatorTargets (6 legs)
struct ActuatorTargets {
    double t_mono_s{0.0};        // seconds (monotonic)
    std::uint64_t seq{0u};       // 64-bit sequence number

    std::array<double,6> leg_m{{0,0,0,0,0,0}};
    std::array<double,6> leg_vel_m_s{{0,0,0,0,0,0}};
    std::array<double,6> leg_acc_m_s2{{0,0,0,0,0,0}};

    double max_leg_vel_m_s{std::numeric_limits<double>::quiet_NaN()};
    double max_leg_acc_m_s2{std::numeric_limits<double>::quiet_NaN()};
    double max_leg_jerk_m_s3{std::numeric_limits<double>::quiet_NaN()};
};

enum class RtState : std::uint8_t {
    Disabled = 0,
    Homing   = 1,
    Ready    = 2,
    Running  = 3,
    Fault    = 4,
    Estop    = 5
};

struct RtStatus {
    double t_mono_s{0.0};
    RtState state{RtState::Disabled};

    std::uint64_t last_seq{0u};
    std::uint32_t drop_count{0u};

    bool drives_enabled{false};
    bool any_fault{false};

    double cycle_hz{0.0};
    double max_jitter_us{0.0};

    std::array<double,6> leg_meas_m{{0,0,0,0,0,0}};
};

} // namespace motion
