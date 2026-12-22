/* The retail build's date stamp. Nothing reads it. It sits in .BINARY, the section mwld gives a raw file on its
 * command line, so the original was probably a file the build script wrote, not source. */
#include "BuildSettings.h"

#pragma section R ".BINARY"
#if VERSION >= VERSION_EU
__declspec(section ".BINARY") const char buildDate[] = "Ver.05/09/23-17:32:56";
#elif VERSION >= VERSION_US
__declspec(section ".BINARY") const char buildDate[] = "Ver.05/07/23-11:48:04";
#else
__declspec(section ".BINARY") const char buildDate[] = "Ver.05/06/22-22:33:07";
#endif
