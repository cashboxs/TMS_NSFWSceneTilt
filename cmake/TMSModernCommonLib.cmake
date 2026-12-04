# SPDX-License-Identifier: GPL-3.0-only
# Copyright (c) 2026 cashboxs (original material only)
# See ADDITIONAL_TERMS.md and THIRD_PARTY_NOTICES.md.
macro(tms_check_modern_paths)
    if("${TMS_MODERN_ROOT}" STREQUAL "")
        message(FATAL_ERROR "Set the user environment variable TMS_MODERN_ROOT to the existing Skyrim 1.7 SDK root, then restart Visual Studio.")
    endif()
    if(NOT IS_ABSOLUTE "${TMS_MODERN_ROOT}" OR NOT IS_DIRECTORY "${TMS_MODERN_ROOT}")
        message(FATAL_ERROR "Select Debug or Release with a valid TMS_MODERN_ROOT.")
    endif()
    get_filename_component(MODERN_ROOT "${TMS_MODERN_ROOT}" ABSOLUTE)
    set(_expected_vcpkg "${MODERN_ROOT}/SDK/vcpkg-modern")
    set(_expected_toolchain "${_expected_vcpkg}/scripts/buildsystems/vcpkg.cmake")
    set(_expected_installed "${MODERN_ROOT}/Dependencies/modern-v12.1.0/probe-release/vcpkg_installed")
    get_filename_component(_actual_vcpkg "$ENV{VCPKG_ROOT}" ABSOLUTE)
    get_filename_component(_actual_toolchain "${CMAKE_TOOLCHAIN_FILE}" ABSOLUTE)
    get_filename_component(_actual_installed "${VCPKG_INSTALLED_DIR}" ABSOLUTE)
    foreach(_kind vcpkg toolchain installed)
        string(TOLOWER "${_actual_${_kind}}" _actual)
        string(TOLOWER "${_expected_${_kind}}" _expected)
        if(NOT _actual STREQUAL _expected)
            message(FATAL_ERROR "Modern ${_kind} path mismatch: ${_actual_${_kind}}; expected ${_expected_${_kind}}")
        endif()
    endforeach()
    if(VCPKG_MANIFEST_INSTALL OR NOT VCPKG_MANIFEST_MODE OR
       NOT VCPKG_TARGET_TRIPLET STREQUAL "x64-windows-static-md" OR
       NOT VCPKG_HOST_TRIPLET STREQUAL "x64-windows" OR
       NOT EXISTS "${_expected_installed}/vcpkg/status" OR
       NOT EXISTS "${_expected_toolchain}" OR
       NOT EXISTS "${MODERN_ROOT}/SDK/CommonLibSSE-NG/8ffc2b74/CMakeLists.txt")
        message(FATAL_ERROR "Use the existing Modern SDK/installed dependencies with manifest install OFF.")
    endif()
    if(TMS_BUILD_COMMONLIB_FROM_SOURCE)
        message(FATAL_ERROR "This template only imports the local library. Rebuild the SDK separately; see BUILD.md.")
    endif()
endmacro()

macro(tms_import_commonlib)
    string(REPLACE "\\" "/" _sdk_version "$ENV{WindowsSDKVersion}")
    string(REGEX REPLACE "/+$" "" _sdk_version "${_sdk_version}")
    if(NOT _sdk_version STREQUAL "10.0.26100.0")
        message(FATAL_ERROR "Use Windows SDK 10.0.26100.0; got ${_sdk_version}")
    endif()
    set(ENABLE_SKYRIM_SE ON CACHE BOOL "" FORCE)
    set(ENABLE_SKYRIM_AE ON CACHE BOOL "" FORCE)
    set(ENABLE_SKYRIM_VR OFF CACHE BOOL "" FORCE)
    foreach(_opt BUILD_TESTS SKSE_SUPPORT_PATCH_SAFETY SKSE_SUPPORT_XBYAK REX_OPTION_INI REX_OPTION_JSON REX_OPTION_TOML COMMONLIB_PREBUILT COMMONLIB_ENABLE_IPO)
        set(${_opt} OFF CACHE BOOL "" FORCE)
    endforeach()
    set(COMMONLIB_PREBUILT_DIR "" CACHE PATH "" FORCE)
    if(TARGET CommonLibSSE OR TARGET CommonLibSSE::CommonLibSSE)
        message(FATAL_ERROR "CommonLib target already exists; do not mix source/import or Legacy/Modern.")
    endif()
    if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR
       NOT CMAKE_BUILD_TYPE MATCHES "^(Debug|Release)$" OR CMAKE_CONFIGURATION_TYPES OR
       NOT CMAKE_MSVC_RUNTIME_LIBRARY STREQUAL "MultiThreadedDLL" OR
       NOT CMAKE_CXX_COMPILER_VERSION VERSION_EQUAL "19.51.36256" OR
       NOT ENABLE_SKYRIM_SE OR NOT ENABLE_SKYRIM_AE OR ENABLE_SKYRIM_VR OR
       SKSE_SUPPORT_XBYAK OR SKSE_SUPPORT_PATCH_SAFETY OR REX_OPTION_INI OR
       REX_OPTION_JSON OR REX_OPTION_TOML OR COMMONLIB_ENABLE_IPO)
        message(FATAL_ERROR "The local NG archive requires the frozen SE+AE x64 Release ABI (/MD), in Debug or Release.")
    endif()
    set(_ng_headers "${MODERN_ROOT}/SDK/CommonLibSSE-NG/8ffc2b74")
    set(_ng_lib "${MODERN_ROOT}/SDK/CommonLibSSE-NG/prebuilt/8ffc2b74/se-ae-x64-release-md/CommonLibSSE.lib")
    if(NOT EXISTS "${_ng_lib}")
        message(FATAL_ERROR "Local NG archive missing: ${_ng_lib}. Copy the validated source-built archive first. No automatic fallback. See BUILD.md.")
    endif()
    foreach(_header IN ITEMS SKSE/SKSE.h RE/Skyrim.h)
        if(NOT EXISTS "${_ng_headers}/include/${_header}")
            message(FATAL_ERROR "Pinned NG header missing: ${_ng_headers}/include/${_header}. Preserve the original SDK source tree.")
        endif()
    endforeach()
    set(_ng_openvr_headers "${_ng_headers}/extern/openvr/headers")
    if(IS_DIRECTORY "${_ng_openvr_headers}")
        message(STATUS "Optional OpenVR headers: ${_ng_openvr_headers}")
    else()
        message(STATUS "Optional OpenVR headers absent (VR disabled); continuing.")
    endif()
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        if(NOT CMAKE_CXX_FLAGS_DEBUG STREQUAL "/Zi /Od /Ob0 /DNDEBUG")
            message(FATAL_ERROR "Debug requires the preset's Release-ABI flags (/Zi /Od /Ob0 /DNDEBUG).")
        endif()
    endif()
    set(CMAKE_MAP_IMPORTED_CONFIG_DEBUG Release)
    set(_modern_triplet_dir "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")
    foreach(_pkg fmt spdlog directxtk)
        if(NOT IS_DIRECTORY "${_modern_triplet_dir}/share/${_pkg}")
            message(FATAL_ERROR "Modern package directory missing: ${_pkg}")
        endif()
        set(${_pkg}_DIR "${_modern_triplet_dir}/share/${_pkg}" CACHE PATH "Pinned Modern dependency" FORCE)
        find_package(${_pkg} CONFIG REQUIRED PATHS "${${_pkg}_DIR}" NO_DEFAULT_PATH)
    endforeach()
    foreach(_target fmt::fmt spdlog::spdlog Microsoft::DirectXTK)
        if(NOT TARGET ${_target})
            message(FATAL_ERROR "Required Modern dependency target missing: ${_target}")
        endif()
    endforeach()
    file(REAL_PATH "${_modern_triplet_dir}" _modern_triplet_real)
    string(TOLOWER "${_modern_triplet_real}/" _modern_prefix)
    foreach(_pkg fmt spdlog directxtk)
        file(REAL_PATH "${${_pkg}_DIR}" _pkg_real)
        string(TOLOWER "${_pkg_real}/" _pkg_real_lower)
        string(FIND "${_pkg_real_lower}" "${_modern_prefix}" _prefix_pos)
        if(NOT _prefix_pos EQUAL 0)
            message(FATAL_ERROR "Unexpected package location: ${_pkg}=${${_pkg}_DIR}")
        endif()
    endforeach()
    add_library(CommonLibSSE STATIC IMPORTED GLOBAL)
    add_library(CommonLibSSE::CommonLibSSE ALIAS CommonLibSSE)
    set_target_properties(CommonLibSSE PROPERTIES
        IMPORTED_CONFIGURATIONS RELEASE
        IMPORTED_LOCATION_RELEASE "${_ng_lib}"
        MAP_IMPORTED_CONFIG_DEBUG Release
        IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE CXX)
    target_include_directories(CommonLibSSE INTERFACE "${_ng_headers}/include")
    if(IS_DIRECTORY "${_ng_openvr_headers}")
        target_include_directories(CommonLibSSE INTERFACE "${_ng_openvr_headers}")
    endif()
    target_compile_definitions(CommonLibSSE INTERFACE
        WINVER=0x0601 _WIN32_WINNT=0x0601
        ENABLE_SKYRIM_SE=1 ENABLE_SKYRIM_AE=1 HAS_SKYRIM_MULTI_TARGETING=1
        _ITERATOR_DEBUG_LEVEL=0)
    target_compile_features(CommonLibSSE INTERFACE cxx_std_23)
    target_compile_options(CommonLibSSE INTERFACE
        /Zc:preprocessor
        /wd4005 /wd4061 /wd4068 /wd4200 /wd4201 /wd4265 /wd4266 /wd4371
        /wd4514 /wd4582 /wd4583 /wd4623 /wd4625 /wd4626 /wd4710
        /wd4711 /wd4820 /wd4996 /wd5026 /wd5027 /wd5045 /wd5053 /wd5204 /wd5220)
    target_link_libraries(CommonLibSSE INTERFACE
        spdlog::spdlog Microsoft::DirectXTK
        advapi32.lib bcrypt.lib D3D11.lib d3dcompiler.lib dbghelp.lib DXGI.lib ole32.lib version.lib)
    file(SHA256 "${_ng_lib}" _ng_sha256)
    message(STATUS "CommonLib local archive: ${_ng_lib}")
    message(STATUS "CommonLib archive SHA256: ${_ng_sha256}")
    message(STATUS "CommonLib mode: LOCAL STATIC IMPORT (${CMAKE_BUILD_TYPE}, Release ABI)")
endmacro()
