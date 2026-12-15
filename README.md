# X-Ray 1.6 — Call of Chernobyl, x64 / Visual Studio 2026 port

![Visual Studio 2026](https://img.shields.io/badge/Visual_Studio-2026_(v145)-5C2D91)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)
![Platform](https://img.shields.io/badge/platform-Windows_x64-0078D6)
![Warnings](https://img.shields.io/badge/build-0_warnings-brightgreen)

This repository contains a modernized fork of the **Open X-Ray Call of
Chernobyl** engine sources — the X-Ray Engine 1.6.02 originally developed by
**GSC Game World** for *S.T.A.L.K.E.R.: Call of Pripyat*, in the adapted form
used by the *Call of Chernobyl* mod.

The original codebase targeted Visual Studio 2013 (v120) and Win32. This fork
brings it to a current **64-bit** toolchain — Visual Studio 2026, C++17,
LuaJIT 2.1 with GC64 — cleans up the entire compiler-warning backlog down to
zero, and enables modern executable hardening (stack cookies, ASLR, NX, SDL
checks) across the solution. Development happens on the
`coc-1.4-xray-64-noavx` branch, based on the true-original Open X-Ray CoC
sources.

As with the upstream codebase, modifications to this engine are allowed for
**non-commercial use only** — see [License.txt](License.txt) for details.
The full port history, including every significant fix and the few remaining
by-design suppressions, is documented in [CHANGELOG.md](CHANGELOG.md).

## Highlights

| Area | State |
| --- | --- |
| Toolchain | Visual Studio 2026 (`v145`, MSVC 14.52), Windows 10 SDK `10.0.26100.0` |
| Target | `Release\|x64` (all 65 projects in `src/engine.sln`) |
| Language | C++17, pinned in `src/Common.props` (`/Zc:__cplusplus`) |
| Lua | **LuaJIT 2.1 (GC64)** in `src/3rd party/luajit-2`, replacing 2.0.4 |
| Warnings | **0 errors, 0 warnings** on a clean build (started at 19,225) |
| Hardening | `/GS`, `/sdl`, ASLR (`/DYNAMICBASE`), NX (`/NXCOMPAT`) solution-wide |
| DirectX | No legacy DXSDK install needed — headers/libs bundled under `sdk/` |

Notable porting work behind those numbers:

- Removed-STL surface modernized (`<hash_map>`, `bind1st`/`bind2nd`,
  `binary_function`, `export` templates, MSVC-only distribution aliases),
  plus `/GL`+LTCG inline-emission link fixes across the solution.
- The June 2010 DirectX SDK (`$(DXSDK_DIR)`) replaced with the copy bundled
  in `sdk/include/dxsdk` and `sdk/libraries/{x86,x64}`.
- `libvorbis_static` / `libvorbisfile_static` given unique intermediate
  directories — they previously shared `x64\Release\` and raced under
  parallel builds (`LNK1181`).
- Real bugs surfaced and fixed via warnings along the way (missing `sscanf`
  arguments, a 4-bit bitfield assigned the value 16, a returned reference to
  a temporary, a discarded `std::unique` result, and a string-header size
  constant that had to track `sizeof(str_value)` after a packing change).

## Requirements

To build:

- Windows 10/11 x64
- Visual Studio 2026 with the **Desktop development with C++** workload
- Windows 10 SDK `10.0.26100.0`

To run, you additionally need a **Call of Chernobyl** installation (this
repository contains engine sources, not game data).

## Building

1. Open [`src/engine.sln`](src/engine.sln) in Visual Studio 2026.
2. Select configuration **`Release`** and platform **`x64`**.
3. Build the solution (Build → Build Solution).

Built binaries are written to `_build\_game\bin_dbg\`:

| Output | Notes |
| --- | --- |
| `xrEngine.exe` | Engine executable |
| `xrGame.dll` | Game logic |
| `xrCore.dll`, `xrPhysics.dll`, `xrCDB.dll`, … | Engine subsystems |
| `xrRender_R1.dll` … `xrRender_R4.dll` | Renderer backends |
| `lua51.dll` | LuaJIT 2.1 — built separately, see below |

One output lives outside `_build`: LuaJIT builds `lua51.dll` into
`src\3rd party\luajit-2\src\`. Copy it together with the other binaries.

### Installing / updating a game installation

Deploy the **full binary set** every time — mixing files from different
builds can produce subtle crashes. The safe update procedure is: back up
the current `bin\`, remove the files this build provides, then copy the
fresh set in.

The build provides these 24 files:

`xrEngine.exe`, `xrGame.dll`, `xrCore.dll`, `xrAPI.dll`, `xrCDB.dll`,
`xrCPU_Pipe.dll`, `xrD3D9-Null.dll`, `xrGameSpy.dll`, `xrNetServer.dll`,
`xrParticles.dll`, `xrPhysics.dll`, `xrRender_R1.dll`, `xrRender_R2.dll`,
`xrRender_R3.dll`, `xrRender_R4.dll`, `xrSound.dll`, `xrXMLParser.dll`,
`crypto.dll`, `DXT.dll`, `lua_extensions.dll`,
`luabind.beta7-devel.rc4.dll`, `ode.dll`, `OpenAL32.dll`, and `lua51.dll`
(from `src\3rd party\luajit-2\src\`).

Anything else in `bin\` is **not** produced by this build — leave it alone.
In particular, `eax.dll`, `soft_oal.dll` and `wrap_oal.dll` (OpenAL
provider libraries from the original installation) must stay where they
are; deleting them can break sound output.

From the repository root in PowerShell:

```powershell
# 1. Point $bin at your game's bin folder and back it up
$bin = "C:\Games\S.T.A.L.K.E.R. - Call of Chernobyl\bin"
Copy-Item $bin "F:\Games\CoC_bin_backup_$(Get-Date -Format yyyyMMdd_HHmm)" -Recurse

# 2. Remove the files this build provides (stale copies, wrong-arch lua51.dll, etc.)
$ours = @(
  'xrEngine.exe','xrGame.dll','xrCore.dll','xrAPI.dll','xrCDB.dll','xrCPU_Pipe.dll',
  'xrD3D9-Null.dll','xrGameSpy.dll','xrNetServer.dll','xrParticles.dll','xrPhysics.dll',
  'xrRender_R1.dll','xrRender_R2.dll','xrRender_R3.dll','xrRender_R4.dll',
  'xrSound.dll','xrXMLParser.dll','crypto.dll','DXT.dll',
  'lua_extensions.dll','luabind.beta7-devel.rc4.dll','ode.dll','OpenAL32.dll','lua51.dll'
)
$ours | ForEach-Object { Remove-Item "$bin\$_" -Force -ErrorAction SilentlyContinue }

# 3. Copy the fresh build in
Copy-Item _build\_game\bin_dbg\*.exe, _build\_game\bin_dbg\*.dll $bin
Copy-Item "src\3rd party\luajit-2\src\lua51.dll" $bin

# 4. Launch from the game root
Start-Process "$bin\xrEngine.exe" -WorkingDirectory (Split-Path $bin)
```

If the engine still crashes on launch after a clean deploy, check that
`bin\lua51.dll` really is the x64 build from this repository (a leftover
32-bit `lua51.dll` from another installation is the classic cause) and
that no files from the list above remain from an older build.

## Repository layout

| Path | Contents |
| --- | --- |
| `src/` | Engine projects: `xrCore`, `xrEngine`, `xrGame`, `xrPhysics`, `xrCDB`, renderers (`Layers/xrRenderPC_R1`–`R4`), `xrServerEntities`, `xrSound`, `xrNetServer`, plus editor/utility tools |
| `src/3rd party/` | Bundled third-party code: LuaJIT 2.1, luabind, OpenSSL (crypto), CxImage, NVTT, ODE, OpenAL, GameSpy SDK remnants |
| `sdk/` | Bundled DirectX SDK headers/libraries and editor components |
| `res/` | Bundled resources (scripts and configs) |
| `doc/`, `Diagrams/` | Upstream design documentation |
| `_build/` | Generated build output (not tracked) |

## LuaJIT 2.1 notes

The engine uses LuaJIT 2.1 built with GC64 (`ffi.abi('gc64') == true`), which
removes the old low-2GB heap constraints of the 32-bit era allocator. Two
compatibility details worth knowing:

- `src/xrServerEntities/script_storage.cpp` installs a small `math.mod`
  shim so legacy scripts written against Lua 5.1 semantics keep working.
- Watch out for a stale 32-bit `lua51.dll` left over from a previous
  installation in the game's `bin\` — it will fail to load in the x64 engine.
  Always deploy the `lua51.dll` built from `src/3rd party/luajit-2`.

## Hardening and language-level choices

`src/Common.props` is the single place where solution-wide compiler/linker
flags live:

- `/GS` (buffer security checks), `/sdl` (additional security checks — the
  legacy DXT tool opts out per-configuration), `/DYNAMICBASE` (ASLR) and
  `/NXCOMPAT` (DEP) are enabled everywhere.
- C++17 is pinned, with two documented transitional defines:
  `_HAS_AUTO_PTR_ETC=1` keeps removed-in-C++17 headers (`auto_ptr`,
  `binary_function`) available to legacy third-party code, and
  `_ENFORCE_MATCHING_ALLOCATORS=0` permits the engine's by-design per-module
  global `operator new`/`delete` definitions.
- A handful of narrowly scoped warning suppressions remain by design
  (libjpeg ABI mismatch in the CxImage glue, the TU-local `jmp_buf` struct
  in `ximajpg.cpp`, `C4595` in `xrMemory.h`, `C4530` in `xrGame/StdAfx.h`).
  Each is commented at its site and listed in [CHANGELOG.md](CHANGELOG.md).

## Troubleshooting

- **Error List shows stale warnings.** Totals are only authoritative after a
  Clean + Build. Filter the VS Error List by *Build* (not IntelliSense)
  source.
- **Engine exits immediately on launch.** Make sure the whole binary set in
  `bin\` comes from this build — in particular `lua51.dll` (see above) — and
  that `xrEngine.exe` is started from the game root directory.
- **Link errors mentioning `LNK1181` for vorbis libraries.** Rebuild with
  the current projects; the parallel-build race that caused this was fixed
  by giving the two vorbis projects separate intermediate directories.
- **Running on a different machine.** The binaries use the dynamic MSVC
  runtime; ensure a current Microsoft Visual C++ Redistributable is
  installed.

## Credits and license

Based on the Open X-Ray Call of Chernobyl edition of the X-Ray Engine.
Original engine © GSC Game World (*S.T.A.L.K.E.R.* series). Third-party
components retain their upstream licenses (see `src/3rd party/`).

As stated above, changes to this engine are for **non-commercial use only** —
see [License.txt](License.txt).

## Contributing

Bug reports and enhancement requests are welcome via
[issues](https://github.com/DissidentEast/coc-x64/issues). Please include
your launch parameters, the tail of `appdata\logs\xray_gamer.log`, and
whether the build is a clean `Release|x64` build from this branch.
