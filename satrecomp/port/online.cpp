// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Tommy McLeroy. Part of satrecomp: https://github.com/tmcleroy/satrecomp
// Online play's game and match (online.h).
#include "online.h"

#include "port.h"

#include "../runtime/game.h"
#include "game_info.h" // generated from games/<id>/game.cfg

#include <zlib.h>
#include <algorithm>
#include <cstring>

namespace port {

uint64_t SaturnNetGame::Frame() const {
    return port.frame;
}

void SaturnNetGame::Keep(std::vector<uint8_t> &data) {
    port.KeepGame(data);
}

void SaturnNetGame::PutBack(const std::vector<uint8_t> &data) {
    port.PutGameBack(data);
}

void SaturnNetGame::Step(const uint16_t players[2], bool drawing, bool picture) {
    port.NetStep(players, drawing, picture);
}

uint32_t SaturnNetGame::StateHash() {
    return port.GameHash();
}

std::vector<uint8_t> SaturnNetGame::BoardMemories() {
    return port.SaveMemory();
}

bool SaturnNetGame::TakeBoardMemories(const std::vector<uint8_t> &memories) {
    return port.TakeSaveMemory(memories);
}

std::string SaturnNetGame::GameId() const {
    return GAME_ID;
}

std::string SaturnNetGame::GameName() const {
    return GAME_NAME;
}

std::string SaturnNetGame::SetName() const {
    return GAME_DISC_NAME;
}

uint32_t SaturnNetGame::BuildHash() const {
    // The game's id and the program's version, and the disc's: its header and start-up program (the product number,
    // the version, the region), the names of its files, and whether the second disc is there (a game reads files from
    // it: Fighting Vipers' Japanese characters)
    uLong h = crc32(0, nullptr, 0);
    auto add = [&](const void *data, size_t size) { h = crc32(h, static_cast<const Bytef *>(data), static_cast<uInt>(size)); };
    add(GAME_ID, strlen(GAME_ID));
    add(kVersion, strlen(kVersion));
    for (const DiscFiles *disc : {&port.discFiles, port.haveExtraDisc ? &port.extraDiscFiles : nullptr}) {
        if (!disc) {
            add("-", 1);
            continue;
        }
        add(disc->SystemArea().data(), disc->SystemArea().size());
        std::vector<uint8_t> first;
        if (disc->ReadFirstFile(first)) {
            add(first.data(), first.size());
        }
        for (const std::string &name : disc->Names()) {
            add(name.data(), name.size() + 1);
        }
    }
    return static_cast<uint32_t>(h);
}

int SaturnNetGame::Feature(const std::string &name) const {
    return satrecomp::FeatureSetting(name.c_str());
}

void SaturnNetGame::SetFeatureForNow(const std::string &name, int value) {
    satrecomp::SetFeatureForNow(name.c_str(), value);
}

bool SaturnNetGame::CountsSets() const {
    return satrecomp::TheGame().matchResult && satrecomp::TheGame().versus;
}

int SaturnNetGame::MatchResult() {
    return satrecomp::TheGame().matchResult ? satrecomp::TheGame().matchResult() : -1;
}

bool SaturnNetGame::Versus() {
    return satrecomp::TheGame().versus && satrecomp::TheGame().versus();
}

bool Online::Start() {
    net = std::make_unique<Netplay>(settings);
    state = net->Begin(game, why) ? 0 : -1;
    return state == 0;
}

void Online::Wait() {
    if (state == 0) {
        state = net->Waiting(game, why);
    }
}

std::vector<std::string> Online::WaitingText() const {
    std::vector<std::string> text = {net ? net->waiting : std::string()};
    if (net && !net->code.empty()) {
        text.push_back("The match's code: " + net->code);
    }
    if (net && !net->Invited().empty()) {
        text.push_back(net->Invitation() == "declined" ? net->Invited() + " declined." : "Invited: " + net->Invited());
    }
    if (net && net->StrictNetwork() == 1) {
        text.push_back("This network looks strict: the relay is used if nothing else works");
    }
    text.push_back("Esc to stop");
    return text;
}

std::vector<satrecomp::HudLine> Online::Readout() const {
    std::vector<satrecomp::HudLine> lines;
    if (!net || state != 1) {
        return lines;
    }
    // (the names at the bottom corners, unless hidden; the ping and the input delay between them, as the Online page
    // chose; the set's score at the top)
    if (!satrecomp::FeatureOn("online_hide_names")) {
        lines.push_back({0.01f, 0.95f, -1, net->Name(0).empty() ? "PLAYER 1" : net->Name(0)});
        lines.push_back({0.99f, 0.95f, 1, net->Name(1).empty() ? "PLAYER 2" : net->Name(1)});
    }
    std::string words = satrecomp::FeatureOn("online_ping") ? "PING " + std::to_string(net->Ping()) + " MS" : "";
    if (satrecomp::FeatureOn("online_delay")) {
        words += (words.empty() ? "DELAY " : "  DELAY ") + std::to_string(net->Delay());
    }
    if (net->Relayed()) {
        words += words.empty() ? "RELAY" : "  RELAY";
    }
    if (!words.empty()) {
        lines.push_back({0.5f, 0.95f, 0, words});
    }
    if (net->Set().Counting()) {
        const std::string format = net->Set().Target() ? net->Set().Format() : "-";
        lines.push_back({0.5f, 0.08f, 0, std::to_string(net->Set().Score(0)) + "  " + format + "  " + std::to_string(net->Set().Score(1))});
    }
    return lines;
}

} // namespace port
