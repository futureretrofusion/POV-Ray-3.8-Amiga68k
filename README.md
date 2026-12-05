# FRF POV-Ray 3.8 for AmigaOS 68k

An unofficial Future Retro Fusion port of the POV-Ray 3.8 development engine to native AmigaOS/m68k. This repository captures the v0.09 baseline, reported working by the Amiga tester on 5 December 2026. It is not an official POV-Team release.

## Features
- Native 68060 renderer; current baseline uses software floating point.
- Native GadTools/ASL frontend with 111 upstream INI keywords (some unavailable).
- Live scaled RTG window or dedicated RTG screen, with Picasso96 and CyberGraphX backends.
- Pause, resume and cancel requests through the renderer's actual session API.
- PNG, Targa, PPM, BMP and HDR options; JPEG, TIFF and OpenEXR not enabled.
- Standalone RTG test pattern utility.

## Source and build
Upstream: https://github.com/POV-Ray/povray/tree/60d46b4505fefd0a9e69f26b10b442864c337a60
The patches contain the actual changes relative to that exact revision; original upstream copyrights are retained. The config, GUI, RTG backend and build manifest are included. Obtain the pinned upstream tree and AmigaPorts GCC 16.2 RC27 with target PNG and zlib libraries. Run:
```
python3 build.py /path/to/pristine/povray /path/to/m68k-amigaos-g++
```
This produces a private engineering build; the clean-build recipe is not yet independently validated. See docs/baseline.txt for details.

## Distribution
Source code is AGPL-3.0-or-later. Upstream support files have their own licenses. The upstream configure script warns that disabling JPEG or TIFF results in a non-redistributable binary. Therefore this source release deliberately does not distribute the experimental executables. Restore codec support and verify distribution conditions before making a public binary release.

## Next steps
Hard-FPU 68060 build with matching ABI libraries, comparison renders and benchmarks; JPEG/TIFF support; more hardware testing. Do not claim hardware-FPU acceleration in v0.09.
