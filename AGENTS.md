# AGENTS.md

## Repository workflow
- `master` is the clean upstream mirror. Never add fork-specific changes to it.
- `dev` is the OpenHashTabX development branch. Preserve old branches unless explicitly asked to archive or delete them.
- Keep upstream behavior and licensing intact. Avoid unrelated refactoring or branding changes.

## Custom features
- F: classic Explorer Hashes menu mnemonic.
- E: export using the selected checksum format.
- C: copy the complete checksum export, not just selected hashes.
- Preserve upstream Ctrl+C (selected hashes) and Esc behavior.
- Keep custom logic in `OpenHashTab/OpenHashTab/Custom/KeyboardShortcuts.{h,cpp}`.
- Minimal integration points: MainDialog.cpp, OpenHashTab.cpp and their CMakeLists.txt.
- Preserve edit/combo keyboard navigation, modifier handling and repeat suppression.
- See [CUSTOM_FEATURES.md](docs/CUSTOM_FEATURES.md) for regression checklist and historical commits.

## Build and validation
- Windows x64 CI: LLVM 23.1.3, NASM, CMake presets.
- Run `cmake --preset x64`, `cmake --build --preset x64`, and `ctest --test-dir build/x64 --output-on-failure`.
- Upload only `build/x64/bin/OpenHashTab64.dll` as the `OpenHashTab64` artifact.
- Keep regular CI x64-DLL-only. Installer workflow is manual-only and builds x86 + x64 with WiX; do not introduce ARM64 or automatic MSI builds. Preserve upstream build_all.ps1.
- DLL CI supports dev pushes and manual dispatch; MSI installer workflow is manual dispatch only. Check actual CI results; do not report untested changes as passing.
- Validate shortcuts manually in Windows Explorer and standalone mode; unit tests alone do not establish GUI correctness.

## Updating upstream
1. Identify the latest clean master SHA.
2. Integrate upstream into dev, retaining the custom module and minimal integration points.
3. Resolve conflicts against current upstream APIs rather than restoring obsolete implementations.
4. Preserve fork CI and documentation, run tests, inspect CI and record remaining manual checks.
5. Update README and maintenance notes when custom behavior changes.
