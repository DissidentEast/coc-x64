# Changelog

## VS2026 port (from the true-original VS2013/v120 base)

Migrated the solution from Visual Studio 2013 (v120) to Visual Studio 2026
(v145, MSVC 14.52), Windows 10 SDK 10.0.26100.0, targeting Release|x64.

- Retargeted all 65 projects in/for `src/engine.sln` to `v145`; removed the
  unsupported `ForceConformanceInForLoopScope` property and fixed the
  for-loop-scope sites it used to mask.
- Replaced `$(DXSDK_DIR)` (June 2010 DirectX SDK, no longer required) with
  the SDK bundled in this repo: `sdk/include/dxsdk` headers and
  `sdk/libraries/{x86,x64}` import libs.
- Modernized removed STL: `<hash_map>`/`<typeinfo.h>` headers,
  `bind1st`/`bind2nd`/`binary_function`, `export` template methods, and the
  MSVC-only `std::uniform_real`/`std::uniform_int` aliases (use
  `uniform_real_distribution`/`uniform_int_distribution`).
- Fixed `/GL`+LTCG inline-emission link gaps (`FS_impl_anchor.cpp`,
  de-inlined single-TU inline definitions, missing `*_impl.h` includes) and
  incomplete-enum uses in luabind.
- Gave `libvorbis_static`/`libvorbisfile_static` unique intermediate
  directories on x64 — they previously shared `x64\Release\`, which raced
  under parallel Rebuild (`LNK1181`).

Verified: clean rebuild of `src/engine.sln` Release|x64 with VS2026
MSBuild succeeds with 0 errors (pre-existing warning noise from the
original sources remains). Outputs land in `_build\_game\bin_dbg\`
(`xrEngine.exe`, `xrGame.dll`, renderers, etc.) as before.
