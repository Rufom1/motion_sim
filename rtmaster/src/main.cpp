// RTMaster main
// --------------
// This file is the RTMaster skeleton used for early integration. In the
// production system this program will run on a Pi under PREEMPT_RT and
// perform deterministic EtherCAT cyclic updates. For now it:
// - runs a protobuf roundtrip test
// - starts a UDP receiver that parses `ActuatorTargets` for integration testing
// - runs a short placeholder loop representing the RT cycle

#include <iostream>
#include <thread>
#include <chrono>

void run_rt_proto_test();
#include "udp_receiver.h"

int main() {
    std::cout << "RTMaster skeleton (C++) starting\n";
    run_rt_proto_test();

    // Start UDP receiver thread which listens for ActuatorTargets from
    // MotionHub and prints them. In the full implementation the UDP receiver
    // would push samples into a ring buffer used by the real-time loop.
    std::thread receiver([](){ run_udp_receiver(5005); });

    // placeholder loop to represent RT main (non-real-time for now)
    for (int i = 0; i < 20; ++i) {
        std::cout << "RT tick " << i << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    if (receiver.joinable()) receiver.join();

    std::cout << "RTMaster exiting\n";
    return 0;
}
