# OpenHashTabX CI maintenance

Default development branch: `dev`.

## Workflows

- `.github/workflows/ci.yml`: push, PR and manual DLL-only build; target OpenHashTab; no test execution or MSI.
- `.github/workflows/installer.yml`: manual per-user x64 MSI (`InstallerScope=perUser`); builds only OpenHashTab and StandaloneStub; test executables are neither built nor run.
- `.github/actions/prepare-x64/action.yml`: shared LLVM 23.1.3, NASM, SCCache, dependency cache and CMake configure.
- Both workflows use OHT_DEBUG_SYMBOLS=OFF, retain full LTO and CFG, and use four LLD LTO jobs for the shared library.
- Setup/Package.wxs retains both upstream scope definitions; the supported workflow selects per-user only, preserving the existing user upgrade code. It packages the native x64 DLL and standalone launcher only. No x86 COM registration. Upstream architecture presets remain in source.

## Cache policy

LLVM cache key llvm-windows-x64-23.1.3-v4; cached bin/lib/include/share, excluding bin PDBs. Dependency cache v2 keys hash Git-tracked CMake configuration blob IDs; cached FetchContent source directories include BoringSSL, BLAKE3, XKCP, xxHash, phnt and GoogleTest. SCCache uses GitHub Actions remote storage. WiX 7 tools and extensions use a shared cache key.

Scheduled CI runs at 02:17 UTC on days 1, 6, 11, 16, 21, 26 and 31 of each month on the default branch. These are keepalive runs, not forced cache replacement; intervals are at most six days. They prepare WiX but do not upload DLLs or generate MSI. GitHub may delay or disable scheduled runs.

## Manual commands

```powershell
gh workflow run installer.yml --repo byronlai99/OpenHashTabX --ref dev
gh workflow run ci.yml --repo byronlai99/OpenHashTabX --ref dev
```

Full tests locally: configure x64, build default targets, then run `ctest --test-dir build/x64 --output-on-failure --parallel 4`. Test sources remain intact.

## Verification

Check CI logs for SCCache hits/misses, cache restore/save durations and actual DLL output. Verify manual MSI validation and installation after changes. Cache performance and cross-workflow reuse require successful runs; do not treat configured caching as measured speedup.

## Incremental snapshot experiment

Exact-commit Ninja build snapshots include static libraries, ISA bitcode/objects and Ninja state. Keys include runner image, workspace paths, tool versions, debug-symbol mode and commit SHA. No cross-commit fallback is enabled: tracked input timestamps are restored only for exact-commit snapshots after verifying the tracked working tree. Source caches remain separate. LLVM v4 omits additional standalone analysis and debugging utilities while retaining compiler drivers, runtime DLLs, headers and libraries. Markdown and docs-only changes skip push/PR CI. Measure restore/save overhead before expanding this experiment.

## Measured baseline

CI 50980083856: 124 s, 398/398 SCCache hits. CI 51013401031: 99 s, 143/143 hits, 159 Ninja steps, LLVM v3 960 MiB, Ninja v1 91 MiB. Installer 51014301909: 207 s, successful. Ninja v2 and LLVM v4 require fresh verification.
