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

## Release handoff: 3.20X-r1 (2026-12-22)

Published release: https://github.com/byronlai99/OpenHashTabX/releases/tag/3.20X-r1

| Asset | Scope | Bytes | Build run |
| --- | --- | ---: | --- |
| OpenHashTabX_3.2.0_User_x64.msi | Current user (recommended) | 1598869 | 51021613794 |
| OpenHashTabX_3.2.0_Machine_x64.msi | All users (administrator) | 1598793 | 51017904410 |

Both assets verified present on the release. Machine build commit `978f8a709531e24881a133a5bc95136bf1b63e86`; User build commit `67dff6cb4bbada6fb852bd94b98e27f4531a1edf`. User installer completed successfully in 79 seconds elapsed run time. CI 51020145433 succeeded at the User commit. The release tag is retained; the User asset was built from a later packaging-only revision. Do not assume both assets were built from the tag itself.

Future releases: use manual User x64 installer only unless Machine is explicitly requested. Preserve per-user upgrade code `23575320-6571-41ae-b38a-e43a773f645a` and machine upgrade code `c0e09c23-c511-4ac2-885c-fed34f0dc35f`. Upgrade within the same scope; uninstall before switching scope. No x86 or ARM64 release packages. Successful build does not establish real Windows upgrade testing.

Download the verified User installer artifact and upload its MSI to the intended release using `gh run download` and `gh release upload`. Automatic CI artifacts contain only the DLL, not MSI. Never rename a Machine binary to User or vice versa. Keep existing release assets unless replacement is explicitly requested.
