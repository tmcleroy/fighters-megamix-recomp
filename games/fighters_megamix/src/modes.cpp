// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of Fighters Megamix Recomp: https://github.com/tmcleroy/fighters-megamix-recomp
// Fighters Megamix: options for the game's modes (the features of the category "Modes"): the size of a team in Team
// battle, a random stage in 1P mode, the computer's other outfits. What the game does with its variables is in
// PROGRESS.md; the addresses are named below.
//
// The options change the game's own variables where it reads them, at the point the game has chosen them (never a
// hack that runs on its own: they look at the game's variables after each frame, or ride on the routine that
// chooses), so a save state, run-ahead and a replay see the same game. With every option off nothing here writes
// anything.
#include "game.h"
#include "lift.h"
#include "state.h"

#include <cstdint>

namespace satrecomp {

namespace {

// --- the game's variables (work RAM, high; found by watching them over the modes: PROGRESS.md) ---

// The mode being played: 1 1P (arcade), 2 Survival, 3 VS, 4 Team battle, 5 Training (0: none, as in the attract
// mode). Written by the mode select (0x060378BC).
constexpr uint32_t kMode = 0x060E1002;
constexpr uint8_t kModeArcade = 1, kModeSurvival = 2, kModeTeam = 4;
// The stage the next fight is on (0-32); its music is the table 0x06082024's entry for it (the stage number times 8)
constexpr uint32_t kStage = 0x060E1005;
// The fighters of the fight about to start: player 1's and player 2's (the computer's, in 1P mode) character, and
// the outfit (0-3, as a button picks it on the character select: A, C ...) of each
constexpr uint32_t kCharacter = 0x060E103C;
constexpr uint32_t kOutfit = 0x060E1040;
// How many play: 1 when the computer has the second place (1P mode, Survival), 3 for two players
constexpr uint32_t kPlayers = 0x060E1001;

// What the game has for a character: 28 bytes each at 0x06081CA0: four 16-bit model numbers (+0), four texture
// numbers (+8), one pair for each outfit 0-3 (an outfit that repeats an earlier one's pair is the same look: Tokio's
// 3 is his 0), four more files (+16: motions, moves, voices, one not known), the character's own stage (+24, a
// 16-bit word) and its type (+26)
constexpr uint32_t kCharacterTable = 0x06081CA0;
constexpr int kEntryModels = 0, kEntryTextures = 8, kEntryStage = 25; // (the stage: the word's low byte)
constexpr int kCharacterEntry = 28, kCharacters = 31;
// The stages: 0-31 are the ones the Team battle's random pick draws from (0-15 with a wall around, 16-31 without),
// 32 is a stage of its own. A stage is free to use when the bit of the unlock word that its entry of the table at
// 0x0608E574 names is set (the game's own test, the one a random Team battle stage goes through); a new save has
// 0x07FF85FF
// The game's own random numbers (a linear congruential generator, 0x0605B73C, its state at 0x060FFF3C): read, to
// start the choices from where the game is (never advanced: the game's sequence stays as it was)
constexpr uint32_t kRandomSeed = 0x060FFF3C;
constexpr uint32_t kStageUnlockBit = 0x0608E574;
constexpr uint32_t kUnlocks = 0x0609FAA8;
constexpr int kStages = 32;

// The fight setter: the routine that, at the start of a fight, writes the stage (from the opponent's character,
// the 28-byte entries of the table at 0x06081CA0, whose byte 25 is the stage; or, in Team battle, the next of
// the random ones it made, 0x06095B50) and the outfit of a fighter who has the other's character
constexpr uint32_t kFightSetup = 0x06044D28;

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
const char *const kRandomStage = "random_stage";
const char *const kSurvivalStage = "survival_stage";
const char *const kCpuOutfits = "cpu_outfits";

// What the options keep between frames (in a save state)
struct ModesState {
    uint8_t teamFull[2] = {0, 0}; // the count was raised to 8 by the team size option (the picks fill a smaller team)
    uint8_t fightSetUp = 0;       // the fight setter has run since the last frame
    uint8_t pad[5] = {};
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

// A routine of the game's that has been reached: written down for the end of the frame, when its results are there
bool FightSetup(Guest &) {
    g_state.fightSetUp = 1;
    return false; // (the game's own routine runs)
}

// A stage other than the one the game chose, picked at random from those that are free to use
void RandomStage() {
    const uint8_t own = Get8(kStage);
    uint8_t free[kStages];
    int count = 0;
    const uint32_t unlocked = Ram32(kUnlocks);
    for (int stage = 0; stage < kStages; stage++) {
        if (stage != own && ((unlocked >> (Get8(kStageUnlockBit + static_cast<uint32_t>(stage)) & 31)) & 1)) {
            free[count++] = static_cast<uint8_t>(stage);
        }
    }
    if (count) {
        Set8(kStage, free[((Random() ^ Ram32(kRandomSeed)) >> 8) % static_cast<uint32_t>(count)]);
    }
}

// The stage the game gives an opponent in 1P mode: its character's own
void OpponentsOwnStage() {
    const uint8_t character = Get8(kCharacter + 1);
    if (character < kCharacters) {
        Set8(kStage, Get8(kCharacterTable + static_cast<uint32_t>(character) * kCharacterEntry + kEntryStage));
    }
}

// The computer's fighter in an outfit picked at random from the character's own (not the same as player 1's, with
// the same character: the game keeps those apart)
void RandomComputerOutfit() {
    const uint8_t character = Get8(kCharacter + 1);
    if (character >= kCharacters) {
        return;
    }
    const uint8_t *entry = Ram(kCharacterTable + static_cast<uint32_t>(character) * kCharacterEntry);
    if (!entry) {
        return;
    }
    uint8_t outfits[4];
    int count = 0;
    for (int outfit = 0; outfit < 4; outfit++) {
        const uint16_t model = static_cast<uint16_t>(entry[kEntryModels + outfit * 2] << 8 | entry[kEntryModels + 1 + outfit * 2]);
        const uint16_t texture = static_cast<uint16_t>(entry[kEntryTextures + outfit * 2] << 8 | entry[kEntryTextures + 1 + outfit * 2]);
        bool repeated = false;
        for (int earlier = 0; earlier < outfit; earlier++) {
            repeated = repeated || (model == static_cast<uint16_t>(entry[kEntryModels + earlier * 2] << 8 | entry[kEntryModels + 1 + earlier * 2]) &&
                                    texture == static_cast<uint16_t>(entry[kEntryTextures + earlier * 2] << 8 | entry[kEntryTextures + 1 + earlier * 2]));
        }
        const bool player1s = Get8(kCharacter) == character && Get8(kOutfit) == outfit;
        if (!repeated && !player1s) {
            outfits[count++] = static_cast<uint8_t>(outfit);
        }
    }
    if (count) {
        Set8(kOutfit + 1, outfits[((Random() ^ Ram32(kRandomSeed)) >> 8) % static_cast<uint32_t>(count)]);
    }
}

} // namespace

void ModesAfterFrame() {
    Random(); // (one step a frame: when a choice is made depends on when the player got there)
    TeamSizeAfterFrame();
    if (g_state.fightSetUp) {
        g_state.fightSetUp = 0;
        const bool computerFights = Get8(kPlayers) == 1;
        const uint8_t mode = Get8(kMode);
        if (mode == kModeArcade && computerFights && FeatureOn(kRandomStage)) {
            RandomStage();
        }
        if (mode == kModeSurvival && computerFights) {
            switch (FeatureValue(kSurvivalStage)) {
            case 1:
                RandomStage();
                break;
            case 2:
                OpponentsOwnStage();
                break;
            default:
                break;
            }
        }
        if ((mode == kModeArcade || mode == kModeSurvival) && computerFights && FeatureOn(kCpuOutfits)) {
            RandomComputerOutfit();
        }
    }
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
    game.features.push_back({kRandomStage, "Modes", "Random stage",
                             "In 1P mode every fight is on a stage picked at random, not the opponent's own."});
    game.features.push_back({kSurvivalStage, "Modes", "Survival stage",
                             "Where Survival mode is fought. Wolf's: the cage the game uses. Random: a new stage at every fight. "
                             "Opponent's: each opponent's own stage, as in 1P mode.",
                             0, {"Wolf's", "Random", "Opponent's"}});
    game.features.push_back({kCpuOutfits, "Modes", "Random CPU outfits",
                             "In 1P mode and Survival the computer's fighter wears one of its outfits, picked at random."});
    static const Lift lifts[] = {
        {"FightSetup", kFightSetup, 0x30, 0x186AEC94D9AFA273ull, FightSetup},
    };
    RegisterLifts(lifts, sizeof(lifts) / sizeof(lifts[0]));
}

} // namespace satrecomp
