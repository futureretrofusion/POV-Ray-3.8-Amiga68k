# FRF POV-Ray 3.8 for AmigaOS 68k — v0.10 candidate

Experimental native 68060 hardware-FPU build of the POV-Ray 3.8 development engine, pinned to upstream commit 60d46b4505fefd0a9e69f26b10b442864c337a60. The tested v0.09 baseline remains on main and tagged v0.09.

- Full clean hard-FPU 68060 build, FPU-compatible toolchain runtime libraries.
- JPEG 9f input/output and LibTIFF 4.7.2 input; OpenEXR disabled.
- GadTools/ASL GUI, scaled live RTG preview, dedicated RTG screen, render controls.
- This candidate has compiled and linked, but has not yet been run on real Amiga hardware.

## Build
Obtain the exact pristine upstream checkout and AmigaPorts GCC 16.2 RC27. Build target JPEG and TIFF libraries as described in [docs/codecs.md](docs/codecs.md). Then run:

```sh
python3 build.py /path/to/pristine/povray /path/to/m68k-amigaos-g++ /path/to/codec-prefix
```

Read [docs/v0.10-audit.md](docs/v0.10-audit.md) for the compiler audit. The original code is AGPL-3.0-or-later; dependency notices are in their source archives. This branch is source-only pending hardware verification and complete public binary-distribution packaging.
