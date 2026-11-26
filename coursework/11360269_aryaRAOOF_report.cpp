// HINTS: the comments in this file show where you need to add code.
// DELETE EVERY COMMENT BEFORE YOU SUBMIT: submitted code must not contain
// comments, as you will explain your code in person instead.
//
// Part D measures the "hand-off latency": the time for a message to go from
// one thread to another and back again (a round trip). Measure it in two
// ways, and compare them:
//   1. Shared memory (TODO 1): the two threads are in the same program and
//      share a variable. The main thread changes the variable and calls
//      notify_one() on a std::condition_variable to wake the other thread,
//      which is asleep in wait(). That thread changes the variable back and
//      wakes the main thread in the same way. No data is copied: the
//      "message" is the change to the shared variable.
//   2. A socket (TODO 2 or TODO 3, or both): the main thread sends a real
//      64-byte message over TCP or UDP to a second thread on the same
//      computer (127.0.0.1), which sends it straight back.
// The timing, repeats and printing are already written for you.
//
// Build it as an optimised Release build: in tasks.json, replace "-g" with
// "-O2". Keep asio.hpp and the asio folder in the same folder as this file,
// as for Part C. From a terminal on Windows:
//   g++ -std=c++20 -O2 -I. yourID_yourNAME_report.cpp -o report.exe -lws2_32 -lmswsock

#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#include "asio.hpp"

using Clock = std::chrono::steady_clock;
using asio::ip::tcp;
using asio::ip::udp;

constexpr const char* STUDENT = "yourID yourNAME";
constexpr int ROUND_TRIPS = 10'000;
constexpr int WARM_UP = 1'000;
constexpr int REPEATS = 5;
constexpr std::size_t MESSAGE_BYTES = 64;
constexpr unsigned short TCP_PORT = 5060;
constexpr unsigned short UDP_PORT = 5061;

// Set each of these to true once you have written that method, so main()
// runs it. Write the condition variable, and TCP or UDP (or both).
constexpr bool RUN_CONDITION_VARIABLE = false;
constexpr bool RUN_TCP = false;
constexpr bool RUN_UDP = false;

// time_round_trips() is complete. It calls round_trip() WARM_UP times
// without timing it, then times each of ROUND_TRIPS calls on its own with
// std::chrono::steady_clock, and returns the times in microseconds, sorted.
// round_trip() must send one message and wait until the reply has arrived.
std::vector<double> time_round_trips(const std::function<void()>& round_trip) {
    for (int i = 0; i < WARM_UP; ++i)
        round_trip();
    std::vector<double> us;
    us.reserve(ROUND_TRIPS);
    for (int i = 0; i < ROUND_TRIPS; ++i) {
        auto start = Clock::now();
        round_trip();
        us.push_back(std::chrono::duration<double, std::micro>(Clock::now() - start).count());
    }
    std::sort(us.begin(), us.end());
    return us;
}

// TODO 1: the condition-variable round trip between two threads.
// turn says whose turn it is: 0 for the main thread, 1 for the partner.
std::vector<double> condition_variable_run() {
    std::mutex m;
    std::condition_variable cv;
    int turn = 0;
    bool done = false;

    std::jthread partner([&] {
        std::unique_lock lock(m);
        while (true) {
            // TODO 1a: wait (with cv.wait() and a predicate) until it is the
            // partner's turn (turn == 1) or the measurement is done.

            if (done)
                return;

            // TODO 1b: hand the turn back: set turn = 0 and wake the main
            // thread with cv.notify_one().
        }
    });

    std::vector<double> result = time_round_trips([&] {
        std::unique_lock lock(m);
        // TODO 1c: one round trip: give the partner its turn (turn = 1),
        // wake it with cv.notify_one(), then wait (with cv.wait() and a
        // predicate) until it has handed the turn back (turn == 0).
    });

    // TODO 1d: tell the partner to finish: set done = true while holding the
    // mutex (use a std::lock_guard in its own { } block), then call
    // cv.notify_one(). The partner std::jthread is joined at the end of this
    // function.

    return result;
}

// TODO 2: a TCP round trip on 127.0.0.1. A second thread is an echo server:
// it sends every message straight back.
std::vector<double> tcp_run() {
    asio::io_context io;
    tcp::endpoint server_end(asio::ip::make_address("127.0.0.1"), TCP_PORT);
    tcp::acceptor acceptor(io, server_end);

    std::jthread server([&] {
        tcp::socket peer = acceptor.accept();
        // TODO 2a: turn off Nagle's algorithm on this socket with
        // peer.set_option(tcp::no_delay(true)), so small messages are not
        // held back.

        std::array<char, MESSAGE_BYTES> buf;
        asio::error_code ec;
        while (true) {
            // TODO 2b: read exactly MESSAGE_BYTES into buf with asio::read(),
            // passing ec so that it does not throw. If ec is set, the client
            // has closed the connection, so return. Otherwise write buf back
            // with asio::write().
            return;  // delete this line when you have written TODO 2b
        }
    });

    tcp::socket client(io);
    // TODO 2c: connect() client to server_end, and set tcp::no_delay(true) on
    // it too.

    std::array<char, MESSAGE_BYTES> msg{};
    std::vector<double> result = time_round_trips([&] {
        // TODO 2d: one round trip: asio::write() msg to the server, then
        // asio::read() the MESSAGE_BYTES reply back into msg.
    });

    client.close();
    return result;
}

// TODO 3: a UDP round trip on 127.0.0.1. A second thread is an echo server:
// it sends every datagram straight back. A 1-byte datagram tells it to finish.
std::vector<double> udp_run() {
    asio::io_context io;
    udp::endpoint server_end(asio::ip::make_address("127.0.0.1"), UDP_PORT);
    udp::socket server_socket(io, server_end);

    std::jthread server([&] {
        std::array<char, MESSAGE_BYTES> buf;
        udp::endpoint sender;
        while (true) {
            std::size_t n = 0;
            // TODO 3a: receive one datagram into buf with
            // server_socket.receive_from(), which also fills in sender, and
            // set n to the number of bytes received.

            if (n <= 1)
                return;

            // TODO 3b: send the n bytes back to sender with
            // server_socket.send_to().
        }
    });

    udp::socket client(io, udp::endpoint(udp::v4(), 0));
    std::array<char, MESSAGE_BYTES> msg{};
    std::vector<double> result = time_round_trips([&] {
        // TODO 3c: one round trip: client.send_to() msg to server_end, then
        // client.receive() the reply back into msg.
    });

    client.send_to(asio::buffer(msg, 1), server_end);
    return result;
}

// main() is complete. Each method runs REPEATS times, and each run prints the
// median and the 90th percentile of its round trips (µs): 90% of the round
// trips were faster than p90, so it shows how much slower the slow ones are.
// Copy these results into your report.
int main() {
    struct Method { const char* name; bool run_it; std::vector<double> (*run)(); };
    const Method methods[] = {{"condition variable", RUN_CONDITION_VARIABLE, condition_variable_run},
                              {"TCP 127.0.0.1", RUN_TCP, tcp_run},
                              {"UDP 127.0.0.1", RUN_UDP, udp_run}};
    std::printf("%s: %d round trips of %zu bytes per run, %d runs\n", STUDENT, ROUND_TRIPS,
                MESSAGE_BYTES, REPEATS);
    std::printf("method,run,median_us,p90_us\n");
    for (const Method& m : methods) {
        if (!m.run_it) {
            std::printf("%s: not run (set its RUN_ constant to true)\n", m.name);
            continue;
        }
        for (int r = 1; r <= REPEATS; ++r) {
            std::vector<double> us = m.run();
            auto at = [&](double q) { return us[static_cast<std::size_t>(q * (us.size() - 1))]; };
            std::printf("%s,%d,%.2f,%.2f\n", m.name, r, at(0.5), at(0.9));
        }
    }
}
