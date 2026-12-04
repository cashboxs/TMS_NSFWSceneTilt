# Third-party notices

Third-party material retains its original copyright, licenses and additional permissions. Original project material is subject to [COPYRIGHT.md](COPYRIGHT.md) and [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md).

## CommonLibSSE-NG

- 12.1.0, statically linked; GPL-3.0-or-later with upstream additional permissions.
- Source: https://github.com/alandtse/CommonLibSSE-NG/tree/8ffc2b74af015f837de53cc02b0cb470a15678e4
- Notices: [GPL](sdk/licenses/CommonLibSSE-NG/COPYING.txt), [exceptions](sdk/licenses/CommonLibSSE-NG/EXCEPTIONS.md), [hde64](sdk/licenses/CommonLibSSE-NG/LICENSE-hde64.txt), [historical MIT](sdk/licenses/CommonLibSSE-NG/LICENSE-MIT.txt). The historical MIT notice does not license the entire current library.

## Dependencies and corresponding source

- [sdk/DEPENDENCIES.json](sdk/DEPENDENCIES.json): pinned source locations, versions, port revisions, hashes and license paths (relative to `sdk/`).
- `sdk/licenses/`: third-party license texts and notices.
- `sdk/build-scripts/`: exported build inputs, port recipes, patches and triplets.
- [BUILD.md](BUILD.md) and [vcpkg.json](vcpkg.json): project build and dependency configuration.

The records describe the observed SDK and consumer configuration, not independently verified original static-library production inputs. Full upstream source trees are not bundled. Matching corresponding source, actual modifications and necessary build scripts must remain available for each distributed binary under applicable licenses.

## External framework interfaces

- `src/SKSEMenuFramework.h`: supplied consumer header for [SKSE Menu Framework](https://github.com/QTR-Modding/SKSE-Menu-Framework-3), updated to the supplied consumer header, retained byte-for-byte. The exact original header revision and applicable consumer-header license notice must be confirmed against its distribution before public release; this file is not relicensed by the TMS terms.
- `src/OStimLegacyThreadAPI.h`: existing ABI declarations referencing [OStim Size Difference Manager](https://github.com/shonkthingy/OStim-Size-Difference-Manager/blob/master/skse/src/OStimAPI/OStimInterface.h) and OStim public interfaces; retained byte-for-byte. Original third-party rights and notices remain applicable. Confirm provenance and applicable license before public distribution.
