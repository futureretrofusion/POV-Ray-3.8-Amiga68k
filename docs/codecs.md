# Hardware FPU codec dependencies
The Studio build used IJG JPEG 9f and LibTIFF 4.7.2. Download original sources:
- https://www.ijg.org/files/jpegsrc.v9f.tar.gz
  SHA-256 04705c110cb2469caa79fb71fba3d7bf834914706e9641a4589485c1f832565b
- https://download.osgeo.org/libtiff/tiff-4.7.2.tar.gz
  SHA-256 672bd7d10aee4606171afb864f3570b83340f6a33e2c186dc0512f7145ffdf6a

Set PATH to AmigaPorts GCC 16.2 RC27 toolchain bin; define PREFIX as an absolute local directory.
Use a clean extraction of each archive. Set CC=m68k-amigaos-gcc, CXX=m68k-amigaos-g++, AR=m68k-amigaos-ar, RANLIB=m68k-amigaos-ranlib. Set CFLAGS and CXXFLAGS to -m68060 -mhard-float -mtune=68060 -O2 and LDFLAGS to -m68060 -mhard-float.

JPEG configure:
```sh
./configure --host=m68k-amigaos --build=x86_64-linux-gnu --disable-shared --enable-static --prefix="$PREFIX"
make -j4 libjpeg.la
make install-libLTLIBRARIES install-includeHEADERS
cp jconfig.h "$PREFIX/include/"
```
TIFF configure (also export CPPFLAGS="-I$PREFIX/include", LDFLAGS="-m68060 -mhard-float -L$PREFIX/lib", PKG_CONFIG_LIBDIR="$PREFIX/lib/pkgconfig"):
```sh
./configure --host=m68k-amigaos --build=x86_64-linux-gnu --disable-shared --enable-static --disable-cxx --disable-tools --disable-tests --disable-contrib --disable-docs --disable-webp --disable-zstd --disable-lzma --disable-lerc --disable-jbig --disable-libdeflate --disable-mdi --prefix="$PREFIX"
make -C libtiff -j4
make -C libtiff install
```
Both built successfully on Studio; runtime codec verification remains pending. TIFF uses the original POV-Ray read-only implementation. OpenEXR remains disabled. Include original JPEG and TIFF license notices when distributing. This recipe has not been independently rerun from a fresh Git checkout.
