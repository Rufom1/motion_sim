#include "convert_proto.h"
#include <algorithm>

namespace motion {

motionsim::ActuatorTargets to_proto(const ActuatorTargets &in) {
    motionsim::ActuatorTargets out;
    out.set_seq(in.seq);
    out.set_monotonic_ns(seconds_to_ns(in.t_mono_s));
    for (size_t i = 0; i < in.leg_m.size(); ++i) out.add_leg_length_m(in.leg_m[i]);
    return out;
}

ActuatorTargets from_proto(const motionsim::ActuatorTargets &in) {
    ActuatorTargets out;
    out.seq = in.seq();
    out.t_mono_s = ns_to_seconds(in.monotonic_ns());
    size_t n = std::min<size_t>(in.leg_length_m_size(), out.leg_m.size());
    for (size_t i = 0; i < n; ++i) out.leg_m[i] = in.leg_length_m(i);
    return out;
}

motionsim::StatusTelemetry to_proto(const RtStatus &in) {
    motionsim::StatusTelemetry out;
    out.set_monotonic_ns(seconds_to_ns(in.t_mono_s));
    out.set_state(static_cast<uint32_t>(in.state));
    for (size_t i = 0; i < in.leg_meas_m.size(); ++i) out.add_actual_leg_length_m(in.leg_meas_m[i]);
    for (size_t i = 0; i < in.leg_meas_m.size(); ++i) out.add_drive_fault(false);
    return out;
}

RtStatus from_proto(const motionsim::StatusTelemetry &in) {
    RtStatus out;
    out.t_mono_s = ns_to_seconds(in.monotonic_ns());
    out.state = static_cast<RtState>(in.state());
    size_t n = std::min<size_t>(in.actual_leg_length_m_size(), out.leg_meas_m.size());
    for (size_t i = 0; i < n; ++i) out.leg_meas_m[i] = in.actual_leg_length_m(i);
    return out;
}

} // namespace motion
