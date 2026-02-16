// UDP receiver for ActuatorTargets
// --------------------------------
// Listens for binary protobuf `ActuatorTargets` messages and parses them.
// This is a development helper to validate the end-to-end MotionHub -> RT
// message flow. In production the received messages would be validated and
// pushed into a real-time ring buffer for interpolation and EtherCAT output.

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <vector>
#include "motionsim.pb.h"
#include "udp_receiver.h"

void run_udp_receiver(uint16_t port) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        std::cerr << "udp_receiver: socket() failed\n";
        return;
    }

    struct sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "udp_receiver: bind() failed\n";
        close(sock);
        return;
    }

    std::cout << "udp_receiver: listening on port " << port << "\n";
    const size_t BUF_SZ = 4096;
    std::vector<char> buf(BUF_SZ);

    // Listen and parse a limited number of packets for the integration test
    for (int i = 0; i < 250; ++i) {
        ssize_t r = recv(sock, buf.data(), buf.size(), 0);
        if (r <= 0) continue;

        motionsim::ActuatorTargets t;
        if (!t.ParseFromArray(buf.data(), (int)r)) {
            std::cerr << "udp_receiver: failed to parse ActuatorTargets\n";
            continue;
        }

        // Print basic info: seq, timestamp, and leg values (if 6 present)
        std::cout << "Received ActuatorTargets seq=" << t.seq() << " ts=" << t.monotonic_ns();
        if (t.leg_length_m_size() == 6) {
            std::cout << " legs=";
            for (int j = 0; j < 6; ++j) std::cout << t.leg_length_m(j) << (j<5?",":"\n");
        } else {
            std::cout << " leg_count=" << t.leg_length_m_size() << "\n";
        }
    }

    close(sock);
    std::cout << "udp_receiver: finished\n";
}
