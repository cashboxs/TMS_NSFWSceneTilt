# Build

Windows x64; MSVC 19.51.36256; Windows SDK 10.0.26100.0; CMake 3.24+; Ninja; C++23. Both Debug and Release use `/MD` and `_ITERATOR_DEBUG_LEVEL=0`.

Set `TMS_MODERN_ROOT` to the existing SDK root. Required paths relative to that root:

```text
SDK/vcpkg-modern/scripts/buildsystems/vcpkg.cmake
SDK/CommonLibSSE-NG/8ffc2b74/
SDK/CommonLibSSE-NG/prebuilt/8ffc2b74/se-ae-x64-release-md/CommonLibSSE.lib
Dependencies/modern-v12.1.0/probe-release/vcpkg_installed/
Cache/{temp,downloads,registries,binary}/
```

The presets use the SDK-local vcpkg, target `x64-windows-static-md`, host `x64-windows`, and existing installed dependencies (manifest install OFF).

```powershell
cmake --preset release
cmake --build --preset release
```

Output: `build/release/TMS_NSFWSceneTilt.dll`. The `debug` preset uses the same Release ABI.

## CommonLibSSE-NG source build

Use [CommonLibSSE-NG 12.1.0](https://github.com/alandtse/CommonLibSSE-NG/tree/8ffc2b74af015f837de53cc02b0cb470a15678e4) and matching dependencies. Reference configuration (not an original production log):

```powershell
$root = $env:TMS_MODERN_ROOT
$ng = "$root/SDK/CommonLibSSE-NG/8ffc2b74"
$deps = "$root/Dependencies/modern-v12.1.0/probe-release/vcpkg_installed"
cmake -S $ng -B "$root/Dependencies/modern-v12.1.0/ng-source-build" -G Ninja `
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=cl.exe `
  -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreadedDLL `
  -DCMAKE_TOOLCHAIN_FILE="$root/SDK/vcpkg-modern/scripts/buildsystems/vcpkg.cmake" `
  -DVCPKG_TARGET_TRIPLET=x64-windows-static-md -DVCPKG_HOST_TRIPLET=x64-windows `
  -DVCPKG_INSTALLED_DIR=$deps -DVCPKG_MANIFEST_INSTALL=OFF `
  -DENABLE_SKYRIM_SE=ON -DENABLE_SKYRIM_AE=ON -DENABLE_SKYRIM_VR=OFF `
  -DBUILD_TESTS=OFF -DSKSE_SUPPORT_XBYAK=OFF -DSKSE_SUPPORT_PATCH_SAFETY=OFF `
  -DREX_OPTION_INI=OFF -DREX_OPTION_JSON=OFF -DREX_OPTION_TOML=OFF `
  -DCOMMONLIB_PREBUILT=OFF -DCOMMONLIB_ENABLE_IPO=OFF
cmake --build "$root/Dependencies/modern-v12.1.0/ng-source-build" --target CommonLibSSE
```

Place the resulting ABI-compatible archive at the prebuilt path above. See [sdk/DEPENDENCIES.json](sdk/DEPENDENCIES.json) for pinned dependency sources, revisions and hashes; `sdk/build-scripts/` contains exported recipes, configurations and patches. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for licenses and source information.
