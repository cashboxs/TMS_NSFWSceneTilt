// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs (original project material only)
// See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.

#pragma once
#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>

namespace NSTSexLabRouting {
enum class PPlusEventKind : std::uint8_t { kReady, kClear };
struct PPlusEvent {
    PPlusEventKind kind{};
    std::uint32_t thread{};
};

inline std::optional<PPlusEvent> ParsePPlusEvent(std::string_view name, std::uint32_t threadCount) {
    constexpr std::string_view ready = "SSL_READY_Thread";
    constexpr std::string_view clear = "SSL_CLEAR_Thread";
    const bool isReady = name.starts_with(ready);
    const bool isClear = name.starts_with(clear);
    if (!isReady && !isClear) return std::nullopt;
    const auto suffix = name.substr((isReady ? ready : clear).size());
    if (suffix.empty()) return std::nullopt;
    std::uint32_t tid = 0;
    const auto [ptr, err] = std::from_chars(suffix.data(), suffix.data() + suffix.size(), tid);
    if (err != std::errc{} || ptr != suffix.data() + suffix.size() || tid >= threadCount) return std::nullopt;
    return PPlusEvent{isReady ? PPlusEventKind::kReady : PPlusEventKind::kClear, tid};
}

inline bool FingerprintFresh(std::int64_t markerAtMs, std::int64_t nowMs, std::int64_t maxAgeMs) {
    return markerAtMs > 0 && nowMs >= markerAtMs && nowMs - markerAtMs <= maxAgeMs;
}
}
