// shared/convert_proto.h
#pragma once

#include "motionsim.pb.h"
#include "include/motion_types.h"

namespace motion {

// Convert ActuatorTargets between internal and proto representations.
motionsim::ActuatorTargets to_proto(const ActuatorTargets &in);
ActuatorTargets from_proto(const motionsim::ActuatorTargets &in);

// Convert Status (RT) minimal helper
motionsim::StatusTelemetry to_proto(const RtStatus &in);
RtStatus from_proto(const motionsim::StatusTelemetry &in);

} // namespace motion
