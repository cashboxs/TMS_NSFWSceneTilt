// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cstdint>
#include "NSTStageAPI.h"
inline bool NSTStageValidQueryBuffer(const NSTStage* out) noexcept {
    return out && out->size==sizeof(NSTStage) && out->version==NST_STAGE_VERSION;
}
inline bool NSTStageStaleEnd(std::uint64_t endEpoch,std::uint64_t currentEpoch) noexcept {
    return currentEpoch!=0 && endEpoch<currentEpoch;
}
template<class Point>
Point NSTStageReplaceOffset(const Point& expected,std::uint64_t currentOwner,
                           Point& fixedBase,const Point& offset) noexcept {
    if(!currentOwner) fixedBase=expected;
    return fixedBase+offset;
}
