// HINTS: the comments in this file show where you need to add code.
// DELETE EVERY COMMENT BEFORE YOU SUBMIT: submitted code must not contain
// comments, as you will explain your code in person instead.

#include <cstdio>
#include <iostream>
#include <istream>
#include <map>
#include <string>

#include "asio.hpp"
#include "cs_race_DoNotModify.hpp"

using race::Event;
using race::LEGS;

constexpr const char* STUDENT = "yourID yourNAME";
constexpr int SCOREBOARD_PORT = 5050;

struct TeamRow {
    int legs = 0;
    double time = 0.0;
    std::string state = "running";
};

// TODO 1 (C1): update the board from one event.
// Look at the event kinds in cs_race_DoNotModify.hpp and at the race
// program's output to decide which events change a team's row.
void update(std::map<int, TeamRow>& board, const Event& e) {
    // TODO 1a: when the relay starts, clear the board so that it shows only
    // the relay. Which event announces the relay? It has no team (team is -1),
    // so check for it here, before the return below.

    if (e.team < 0) return;
    TeamRow& row = board[e.team];

    // TODO 1b: update row for this team. For example:
    //   - a runner finishing the sprint: add the runner's time (e.value)
    //     to row.time
    //   - a runner finishing a relay leg: set row.legs (e.leg counts from 0),
    //     add the leg time to row.time, and set row.state to "finished"
    //     after the team's last leg
    //   - a dropped baton: the team is "DISQUALIFIED"
    //   - the winner: the team is the "WINNER"
    // Then delete the next line, which only stops an "unused variable"
    // warning.
    (void)row;
}

// draw() is complete: it prints the whole table, followed by the last event.
void draw(const std::map<int, TeamRow>& board, const Event& last) {
    std::printf("\nSCOREBOARD   race clock %7.2f s\n", last.race_time_s);
    std::printf("%s\n", std::string(52, '-').c_str());
    for (const auto& [team, row] : board)
        std::printf("%-15s leg %d/%d  %7.2f s  %s\n",
                    race::team_names[team].c_str(), row.legs, LEGS, row.time,
                    row.state.c_str());
    std::printf("%s\n%s\n", std::string(52, '-').c_str(),
                last.to_text().c_str());
}

int main() {
    std::cout << STUDENT << ": scoreboard on port " << SCOREBOARD_PORT
              << std::endl;
    std::map<int, TeamRow> board;

    // TODO 2 (C2): create the socket that receives events from the race
    // program, on address 127.0.0.1 and port SCOREBOARD_PORT.
    //   - TCP: the scoreboard is the server, so it must be started first.
    //     Create an asio::io_context and an asio::ip::tcp::acceptor on the
    //     port, then accept() one connection into an asio::ip::tcp::socket.
    //   - UDP: create an asio::ip::udp::socket bound to the port; there is
    //     no connection to accept.
    // Be ready to explain why you chose TCP or UDP.

    // TODO 3 (C3): in a loop, receive the events one at a time.
    //   - TCP is a byte stream with no message boundaries: one read can
    //     return several events, or only part of one. Each event ends with
    //     '\n', so use asio::read_until() into an asio::streambuf, then
    //     std::getline() from a std::istream on that buffer to take one line.
    //   - UDP: each receive_from() returns one whole datagram, which is one
    //     event.
    // For each event: convert the line with Event::from_json(), then call
    // update() and draw(). Call std::fflush(stdout) so the table appears at
    // once.

    // TODO 4: leave the loop when the race program finishes. With TCP,
    // read_until() reports an error (pass it an asio::error_code) when the
    // race program closes the connection. Then print a message and return.

    // The example below only shows how from_json(), update() and draw() are
    // used. Delete it once your loop works.
    Event example("leg", 0, 0, 3.75);
    std::string line = example.to_json();
    Event e = Event::from_json(line);
    update(board, e);
    draw(board, e);
}
