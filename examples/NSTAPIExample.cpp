// SPDX-License-Identifier: GPL-3.0-only
// Compile as C++17+ on Windows x64. Call only at a skeleton-safe update phase.
// API usage example. Not required for integration.
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <type_traits>
#include "NSTStageAPI.h"
static_assert(std::is_same_v<decltype(&NST_QueryStage),NSTQueryStageFn>);
static_assert(std::is_same_v<decltype(&NST_SetStageOffset),NSTSetOffsetFn>);
static_assert(std::is_same_v<decltype(&NST_BeginStageScope),NSTScopeFn>);
static_assert(std::is_same_v<decltype(&NST_EndStageScope),NSTScopeFn>);
static_assert(std::is_same_v<decltype(&NST_QueryActorTilt),NSTQueryActorTiltFn>);
static_assert(std::is_same_v<decltype(&NST_WithdrawPreStageOffset),NSTWithdrawPreStageOffsetFn>);
enum class Result { OriginalPath, Wait, Submitted, Rejected };
Result UpdateExample(uint32_t actor,uint64_t owner,const float parentLocalShare[3]) {
    auto module=GetModuleHandleW(L"TMS_NSFWSceneTilt.dll");
    if(!module) return Result::OriginalPath;
    auto begin=reinterpret_cast<NSTScopeFn>(GetProcAddress(module,"NST_BeginStageScope"));
    auto end=reinterpret_cast<NSTScopeFn>(GetProcAddress(module,"NST_EndStageScope"));
    auto query=reinterpret_cast<NSTQueryStageFn>(GetProcAddress(module,"NST_QueryStage"));
    auto set=reinterpret_cast<NSTSetOffsetFn>(GetProcAddress(module,"NST_SetStageOffset"));
    if(!begin || !end || !query || !set) return Result::OriginalPath;
    begin();
    struct Unlock { NSTScopeFn end; ~Unlock(){end();} } unlock{end};
    NSTStage frame;
    auto state=query(actor,&frame);
    if(state==NST_STAGE_UNMANAGED) return Result::OriginalPath;
    if(state!=NST_STAGE_READY) return Result::Wait;
    // In a group: query ALL actors and require matching thread/epoch/revision.
    // Clear samples if epoch/revision changed. Solve in stage space, then convert
    // the solved displacement to this carrier parent's LOCAL units before Set.
    // This example accepts an already converted absolute share. Zero releases it.
    return set(actor,frame.epoch,frame.revision,owner,parentLocalShare)?Result::Submitted:Result::Rejected;
}
