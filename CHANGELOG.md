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
Release|x64).

### Hardening + C++17 (warning cleanup, final pass)

- `Common.props` now enables `/GS` (stack cookies), `/sdl`, ASLR
  (`/DYNAMICBASE`) and NX (`/NXCOMPAT`) solution-wide, and pins
  `LanguageStandard` to C++17 (`/Zc:__cplusplus`). Two transitional
  defines keep legacy code compiling under C++17: `_HAS_AUTO_PTR_ETC=1`
  (removed-in-C++17 `auto_ptr`/`binary_function` headers still in use by
  third-party code) and `_ENFORCE_MATCHING_ALLOCATORS=0` (the engine's
  by-design per-module global `operator new`/`delete`).
- `/sdl`-elevated diagnostics fixed in source: POSIX CRT renames
  (`_open`, `_unlink`, `_filelength`), `gethostbyname`/`inet_ntoa`
  replaced with `getaddrinfo` + manual IPv4 formatting in
  `xrNetServer\NET_Client.cpp`, `RtlGetVersion` declared manually with
  an `ntdll.lib` pragma in the blackbox crash-handler code.
  The one `/sdl` opt-out is the legacy `DXT` tool project
  (`SDLCheck=false` per-config), whose 2000s-era C code cannot satisfy
  the SDL checks; `/GS`/ASLR/NX still apply there.
- Remaining hiding warnings (`C4456`/`C4458`) fixed by renaming inner
  locals/parameters — including the OPC tri-box AXISTEST macro sites
  (renamed the outer `min`/`max` to `tri_min`/`tri_max` so the macros'
  own `min`/`max` no longer hide them) and the `SORT` macro temporary
  in `OPC_TriTriOverlap.h`.
- Startup crash found by launch-testing the hardened build:
  `xrstring.h`'s `#pragma pack(push,8)` (a `C4315` fix) grew
  `sizeof(str_value)` from 20 to 24, but `xrstring.cpp`'s allocation
  header constant stayed hardcoded at the old pack(4) size
  (`12 + sizeof(void*)`), so every docked string overflowed its pooled
  allocation by 4 bytes and corrupted allocator free lists during FS
  initialization. `HEADER` now equals `sizeof(str_value)`.
- In-game crash found by launch-testing: the `C4458` rename of the local
  `steering_torque` in `CarWheels.cpp` also rewrote its ini key string
  literal, so car physics failed with "Can't find variable
  _steering_torque in [car_definition]" when entering a level.
  A string-literal audit of the whole batch (old vs new literal sets
  per file) found exactly one other instance — the shader-disassembly
  dump folder `"disasm\\"` in the four renderers, debug-only and
  harmless. Both literals restored (identifier renames kept); the
  earlier `af8d8522` cleanup commit audits clean. Verified by loading
  the Agroprom autosave (`-load_last_save`): in-game, no FATAL.
- `C5033` (`register` storage class removed in C++17): keyword dropped
  in the LZO decompressors (`rt_lzo1x_c.ch`, `rt_lzo1x_d.ch`,
  `rt_lzo1x_d3.cpp`), `ximaint.cpp` and `math3d.cpp`.
- `C4709` (comma operator in luabind subscripts) eliminated properly:
  `luabind/detail/enum_maker.hpp` gained an
  `operator[](std::initializer_list<value>)` overload with identical
  registration semantics, and all 59 enum comma lists now use
  `enum_("name")[{ value(...), ... }]`; the one remaining
  `module(L,"level")` comma list in `level_script.cpp` was split into
  per-`def` statements (internal `#ifdef` blocks preserved). The old
  comma-operator `value_vector` form remains available in luabind for
  compatibility but is no longer used in-tree.
- Last conversion warnings (`C4244`/`C4267`/`C4018`) fixed at the call
  sites the compiler named via instantiation contexts: theora
  `rate.c` signed/unsigned clamps, `std::thread(TextureLoading, ...)`
  argument cast, `ammunition_groups` pair construction cast, vorbisfile
  float literal, OpenSSL `b_print.c` `%n` casts.

Final verified state: **0 warnings, 0 build errors** on a clean
VS MCP build of `src/engine.sln` (Release|x64), down from 19,225.
Targeted, documented suppressions that remain by design: `C4789`
(libjpeg struct-size ABI mismatch in the CxImage glue caused by
`HAVE_BOOLEAN`, suppressed only in `jcapimin.c`/`jdapimin.c`),
`C4324` around the TU-local `jpg_error_mgr` in `ximajpg.cpp`
(alignment padding before `jmp_buf`; the `jpeg_error_mgr` prefix
layout is unaffected), `C4595` in `xrMemory.h` and `C4530` in
`xrGame\StdAfx.h` (both described above).
