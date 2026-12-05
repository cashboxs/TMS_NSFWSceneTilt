# SPDX-License-Identifier: GPL-3.0-only
# Copyright (c) 2026 cashboxs (original material only)
# See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.
cmake_minimum_required(VERSION 3.24)

include(cmake/TMSModernCommonLib.cmake)
tms_check_modern_paths()
project(TMS_NSFWSceneTilt VERSION 4.0.1 LANGUAGES C CXX RC)
set(TMS_AUTHOR "cashboxs")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)
tms_import_commonlib()

configure_file(src/PluginInfo.h.in "${CMAKE_CURRENT_BINARY_DIR}/generated/PluginInfo.h" @ONLY)

add_library(${PROJECT_NAME} SHARED
    src/plugin.cpp
    src/Version.rc
    src/PCH.h
    src/NSTActorTiltInteropState.h
    src/NSTStageAPI.h
    src/NSTStageProtocolChecks.h
    src/NSTSyncRecoveryPolicy.h
    src/NSTIndoorSurfaceValidation.h
    src/NSTIndoorTiltAuthorization.h
    src/NSTPPlusPosePolicy.h
    src/NSTSexLabBridge.h
    src/NSTSexLabRoutingPolicy.h
    src/NSTSharedSlopeValidation.h
    src/OStimLegacyThreadAPI.h
    src/SKSEMenuFramework.h
    src/TMSPoseWakeTimer.h
    src/PluginInfo.h.in
)
target_include_directories(${PROJECT_NAME} PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(${PROJECT_NAME} PRIVATE CommonLibSSE::CommonLibSSE)
target_precompile_headers(${PROJECT_NAME} PRIVATE src/PCH.h)
target_compile_definitions(${PROJECT_NAME} PRIVATE NST_STAGE_BUILD WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /Zc:preprocessor /utf-8)

file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/modern-target-audit.txt" CONTENT
    "Configuration=$<CONFIG>\nCommonLibImported=TRUE\nCommonLib=$<TARGET_FILE:CommonLibSSE>\nDefinitions=$<TARGET_PROPERTY:CommonLibSSE,INTERFACE_COMPILE_DEFINITIONS>\nIncludes=$<TARGET_PROPERTY:CommonLibSSE,INTERFACE_INCLUDE_DIRECTORIES>\nLinkLibraries=$<TARGET_PROPERTY:CommonLibSSE,INTERFACE_LINK_LIBRARIES>\n")
