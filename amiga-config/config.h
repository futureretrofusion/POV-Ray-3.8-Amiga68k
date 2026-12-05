#pragma once
#include <stdarg.h>
#define HAVE_NAN 1
#define HAVE_STD_ISNAN 1
#define HAVE_INF 1
#define HAVE_STD_ISINF 1
#define BUILD_ARCH "m68k-amigaos"
#define COMPILER_VERSION "GCC 16.2"
#define COMPILER_VENDOR "GNU"
#define BUILT_FOR "AmigaOS 68060 hardware FPU"
#define PACKAGE "povray"
#define PACKAGE_NAME "POV-Ray"
#define VERSION_BASE "3.8"
#define BUILTIN_IO_RESTRICTIONS "enabled"
#define BUILTIN_XWIN_DISPLAY "none"
#define BUILTIN_IMG_FORMATS "PNG JPEG TIFF PPM TGA BMP HDR"
#define MISSING_IMG_FORMATS "OpenEXR"
#define CXXFLAGS "-m68060 -mhard-float -mtune=68060 -O2"
#define IO_RESTRICTIONS_DISABLED 0
#define HAVE_GETCWD 1
#define HAVE_TIME_H 1
#define HAVE_SYS_TIME_H 1
#define POVLIBDIR "PROGDIR:"
#define POVCONFDIR "PROGDIR:"
#define POVCONFDIR_BACKWARD "PROGDIR:"
