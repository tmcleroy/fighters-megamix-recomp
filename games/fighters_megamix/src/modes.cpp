// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of Fighters Megamix Recomp: https://github.com/tmcleroy/fighters-megamix-recomp
// Fighters Megamix: options for the game's modes (the features of the category "Modes"): the size of a team in Team
// battle. What the game does with its variables is in
// PROGRESS.md; the addresses are named below.
//
// The options change the game's own variables where it reads them, at the point the game has chosen them (never a
// hack that runs on its own: they look at the game's variables after each frame, or ride on the routine that
// chooses), so a save state, run-ahead and a replay see the same game. With every option off nothing here writes
// anything.
#include "game.h"
#include "state.h"

#include <cstdint>

namespace satrecomp {

namespace {

// --- the game's variables (work RAM, high; found by watching them over the modes: PROGRESS.md) ---

// The mode being played: 1 1P (arcade), 2 Survival, 3 VS, 4 Team battle, 5 Training (0: none, as in the attract
// mode). Written by the mode select (0x060378BC).
constexpr uint32_t kMode = 0x060E1002;
constexpr uint8_t kModeTeam = 4;
// Team battle: while the teams are chosen (kTeamState is 1) each player has a row of 8 places (a character each,
// 0x20 for a place not filled), a terminator after them (0x20), and a count of the places filled. The count
// goes up with each pick and down with each cancel; 8 means "all filled, press A for OK", 9 is "OK pressed". The
// computer's team (1P VS CPU) is made as the player picks, one for each of theirs. When OK is pressed the game
// counts the places filled (0x0603EBF6): that is the size of each team, 0x06095B30 and 0x06095BDB, and each
// fight is the two teams' next fighters; the team that has none left has lost.
constexpr uint32_t kTeamState = 0x06095B28;
constexpr uint32_t kTeamRow = 0x06095B10;    // player 1's places; player 2's follow, 9 bytes on (0x06095B19)
constexpr uint32_t kTeamCount = 0x06095B2E;  // player 1's count; player 2's is the next byte (the computer's is 8)
constexpr uint8_t kPlaceEmpty = 0x20;
constexpr int kPlaces = 8;

const char *const kTeamSize = "team_size";

// What the options keep between frames (in a save state)
struct ModesState {
    uint8_t teamFull[2] = {0, 0}; // the count was raised to 8 by the team size option (the picks fill a smaller team)
    uint8_t pad[6] = {};
    uint32_t random = 0x2545F491;
};
ModesState g_state;

uint8_t Get8(uint32_t address) {
    const uint8_t *p = Ram(address);
    return p ? *p : 0;
}
void Set8(uint32_t address, uint8_t value) {
    if (uint8_t *p = Ram(address)) {
        *p = value;
    }
}

uint32_t Random() {
    uint32_t x = g_state.random;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_state.random = x;
    return x;
}

// A team smaller than 8: the number of places a player picks (8 when the option is off)
int TeamSize() {
    return kPlaces - FeatureValue(kTeamSize);
}

int PlacesFilled(uint32_t row) {
    int filled = 0;
    for (int i = 0; i < kPlaces; i++) {
        filled += Get8(row + static_cast<uint32_t>(i)) != kPlaceEmpty;
    }
    return filled;
}

// While the teams are chosen: a player who has filled the places the option allows has filled the team (the count
// goes to 8, the game asks for OK), and the places past the size stay empty, whatever the game fills in them (the
// computer's team is made one for each of the player's, and the game fills its last places when the count is 8).
// A cancel from "all filled" is told by the count: the game takes it from 8 to 7, and the last pick goes then
void TeamSizeAfterFrame() {
    const int size = TeamSize();
    if (Get8(kMode) != kModeTeam || Get8(kTeamState) != 1 || size >= kPlaces) {
        g_state.teamFull[0] = g_state.teamFull[1] = 0;
        return;
    }
    for (int player = 0; player < 2; player++) {
        const uint32_t row = kTeamRow + static_cast<uint32_t>(player) * (kPlaces + 1);
        const uint32_t count = kTeamCount + static_cast<uint32_t>(player);
        const int counted = Get8(count);
        if (g_state.teamFull[player]) {
            if (counted < kPlaces) {
                // (cancelled from "all filled": the game took off the 8th, which is empty; the last pick goes)
                g_state.teamFull[player] = 0;
                if (counted == kPlaces - 1) {
                    Set8(count, static_cast<uint8_t>(size - 1));
                    Set8(row + static_cast<uint32_t>(size - 1), kPlaceEmpty);
                }
            }
        } else if (counted == size && PlacesFilled(row) == size) {
            Set8(count, kPlaces);
            g_state.teamFull[player] = 1;
        }
    }
    for (int player = 0; player < 2; player++) {
        for (int place = size; place < kPlaces; place++) {
            Set8(kTeamRow + static_cast<uint32_t>(player) * (kPlaces + 1) + static_cast<uint32_t>(place), kPlaceEmpty);
        }
    }
}

} // namespace

void ModesAfterFrame() {
    Random(); // (one step a frame: when a choice is made depends on when the player got there)
    TeamSizeAfterFrame();
}

void ModesState(Archive &ar) {
    ar.Pod(g_state);
}

void RegisterModes() {
    Game &game = TheGame();
    game.features.push_back({kTeamSize, "Modes", "Team battle size",
                             "How many fighters each team has in Team battle mode: pick that many on the team screen, "
                             "then OK. The game's own is 8 against 8.",
                             0, {"8", "7", "6", "5", "4", "3", "2", "1"}});
}

} // namespace satrecomp
