// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs (original project material only)
// See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.

#pragma once
#include <cstdint>
#include <algorithm>

namespace NSTPPlusPose {
constexpr std::int32_t kEarliestCommitAgeMs=650;
constexpr std::int32_t kStableHoldMs=300;
constexpr std::uint32_t kMinimumSamples=3;
constexpr std::int32_t kSampleIntervalMs=100;
constexpr std::int32_t kDeadlineMs=5000;
constexpr std::int32_t kLateCheckAtMs=2650;

struct StabilityWindow {
    std::int64_t fromMs{-1};
    std::uint32_t samples{0};
    void Reset() { fromMs=-1; samples=0; }
    void Observe(std::int64_t atMs,bool unchanged) {
        if (atMs<0) { Reset(); return; }
        if (fromMs<0 || !unchanged) {fromMs=atMs; samples=1;}
        else if (samples<1000000) ++samples;
    }
    std::int64_t HoldMs(std::int64_t nowMs) const {
        return fromMs>=0 && nowMs>=fromMs ? nowMs-fromMs : 0;
    }
    bool Ready(std::int64_t elapsedMs,std::int64_t nowMs) const {
        return elapsedMs>=kEarliestCommitAgeMs && elapsedMs<=kDeadlineMs &&
            samples>=kMinimumSamples && HoldMs(nowMs)>=kStableHoldMs;
    }
};
inline std::int32_t LateCheckDelayMs(std::int64_t elapsedMs) {
    return static_cast<std::int32_t>(std::max<std::int64_t>(0,kLateCheckAtMs-std::max<std::int64_t>(elapsedMs,0)));
}
}
