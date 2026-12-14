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
MSBuild succeeds with 0 errors. Outputs land in `_build\_game\bin_dbg\`
(`xrEngine.exe`, `xrGame.dll`, renderers, etc.) as before.

## Warning cleanup (per Microsoft Learn compiler-warning guidance)

Collected the full VS2026 MCP Error List (19,225 warnings, 0 errors) and
fixed warnings by category, verifying with clean MCP builds:

- Removed-STL/ABI: `C5037` out-of-line default args, `C4311`/`C4302`
  pointer truncation (`ispatial.h` now compares pointers directly),
  `C4996` POSIX renames (`_stricmp`, `_itoa`, ...) and secure CRT
  (`strcpy_s`/`strcat_s`/`sprintf_s`/`fopen_s`) in vorbis.
- Real bugs found by warnings: `C4477`/`C4473` `sscanf` missing `&`/size
  arguments, `C4463` 16 assigned to a 4-bit field (`dwStages` widened to
  5 bits), `C4172` returning a reference to a temporary in `player_hud`,
  `C4858` discarded `std::unique` result now erased, `m_States.empty()`
  no-op replaced with `clear()`.
- Alignment: classes under `#pragma pack(4/1)` holding 8-byte-aligned
  members (`C4315`) moved to pack(8); `C4002` from a template comma inside
  the `VERIFY` macro fixed with protective parens.
- Hiding (`C4456`–`C4459`): renamed shadowing locals/parameters in engine
  headers and script bindings (`_fbox`, backends, luabind, boost,
  monster-state `remove_links` params, `self`/`result` script helpers);
  `C4189` unused-initialized locals referenced via `(void)` where the only
  use was in `THROW`/`VERIFY` macros discarded in Release.
- `C4530`: the engine disables C++ exceptions in Release by design
  (`xrCore.h`); restored its intended suppression in `xrGame\StdAfx.h`
  instead of forcing `/EHsc`. `C4595`: documented targeted suppression in
  `xrMemory.h` — global `operator new` must stay inline per-module by
  design. `MSB4011` (duplicate `Common.props` import in NVTT), `LNK4006`
  (duplicate libjpeg memory manager), `C4081` (`#pragma once;`), `C4091`
  (stray `typedef`/`static`), `C4589`, `C4505`, `C4840`, `C4644`,
  `C4028`, `C4334`, `C5287`, `C4838` and first-party conversion warnings
  (`C4244`/`C4267`/`C4305`) fixed with explicit casts.

Result: **19,225 → 687 warnings, 0 build errors** (VS MCP Clean+Build,
Release|x64). Remaining, documented residuals: `C4709` (115 — luabind's
comma-operator scope idiom; fixing means restructuring every
`module(...)[...]` registration block), `C4456`/`C4458` (~490 emissions —
scattered hiding locals in physics/render/third-party C code), third-party
conversion casts (`C4244`/`C4267` in vorbis/OpenSSL), `C4789` (libjpeg
struct-size ABI mismatch in CxImage glue from `HAVE_BOOLEAN`), and a
handful of singletons (`C4018` in theora rate/mcenc, `C4366`, `C4324`).
