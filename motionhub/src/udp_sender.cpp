// UDP sender for ActuatorTargets
// ------------------------------
// This helper serializes `ActuatorTargets` messages and sends them over UDP
// to the specified address and port. It's designed for local integration tests
// and mirrors the expected real-time stream that MotionHub will produce.

#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "motionsim.pb.h"
#include "udp_sender.h"

// addr: destination IP, port: destination UDP port
void run_udp_sender(const char *addr, uint16_t port) {
    // Create UDP socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::cerr << "udp_sender: socket() failed\n";
        return;
    }

    // Destination address setup
    struct sockaddr_in dst{};
    dst.sin_family = AF_INET;
    dst.sin_port = htons(port);
    inet_pton(AF_INET, addr, &dst.sin_addr);

    uint64_t seq = 1;
    const int hz = 200; // target MotionHub streaming rate
    const auto period = std::chrono::microseconds(1000000 / hz);

    // Send a short burst for integration testing (~1 second)
    for (int i = 0; i < 200; ++i) {
        // Build the protobuf message
        motionsim::ActuatorTargets t;
        t.set_seq(seq++);
        t.set_monotonic_ns(static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::steady_clock::now().time_since_epoch()).count()));
        for (int j = 0; j < 6; ++j) t.add_leg_length_m(0.05 * j + 0.001 * i);

        // Serialize to binary
        std::string out;
        if (!t.SerializeToString(&out)) {
            std::cerr << "udp_sender: SerializeToString failed\n";
            break;
        }

        // Send over UDP
        ssize_t sent = sendto(sock, out.data(), out.size(), 0,
                              (struct sockaddr*)&dst, sizeof(dst));
        if (sent < 0) {
            std::cerr << "udp_sender: sendto failed\n";
            break;
        }

        // Sleep to maintain approx 200 Hz rate
        std::this_thread::sleep_for(period);
    }

    close(sock);
    std::cout << "udp_sender: finished\n";
}
