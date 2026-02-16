
// MotionHub main
// ----------------
// This file contains a minimal MotionHub skeleton used for early integration
// testing.  Responsibilities shown here (to be expanded later):
// - run a small protobuf roundtrip test (verify proto generation + runtime)
// - launch a UDP sender that streams `ActuatorTargets` (protobuf binary)
//   at 200 Hz for local testing of RTMaster/rt loop logic.
//
// Design notes:
// - In the final system MotionHub will ingest game telemetry, run the cueing
//   engine, compute Pose6D targets, run IK -> ActuatorTargets, and stream
//   them to the RTMaster at ~200 Hz. This skeleton focuses on the streaming
//   plumbing so downstream components can be developed in parallel.

#include <iostream>
#include <chrono>
#include <thread>
#include <cstdint>
#include "motionsim.pb.h"

// Forward declarations for functions implemented in other translation units
void run_proto_test();
#include "udp_sender.h"

int main() {
    std::cout << "MotionHub skeleton starting\n";
    run_proto_test();

    // Start UDP sender thread (sends ActuatorTargets at 200 Hz)
    std::thread sender([](){ run_udp_sender("127.0.0.1", 5005); });

    // Main placeholder loop
    const int hz = 200;
    const auto period = std::chrono::microseconds(1000000 / hz);
    for (int i=0;i<50;i++) {
        std::cout << "Tick " << i << "\n";
        std::this_thread::sleep_for(period);
    }

    if (sender.joinable()) sender.join();
    std::cout << "MotionHub skeleton exiting\n";
    return 0;
}
