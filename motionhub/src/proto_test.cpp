// Proto test utility for MotionHub
// --------------------------------
// Creates a simple `ActuatorTargets` protobuf message, serializes it to a
// string, and prints the serialized size. This verifies that the generated
// protobuf types are usable at runtime and that serialization succeeds.

#include <iostream>
#include "motionsim.pb.h"

void run_proto_test() {
    // Construct a small message with sequence and sample leg lengths
    motionsim::ActuatorTargets t;
    t.set_seq(42);
    t.set_monotonic_ns(123456789);
    for (int i = 0; i < 6; ++i) t.add_leg_length_m(0.1 * i);

    // Serialize to binary string (what would be sent over UDP in production)
    std::string out;
    if (!t.SerializeToString(&out)) {
        std::cerr << "Failed to serialize ActuatorTargets\n";
        return;
    }
    std::cout << "ActuatorTargets serialized size=" << out.size() << " bytes\n";
}
