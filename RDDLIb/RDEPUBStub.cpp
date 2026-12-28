#include "pch.h"
/*
 * TEMPORARY EPUB stubs for platforms whose native library has no EPUB support yet.
 *
 * Only lib/x64 and lib/arm64 RDDCore(d).lib export the EPUB_* functions declared in UWPEPUB.h;
 * lib/win32 and lib/arm were not rebuilt with EPUB. On those platforms these stubs keep RDDLib
 * linking: opening an EPUB document fails (EPUBDoc.Open returns err_open), so the application
 * reports the file as unsupported and every other EPUB call is never reached.
 *
 * Remove this file once lib/win32 and lib/arm are rebuilt with EPUB support.
 */
#if !defined(_M_X64) && !defined(_M_ARM64)
#include "UWPEPUB.h"

EPUB_DOC EPUB_Document_open(IRandomAccessStream^ rstream, String^ password, float pagew, float pageh) { return NULL; }
EPUB_DOC EPUB_Document_openPath(String^ path, String^ password, float pagew, float pageh) { return NULL; }
EPUB_NAV EPUB_Document_getRootNav(EPUB_DOC doc) { return NULL; }
int EPUB_Document_getNavPage(EPUB_DOC doc, EPUB_NAV nav) { return -1; }
int EPUB_Document_getPageCount(EPUB_DOC doc) { return 0; }
EPUB_PAGE EPUB_Document_getPage(EPUB_DOC doc, int pageno) { return NULL; }
void EPUB_Document_close(EPUB_DOC doc) {}
bool EPUB_Document_exportPDF(EPUB_DOC doc, PDF_DOC pdfdoc) { return false; }
EPUB_NAV EPUB_Navigate_getNext(EPUB_NAV nav) { return NULL; }
EPUB_NAV EPUB_Navigate_getChild(EPUB_NAV nav) { return NULL; }
String^ EPUB_Navigate_getLabel(EPUB_NAV nav) { return nullptr; }
bool EPUB_Page_render(EPUB_PAGE page, PDF_DIB dib, float scale, int orgx, int orgy) { return false; }
void EPUB_Page_close(EPUB_PAGE page) {}
void EPUB_Page_objsStart(EPUB_PAGE page) {}
int EPUB_Page_objsGetCharCount(EPUB_PAGE page) { return 0; }
int EPUB_Page_objsGetCharUnicode(EPUB_PAGE page, int idx) { return 0; }
void EPUB_Page_objsGetCharRect(EPUB_PAGE page, int idx, PDF_RECT* ret) { if (ret) memset(ret, 0, sizeof(PDF_RECT)); }
int EPUB_Page_objsGetCharIndex(EPUB_PAGE page, PDF_POINT pt) { return -1; }
String^ EPUB_Page_objsGetString(EPUB_PAGE page, int from, int to) { return nullptr; }
int EPUB_Page_objsAlignWord(EPUB_PAGE page, int from, int dir) { return from; }
EPUB_FINDER EPUB_Page_findOpen(EPUB_PAGE page, String^ str, bool match_case, bool whole_word) { return NULL; }
EPUB_FINDER EPUB_Page_findOpen2(EPUB_PAGE page, String^ str, bool match_case, bool whole_word, bool skip_blanks) { return NULL; }
int EPUB_Page_findGetCount(EPUB_FINDER finder) { return 0; }
int EPUB_Page_findGetFirstChar(EPUB_FINDER finder, int index) { return -1; }
int EPUB_Page_findGetEndChar(EPUB_FINDER finder, int index) { return -1; }
void EPUB_Page_findClose(EPUB_FINDER finder) {}
#endif
