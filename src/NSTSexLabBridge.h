// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs (original project material only)
// See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.

#pragma once
#include "RE/T/TESQuest.h"
#include "RE/B/BGSRefAlias.h"
#include <array>
#include <cstdint>
#include <vector>
#include <optional>

namespace NSTSexLab {
inline constexpr std::array<std::uint32_t, 15> kSlotLocalIDs{
    0x61EEF, 0x62452, 0x6C62C, 0x6C62D, 0x6C62E,
    0x6C62F, 0x6C630, 0x6C631, 0x6C632, 0x6C633,
    0x6C634, 0x6C635, 0x6C636, 0x6C637, 0x6C638
};

inline RE::TESQuest* ResolveQuest(std::uint32_t threadID) {
    if (threadID >= kSlotLocalIDs.size()) return nullptr;
    auto* handler = RE::TESDataHandler::GetSingleton();
    return handler ? handler->LookupForm<RE::TESQuest>(kSlotLocalIDs[threadID], "SexLab.esm") : nullptr;
}

inline std::optional<std::uint32_t> ResolveThreadFromSender(std::uint32_t senderID) {
    if (!senderID) return std::nullopt;
    for (std::uint32_t tid=0; tid<kSlotLocalIDs.size(); ++tid) {
        if (auto* quest=ResolveQuest(tid); quest && quest->GetFormID()==senderID)
            return tid;
    }
    return std::nullopt;
}

inline std::vector<std::uint32_t> SnapshotActors(std::uint32_t tid, std::uint32_t senderID) {
    auto* quest = ResolveQuest(tid);
    if (!quest || senderID != quest->GetFormID() || quest->aliases.size() < 5) return {};
    std::vector<std::uint32_t> actors;
    actors.reserve(5);
    for (std::size_t i = 0; i < 5; ++i) {
        auto* alias = skyrim_cast<RE::BGSRefAlias*>(quest->aliases[i]);
        if (!alias) return {};
        if (auto* actor = alias->GetActorReference()) {
            actors.push_back(actor->GetFormID());
        }
    }
    return actors;
}
}
