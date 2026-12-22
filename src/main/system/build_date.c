/* The retail build's date stamp. Nothing reads it. It sits in .BINARY, the section mwld gives a raw file on its
 * command line, so the original was probably a file the build script wrote, not source. */
#pragma section R ".BINARY"
__declspec(section ".BINARY") const char buildDate[] = "Ver.05/07/23-11:48:04";
