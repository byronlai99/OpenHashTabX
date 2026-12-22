# OpenHashTabX custom features

Base: upstream master 2a445155e7262aa7f3f9f5998de91bfbdc6b1ce4 (2026-12-19).

F (Explorer classic context menu mnemonic), E (export) and C (copy exported checksums) are customized. Native Esc and Ctrl+C are unchanged.

Implementation: `OpenHashTab/OpenHashTab/Custom/KeyboardShortcuts.{h,cpp}`. Integration: one include and one call in MainDialog.cpp, one include and menu text call in OpenHashTab.cpp, and one CMake source entry. When updating upstream, retain the module and reapply these integration points.

Manual Windows regression checklist:
- F invokes Hash (F) in the classic Explorer context menu (subject to other menu mnemonic conflicts).
- E exports and C copies when the respective button is enabled.
- Holding E/C does not repeat actions; disabled buttons do not trigger actions.
- E/C remain normal typing in the hash edit and export combo; Ctrl+C and Esc retain upstream behavior.
- Check both standalone and Explorer property sheet, including closing during hashing.
- Build with fork CI, run full tests separately when needed, and verify the DLL and manual installer before release.

Historical sources: 7292fdc, c393649, 804fb9c. No historical crash dump or hashing changes are ported. Current branding and packaging changes are documented below.


## CI maintenance

See [CI maintenance notes](CI_MAINTENANCE.md) for the shared x64 build module, cache policy and packaging workflow.

## Current fork changes (3.20X-r1)

- `Custom/KeyboardShortcuts.cpp`: fixed classic Explorer label `Hash (&F)` across locales; native Esc and Ctrl+C retained.
- `OpenHashTab/OpenHashTab/MainDialog.cpp`: standalone window opens beside the cursor, preferring the left, falling back right, clamped to monitor work area; property sheet unaffected.
- `OpenHashTab/Core/Export.cpp`: shared export banner uses fixed `OpenHashTabX 3.20` and fork URL; UTC timestamp and format-specific comment prefix retained. `Core/Tests/TestExport.cpp` matches. Internal build version remains separate.
- Packaging: native x64 only, per-user MSI is the supported release default. See CI maintenance for release history and scope rules.

## Upstream update checklist

Sync upstream into a separate branch first. Preserve the custom module and integration points, cursor placement, export banner and tests, fork branding, x64 packaging and shared CI action. Review upstream installer upgrade codes and registration changes before merging. Run full tests and manually verify Explorer shortcuts, window placement, export formats and same-scope MSI upgrades. Merge into `dev` only after verification.
