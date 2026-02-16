// Proto test utility for RTMaster
// -------------------------------
// Verifies that `StatusTelemetry` can be constructed, serialized, and parsed
// by the generated protobuf classes. In the final system `StatusTelemetry`
// will be sent from RTMaster -> MotionHub to report drive states and faults.

#include <iostream>
#include "motionsim.pb.h"

void run_rt_proto_test() {
    motionsim::StatusTelemetry s;
    s.set_monotonic_ns(987654321);
    s.set_state(3); // example state code
    for (int i = 0; i < 6; ++i) s.add_actual_leg_length_m(0.05 * i);
    for (int i = 0; i < 6; ++i) s.add_drive_fault(false);

    // Serialize to binary string
    std::string out;
    if (!s.SerializeToString(&out)) {
        std::cerr << "RTMaster: failed to serialize StatusTelemetry\n";
        return;
    }
    std::cout << "RTMaster: StatusTelemetry serialized size=" << out.size() << " bytes\n";

    // Parse it back to ensure roundtrip correctness
    motionsim::StatusTelemetry s2;
    if (!s2.ParseFromString(out)) {
        std::cerr << "RTMaster: failed to parse serialized StatusTelemetry\n";
        return;
    }
    std::cout << "RTMaster: parsed state=" << s2.state() << " monotonic_ns=" << s2.monotonic_ns() << "\n";
}
