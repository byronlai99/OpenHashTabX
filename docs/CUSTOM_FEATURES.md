# OpenHashTabX custom features

Base: upstream master 2a445155e7262aa7f3f9f5998de91bfbdc6b1ce4 (2026-12-19).

Only F (Explorer classic context menu mnemonic), E (export) and C (copy exported checksums) are customized. Native Esc and Ctrl+C are unchanged.

Implementation: `OpenHashTab/OpenHashTab/Custom/KeyboardShortcuts.{h,cpp}`. Integration: one include and one call in MainDialog.cpp, one include and menu text call in OpenHashTab.cpp, and one CMake source entry. When updating upstream, retain the module and reapply these integration points.

Manual Windows regression checklist:
- F invokes Hashes in the classic Explorer context menu (subject to other menu mnemonic conflicts).
- E exports and C copies when the respective button is enabled.
- Holding E/C does not repeat actions; disabled buttons do not trigger actions.
- E/C remain normal typing in the hash edit and export combo; Ctrl+C and Esc retain upstream behavior.
- Check both standalone and Explorer property sheet, including closing during hashing.
- Build with upstream CI and verify the DLL before release.

Historical sources: 7292fdc, c393649, 804fb9c. No old build, crash dump, branding or hashing changes are ported.


## CI maintenance

See [CI maintenance notes](CI_MAINTENANCE.md) for the shared x64 build module, cache policy and packaging workflow.
