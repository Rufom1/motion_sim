#pragma once
#include <cstdint>

// UDP receiver for ActuatorTargets (integration helper)
void run_udp_receiver(uint16_t port = 5005);
