# X-Ray 1.6 — Call of Chernobyl, x64 / Visual Studio 2026 port

An x64 modernization of the [Open X-Ray](https://github.com/revolucas/xray-16)
Call of Chernobyl engine sources — the X-Ray Engine 1.6.02 originally developed
by GSC Game World for *S.T.A.L.K.E.R.: Call of Pripyat*, as adapted for the
*Call of Chernobyl* mod. This fork takes that codebase from its original
Visual Studio 2013 / Win32 roots to a current 64-bit toolchain and keeps it
buildable and warning-free.

## Current state

- **Visual Studio 2026** (toolset `v145`, MSVC 14.52), Windows 10 SDK
  `10.0.26100.0`, `Release|x64`
- **C++17** (`LanguageStandard stdcpp17`), with two documented transitional
  defines (`_HAS_AUTO_PTR_ETC=1`, `_ENFORCE_MATCHING_ALLOCATORS=0`)
- **LuaJIT 2.1 with GC64** (replaces the original LuaJIT 2.0.4), including an
  engine-side `math.mod` compatibility shim for legacy scripts
- **Warning-free**: clean-build verification reports **0 errors, 0 warnings**
  (from 19,225 warnings at the start of the VS2026 port)
- **Hardening enabled solution-wide** via `src/Common.props`: stack cookies
  (`/GS`), SDL checks (`/sdl`, except the legacy DXT tool), ASLR
  (`/DYNAMICBASE`) and NX (`/NXCOMPAT`)
- No legacy DirectX SDK required: the June 2010 SDK headers/libraries are
  bundled under `sdk/include/dxsdk` and `sdk/libraries/`

See [CHANGELOG.md](CHANGELOG.md) for the full port history, fixes, and the
few remaining by-design warning suppressions.

## Building

Requirements:

- Visual Studio 2026 with the "Desktop development with C++" workload
- Windows 10 SDK `10.0.26100.0`
- x64 platform

Steps:

1. Open `src/engine.sln` in Visual Studio 2026.
2. Select configuration **`Release`** and platform **`x64`**.
3. Build the solution.

Binaries land in `_build\_game\bin_dbg\` (`xrEngine.exe`, `xrGame.dll`,
the renderers, and support DLLs), as with the original codebase.
`lua51.dll` (LuaJIT 2.1) is produced in `src\3rd party\luajit-2\src\`.

To run against a Call of Chernobyl installation, copy the `.exe`/`.dll`
files from `_build\_game\bin_dbg\` plus `lua51.dll` into the game's `bin\`
folder and launch `xrEngine.exe` from the game root.

## Branches

- `coc-1.4-xray-64-noavx` — the active branch of this fork (default branch):
  the x64/VS2026 port of the true-original Open X-Ray CoC codebase.

## License and credits

Based on the Open X-Ray Call of Chernobyl edition; the original X-Ray Engine
is © GSC Game World. As with the upstream codebase, changes to this engine
are allowed for **non-commercial use only** — see [License.txt](License.txt)
for details.

Bugs and enhancement requests: please file an
[issue](https://github.com/DissidentEast/coc-x64/issues).
