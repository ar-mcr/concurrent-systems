// default
#include <chrono>
#include <cstdio>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

// stuff i added 
#include <mutex>
#include <latch>
#include <future>
#include <functional>
#include <utility>

#include "cs_race_DoNotModify.hpp"

// Event <- race::event | LEGS <- race::LEGS 
using race::Event;
using race::LEGS;

// constants
constexpr const char* STUDENT = "11360269 aryaRAOOF";
constexpr int NUM_TEAMS = 4;
constexpr double TIME_SCALE = 0.1;
constexpr bool RUN_RELAY = false;

// RNG
thread_local std::mt19937 engine{std::random_device{}()};

double random_between(double lo, double hi) {
    std::uniform_real_distribution<double> dist(lo, hi);
    return dist(engine);
}

// "running" phase scaled, change to until 
void sleep_scaled(double seconds) {
    std::this_thread::sleep_for(
        std::chrono::duration<double>(seconds * TIME_SCALE));
}

// placeholder
double race_time() {
    return 0.0;
}

// timestamp grab and print (event when?)
std::mutex print_mutex;

void announce(Event e) {
    std::lock_guard<std::mutex> lock(print_mutex);
    e.race_time_s = race_time();
    std::cout << e.to_text() << '\n';
}

// message without event
void say(const std::string& text) {
    announce({"text", -1, -1, 0.0, text});
}

// a runner itself
void sprint_runner(int team, int leg, std::latch& on_blocks, std::latch& gun, std::promise<double> result) {
    announce({"ready", team, leg}); // i'm ready
    
    on_blocks.count_down(); // on your marks...
    gun.wait(); // get set...
    
    double t = random_between(3.0, 5.0); // how fast am i?
    sleep_scaled(t); // GO!
    announce({"finish", team, leg, t}); // FINISH!

    result.set_value(t);
}

void fire_starting_pistol(std::latch& on_blocks, std::latch& gun) {
    
    on_blocks.wait();
    
    say("The official raises the starting pistol...");
    say("GO!");
    
    gun.count_down();
}

// the sprint
void run_sprint() {
    say("100 m: all runners race at once");
    std::vector<double> times;
    std::vector<std::jthread> runners;
    std::vector<std::future<double>> futures;

    std::latch on_blocks(NUM_TEAMS * LEGS);
    std::latch gun(1);

    // setup all of the runners
    for (int team = 0; team < NUM_TEAMS; ++team) {
        for (int leg = 0; leg < LEGS; ++leg) {

            std::promise<double> result;
            futures.push_back(result.get_future());
            runners.emplace_back(sprint_runner, team, leg, std::ref(on_blocks), std::ref(gun), std::move(result));
        }
    }

    // go!
    fire_starting_pistol(on_blocks, gun);
    for (auto& runner : runners) {
        runner.join();
    }

    // results
    for (auto& future : futures) {
        times.push_back(future.get());
    }

    for (int team = 0; team < NUM_TEAMS; ++team) {
        double total = 0.0;
        for (int leg = 0; leg < LEGS; ++leg)
            total += times[team * LEGS + leg];
        char buf[64];
        std::snprintf(buf, sizeof buf, "%.2f s", total);
        say("Sprint total for " + race::team_names[team] + ": " + buf);
    }
}


double relay_runner(int team, int leg) {
    if (leg > 0) announce({"baton", team, leg});
    double t = random_between(3.0, 5.0);
    sleep_scaled(t);
    announce({"leg", team, leg, t});
    return t;
}

void run_relay() {
    say("4 x 100 m relay");
    for (int team = 0; team < NUM_TEAMS; ++team) {
        double total = 0.0;
        for (int leg = 0; leg < LEGS; ++leg)
            total += relay_runner(team, leg);
        char buf[64];
        std::snprintf(buf, sizeof buf, "%.2f s", total);
        say(race::team_names[team] + "  " + buf);
    }
}

// main
int main() {
    say(std::string(STUDENT) + ": " + std::to_string(NUM_TEAMS) + " teams");
    run_sprint();
    if (RUN_RELAY) run_relay();
}
