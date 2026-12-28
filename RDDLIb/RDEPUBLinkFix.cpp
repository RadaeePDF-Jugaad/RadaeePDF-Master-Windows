#include "pch.h"
/*
 * TEMPORARY link fix for the EPUB native library (lib/x64, lib/arm64 RDDCore.lib / RDDCored.lib).
 *
 * RDLexbor.obj (lexbor_fs_file_easy_read) calls an undeclared C function named "CreateFile".
 * In the UWP API partition windows.h does not map CreateFile to CreateFileW, so the call was
 * compiled as an implicit declaration and the symbol "CreateFile" is left unresolved, which breaks
 * the link of any application that uses the EPUB API.
 *
 * EPUB documents are read through the opened stream, not through lexbor's read-file-by-path helper,
 * so this stub only makes that helper fail cleanly: it returns INVALID_HANDLE_VALUE, which is -1
 * whether the caller reads the result as a 32 bit int (implicit declaration) or as a HANDLE.
 *
 * Remove this file once the native library is rebuilt with a declared file API (e.g. CreateFile2).
 */
#if defined(_M_X64) || defined(_M_ARM64)//only these libs contain EPUB (see RDEPUBStub.cpp).
#ifdef CreateFile
#undef CreateFile
#endif

extern "C" HANDLE CreateFile()
{
	SetLastError(ERROR_NOT_SUPPORTED);
	return INVALID_HANDLE_VALUE;
}
#endif
