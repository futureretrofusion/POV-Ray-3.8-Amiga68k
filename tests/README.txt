Amiga comparison, run from installation drawer:
Protect POVRay.68k +e
Protect POVRay-v0.09.68k +e
Protect bench/FPU-Test +e
bench/FPU-Test
Execute bench/codec-test.run
Execute bench/run-soft.run
Execute bench/run-fpu.run
Repeat each 3 times on each target, alternating order. Record parse, trace,
total wall times from logs in RESULTS.csv; retain outputs and logs separately
per hardware and run. Compare PNGs visually or using a pixel-difference tool.
Do not require exact byte equality: FPU rounding can differ from soft float.
All settings identical. 1 thread, no display, no AA, no jitter. Benchmark
scene at 128x128 is deliberately reduced from official 512x512 workload.
The physical 68060 needs functioning FPU and 68060 support library installed.
For PiStorm/Emu68 record Pi model, Emu68 release and CPU clock.
Test JPEG read/write and TIFF read; TIFF output not supported by POV-Ray.
No hardware timings yet: target SSH unreachable.
