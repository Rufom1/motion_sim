#pragma once
#include <cstdint>

// Send ActuatorTargets over UDP for integration tests
void run_udp_sender(const char *addr = "127.0.0.1", uint16_t port = 5005);
