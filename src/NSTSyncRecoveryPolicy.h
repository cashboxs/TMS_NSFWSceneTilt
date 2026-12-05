// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

class NSTSyncRecoveryPolicy final {
public:
    static constexpr std::int64_t WindowMs=10000;
    static constexpr std::int64_t RapidIntervalMs=1000;
    static constexpr std::size_t Capacity=32;
    enum class Admission { kBaselineCandidate, kRapidCandidate, kRateLimited, kInvalidSequence };
    Admission Begin(std::int64_t now, std::uint32_t limit) noexcept {
        if (closed_ || pending_ || now<0 || (hasLast_ && now<last_)) return Admission::kInvalidSequence;
        Observe(now);
        if(!limit || limit>Capacity || count_>=limit) return Admission::kRateLimited;
        rapid_=hasLast_ && now-last_<RapidIntervalMs;
        events_[count_++]={now,rapid_}; last_=now; hasLast_=true; pending_=true;
        return rapid_?Admission::kRapidCandidate:Admission::kBaselineCandidate;
    }
    bool Commit() noexcept {
        if(!pending_ || closed_) return false;
        pending_=false;
        if(rapid_) ++guardedUpdates_; else ++normalUpdates_;
        return true;
    }
    void Fail() noexcept {
        if(!closed_) ++failures_;
        pending_=false; closed_=true;
    }
    void Reset() noexcept { *this=NSTSyncRecoveryPolicy{}; }
    void Observe(std::int64_t now) noexcept {
        if(now<0 || (hasLast_ && now<last_)) return;
        std::size_t kept=0;
        for(std::size_t i=0;i<count_;++i)
            if(now-events_[i].at<WindowMs) events_[kept++]=events_[i];
        count_=kept;
    }
    std::size_t WindowAttempts() const noexcept { return count_; }
    std::size_t AbnormalUsed() const noexcept {
        std::size_t n=failures_?1:0;
        for(std::size_t i=0;i<count_;++i) if(events_[i].rapid) ++n;
        return n;
    }
    std::uint64_t NormalUpdates() const noexcept { return normalUpdates_; }
    std::uint64_t GuardedUpdates() const noexcept { return guardedUpdates_; }
    std::uint64_t Failures() const noexcept { return failures_; }
    bool LastWasRapid() const noexcept { return rapid_; }
private:
    struct Event { std::int64_t at{}; bool rapid{}; };
    std::array<Event,Capacity> events_{};
    std::size_t count_{};
    std::int64_t last_{};
    std::uint64_t normalUpdates_{}, guardedUpdates_{}, failures_{};
    bool hasLast_{},pending_{},rapid_{},closed_{};
};
