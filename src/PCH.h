// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 cashboxs (original project material only)
// See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.

#pragma once
#include <RE/Skyrim.h>
#include <RE/V/VirtualMachine.h>
#include <SKSE/SKSE.h>
#include <spdlog/spdlog.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <chrono>
#include <memory>
#include <mutex>
#include <Windows.h>
using namespace std::literals;

#if defined(_DEBUG) || !defined(_DLL) || _ITERATOR_DEBUG_LEVEL != 0
#error "The shared NG archive requires Release CRT and STL ABI (/MD, iterator level 0)."
#endif
