// Simple simulator skeleton
// -------------------------
// The `sim` component is a lightweight virtual plant used for early testing
// and verification of MotionHub / RTMaster interaction. It currently runs a
// placeholder loop; in the future it should accept ActuatorTargets, simulate
// actuator dynamics, and emit StatusTelemetry.

#include <iostream>
#include <thread>
#include <chrono>

int main() {
    std::cout << "Sim skeleton starting\n";
    // placeholder loop that would consume ActuatorTargets and produce telemetry
    for (int i=0;i<50;i++) {
        std::cout << "Sim step " << i << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    std::cout << "Sim exiting\n";
    return 0;
}
