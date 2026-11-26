#ifndef CS_RACE_DONOTMODIFY_HPP
#define CS_RACE_DONOTMODIFY_HPP

#include <array>
#include <cstdio>
#include <string>
#include <utility>

namespace race {

inline constexpr int MAX_TEAMS = 6;
inline constexpr int LEGS = 4;

inline const std::array<std::string, MAX_TEAMS> team_names = {
    "Jamaica",     "United States", "Great Britain",
    "Switzerland", "Netherlands",   "Canada"};

inline const std::array<std::array<std::string, LEGS>, MAX_TEAMS>
    runner_names = {{{"Williams", "Thompson-Herah", "Fraser-Pryce", "Jackson"},
                     {"Oliver", "Daniels", "Prandini", "Thomas"},
                     {"Philip", "Lansiquot", "Asher-Smith", "Neita"},
                     {"Del Ponte", "Kambundji", "Kora", "Dietsche"},
                     {"Van Leeuwen", "Visser", "Schippers", "Klaver"},
                     {"Emmanuel", "Gordon", "Leduc", "Brown"}}};

struct Event {
    std::string kind;
    int team = -1;
    int leg = -1;
    double race_time_s = 0.0;
    double value = 0.0;
    std::string text;

    Event() = default;
    Event(std::string k, int t = -1, int l = -1, double v = 0.0,
          std::string txt = {})
        : kind(std::move(k)),
          team(t),
          leg(l),
          value(v),
          text(std::move(txt)) {}

    std::string runner() const {
        if (team < 0 || leg < 0) return "";
        return runner_names[team][leg] + " (" + team_names[team] + ")";
    }

    std::string to_text() const {
        char t[32];
        std::snprintf(t, sizeof t, "[%7.2f s] ", race_time_s);
        char v[32];
        std::snprintf(v, sizeof v, "%.2f", value);
        std::string s = t;
        if (kind == "ready") return s + runner() + " is on the blocks";
        if (kind == "finish") return s + runner() + " finished in " + v + " s";
        if (kind == "baton") return s + runner() + " took the baton";
        if (kind == "leg")
            return s + runner() + " ran leg " + std::to_string(leg + 1) +
                   " in " + v + " s";
        if (kind == "drop")
            return s + runner() + " DROPPED the baton: " + team_names[team] +
                   " is disqualified";
        if (kind == "winner") return s + team_names[team] + " is the WINNER!";
        if (kind == "warmup_in")
            return s + runner() + " is warming up (" +
                   std::to_string(static_cast<int>(value)) + " on the track)";
        if (kind == "warmup_out") return s + runner() + " finished warming up";
        if (kind == "clock") return s + "Race clock";
        return text;
    }

    std::string to_json() const {
        std::string esc;
        for (char c : text) {
            if (c == '"' || c == '\\') esc += '\\';
            esc += c;
        }
        char v[32];
        std::snprintf(v, sizeof v, "%.3f", value);
        char t[32];
        std::snprintf(t, sizeof t, "%.3f", race_time_s);
        return std::string("{\"kind\":\"") + kind +
               "\",\"team\":" + std::to_string(team) +
               ",\"leg\":" + std::to_string(leg) + ",\"time\":" + t +
               ",\"value\":" + v + ",\"text\":\"" + esc + "\"}";
    }

    static Event from_json(const std::string& line) {
        auto field = [&line](const std::string& key) {
            std::string k = "\"" + key + "\":";
            std::size_t p = line.find(k);
            if (p == std::string::npos) return std::string();
            p += k.size();
            if (p < line.size() && line[p] == '"') {
                std::string out;
                for (++p; p < line.size() && line[p] != '"'; ++p) {
                    if (line[p] == '\\' && p + 1 < line.size()) ++p;
                    out += line[p];
                }
                return out;
            }
            return line.substr(p, line.find_first_of(",}", p) - p);
        };
        Event e(field("kind"), std::stoi(field("team")),
                std::stoi(field("leg")), std::stod(field("value")),
                field("text"));
        e.race_time_s = std::stod(field("time"));
        return e;
    }
};

}

#endif
