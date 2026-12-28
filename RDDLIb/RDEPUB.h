#pragma once
#include "UWPEPUB.h"
#include "RDCom.h"
#include "RDPDF.h"

using namespace RDDLib::comm;

namespace RDDLib
{
	namespace epub
	{
		ref class EPUBPage;
		ref class EPUBDoc;
		public ref class EPUBFinder sealed
		{
		public:
			/// <summary>
			/// Get find count in current page.
			/// </summary>
			/// <returns>Count or 0 if no found.</returns>
			int GetCount()
			{
				return EPUB_Page_findGetCount(m_finder);
			}
			/// <summary>
			/// Get first char index.
			/// </summary>
			/// <param name="index">0 based index value. range:[0, FindGetCount()-1]</param>
			/// <returns>The first char index of texts, see: ObjsGetString. range:[0, ObjsGetCharCount()-1]</returns>
			int GetFirstChar(int index)
			{
				return EPUB_Page_findGetFirstChar(m_finder, index);
			}
			/// <summary>
			/// Get last char index.
			/// </summary>
			/// <param name="index">0 based index value. range:[0, FindGetCount()-1]</param>
			/// <returns>The last char index of texts, see: ObjsGetString. range:[0, ObjsGetCharCount()-1]</returns>
			int GetLastChar(int index)
			{
				return EPUB_Page_findGetEndChar(m_finder, index);
			}
		private:
			EPUBFinder()
			{
				m_finder = 0;
			}
			~EPUBFinder()
			{
				EPUB_Page_findClose(m_finder);
			}
			friend EPUBPage;
			EPUB_FINDER m_finder;
		};
		public ref class EPUBPage sealed
		{
		public:
			/// <summary>
			/// Render page to RDDIB object. this function returned for cancelled or finished.
			/// Before render, RenderPrepare() method must be invoked.
			/// </summary>
			/// <param name="dib">RDDIB object to render to</param>
			/// <param name="scale">Scale size which will be applied for rendering</param>
			/// <param name="orgx">Original x coordinate to start rendering</param>
			/// <param name="orgy">Original y coordinate to start rendering</param>
			/// <param name="quality">Render quality. Available values:
			/// 0: poor quality
			/// 1: normal quality
			/// 2: best quality</param>
			/// <returns>True if successed, otherwise false</returns>
			Boolean Render(RDDIB^ dib, float scale, int orgx, int orgy)
			{
				return EPUB_Page_render(m_page, dib->m_dib, scale, orgx, orgy);
			}
			/**
			 * get text objects to memory.<br/>
			 * a standard license is required for this method
			 */
			void ObjsStart()
			{
				EPUB_Page_objsStart(m_page);
			}
			/**
			 * get chars count in this page. this can be invoked after ObjsStart<br/>
			 * a standard license is required for this method
			 * @return count or 0 if ObjsStart not invoked.
			 */
			int ObjsGetCharCount()
			{
				return EPUB_Page_objsGetCharCount(m_page);
			}
			/**
			 * get char's box in PDF coordinate system, this can be invoked after ObjsStart
			 * @param index 0 based unicode index.
			 * @param vals return 4 elements for PDF rectangle.
			 */
			RDRect ObjsGetCharRect(int index)
			{
				RDRect rect;
				EPUB_Page_objsGetCharRect(m_page, index, (PDF_RECT*)&rect);
				return rect;
			}
			/**
			 * get char index nearest to point
			 * @param pt point as [x,y] in PDF coordinate.
			 * @return char index or -1 failed.
			 */
			int ObjsGetCharIndex(float x, float y)
			{
				PDF_POINT pt;
				pt.x = x;
				pt.y = y;
				return EPUB_Page_objsGetCharIndex(m_page, pt);
			}
			/**
			 * get index aligned by word. this can be invoked after ObjsStart
			 * @param from 0 based unicode index.
			 * @param dir if dir < 0,  get start index of the word. otherwise get last index of the word.
			 * @return new index value.
			 */
			int ObjsAlignWord(int index, int dir)
			{
				return EPUB_Page_objsAlignWord(m_page, index, dir);
			}
			/**
			 * get string from range. this can be invoked after ObjsStart
			 * @param from 0 based unicode index.
			 * @param to 0 based unicode index.
			 * @return string or null.
			 */
			String^ ObjsGetString(int from, int to)
			{
				return EPUB_Page_objsGetString(m_page, from, to);
			}
			/**
			 * create a find session. this can be invoked after ObjsStart
			 * @param str key string to find.
			 * @param match_case match case?
			 * @param whole_word match whole word?
			 * @return handle of find session, or 0 if no found.
			 */
			EPUBFinder^ GetFinder(String^ key, Boolean match_case, Boolean whole_word)
			{
				EPUB_FINDER find = EPUB_Page_findOpen(m_page, key, match_case, whole_word);
				if (find)
				{
					EPUBFinder^ finder = ref new EPUBFinder();
					finder->m_finder = find;
					return finder;
				}
				else return nullptr;
			}
			/**
			 * create a find session. this can be invoked after ObjsStart<br/>
			 * this function treats line break as blank char.
			 * @param str key string to find.
			 * @param match_case match case?
			 * @param whole_word match whole word?
			 * @param skip_blank skip blank?
			 * @return handle of find session, or 0 if no found.
			 */
			EPUBFinder^ GetFinder(String^ key, Boolean match_case, Boolean whole_word, Boolean skip_blanks)
			{
				EPUB_FINDER find = EPUB_Page_findOpen2(m_page, key, match_case, whole_word, skip_blanks);
				if (find)
				{
					EPUBFinder^ finder = ref new EPUBFinder();
					finder->m_finder = find;
					return finder;
				}
				else return nullptr;
			}
			/// <summary>
			/// Close page object and free memory.
			/// </summary>
			void Close()
			{
				if (!m_ref && m_page)
					EPUB_Page_close(m_page);
				m_page = NULL;
				m_ref = false;
			}
		private:
			EPUBPage()
			{
				//m_doc = nullptr;
				m_page = NULL;
				m_ref = false;
			}
			~EPUBPage()
			{
				Close();
			}
			friend EPUBDoc;
			bool m_ref;
			//EPUBDoc ^m_doc;
			EPUB_PAGE m_page;
		};
		public ref class EPUBNav sealed
		{
		public:
			/// <summary>
			/// Label of the navigation item (table of contents entry).
			/// </summary>
			property String^ label
			{
				String^ get()
				{
					return EPUB_Navigate_getLabel(m_nav);
				}
			}
			/// <summary>
			/// First child item, or null if none.
			/// </summary>
			property EPUBNav^ child
			{
				EPUBNav^ get()
				{
					return create(m_doc, EPUB_Navigate_getChild(m_nav));
				}
			}
			/// <summary>
			/// Next sibling item, or null if none.
			/// </summary>
			property EPUBNav^ next
			{
				EPUBNav^ get()
				{
					return create(m_doc, EPUB_Navigate_getNext(m_nav));
				}
			}
			/// <summary>
			/// 0 based page NO. the item points to, or -1 if unknown.
			/// </summary>
			property int page
			{
				int get()
				{
					return EPUB_Document_getNavPage(m_doc, m_nav);
				}
			}
		private:
			EPUBNav()
			{
				m_nav = NULL;
				m_doc = NULL;
			}
			~EPUBNav()
			{
			}
			static EPUBNav^ create(EPUB_DOC doc, EPUB_NAV hand)
			{
				if (!hand) return nullptr;
				EPUBNav^ ret = ref new EPUBNav;
				ret->m_nav = hand;
				ret->m_doc = doc;
				return ret;
			}
			friend EPUBDoc;
			EPUB_NAV m_nav;
			EPUB_DOC m_doc;
		};
		public ref class EPUBDoc sealed
		{
		public:
			EPUBDoc()
			{
				m_doc = NULL;
				m_inner = NULL;
			}
			/**
			 * open document.<br/>
			 * first time, SDK try password as user password, and then try password as owner password.
			 * @param stream IRandomAccessStream object.
			 * @param password password or null.
			 * @return error code:<br/>
			 * 0:succeeded, and continue<br/>
			 * -1:need input password<br/>
			 * -2:unknown encryption<br/>
			 * -3:damaged or invalid format<br/>
			 * -10:access denied or invalid file path<br/>
			 * others:unknown error
			 */
			RD_ERROR Open(IRandomAccessStream^ stream, String^ password)
			{
				if (!stream) return RD_ERROR::err_invalid_para;
				m_doc = EPUB_Document_open(stream, password, 210 * 72 / 25.4f, 297 * 72 / 25.4f);
				if (m_doc) return RD_ERROR::err_ok;
				else return RD_ERROR::err_open;
			}
			/**
			 * open document.<br/>
			 * first time, SDK try password as user password, and then try password as owner password.
			 * @param path PDF file to be open.
			 * @param password password or null.
			 * @return error code:<br/>
			 * 0:succeeded, and continue<br/>
			 * -1:need input password<br/>
			 * -2:unknown encryption<br/>
			 * -3:damaged or invalid format<br/>
			 * -10:access denied or invalid file path<br/>
			 * others:unknown error
			 */
			RD_ERROR OpenPath(String^ path, String^ password)
			{
				m_doc = EPUB_Document_openPath(path, password, 210 * 72 / 25.4f, 297 * 72 / 25.4f);
				if (m_doc) return RD_ERROR::err_ok;
				else return RD_ERROR::err_open;
			}
			/// <summary>
			/// Close opened document
			/// </summary>
			void Close()
			{
				if (m_doc)
					EPUB_Document_close(m_doc);
				m_doc = NULL;
				if (m_inner)
				{
					m_inner->Close();
					delete m_inner;
				}
				m_inner = NULL;
			}
			/**
			 * max width and max height of all pages.
			 */
			property RDPoint MaxPageSize
			{
				RDPoint get()
				{
					PDF_POINT pt;
					pt.x = 210 * 72 / 25.4f;
					pt.y = 297 * 72 / 25.4f;
					return *(RDPoint*)&pt;
				}
			}
			/**
			 * get page width by page NO.
			 * @param pageno 0 based page NO. range:[0, GetPageCount()-1]
			 * @return width value.
			 */
			float GetPageWidth()
			{
				return 210 * 72 / 25.4f;
			}
			/**
			 * get page height by page NO.
			 * @param pageno 0 based page NO. range:[0, GetPageCount()-1]
			 * @return height value.
			 */
			float GetPageHeight()
			{
				return 297 * 72 / 25.4f;
			}
			property unsigned long long Handler
			{
				unsigned long long get() { return (unsigned long long)m_doc; }
			}
			/// <summary>
			/// Get page count of the document
			/// </summary>
			property int PageCount
			{
				int get() { return EPUB_Document_getPageCount(m_doc); }
			}
			/// <summary>
			/// Get a EPUBPage object with specified page number
			/// </summary>
			/// <param name="pageno">Page number of target page</param>
			/// <returns>EPUBPage object of the docx page</returns>
			EPUBPage^ GetPage(int pageno)
			{
				if (!m_doc || pageno < 0 || pageno >= PageCount) return nullptr;
				EPUB_PAGE page = EPUB_Document_getPage(m_doc, pageno);
				if (page)
				{
					EPUBPage^ pg = ref new EPUBPage();
					pg->m_page = page;
					//pg->m_doc = this;
					return pg;
				}
				else
					return nullptr;
			}
			/// <summary>
			/// Get the first item of the table of contents.
			/// </summary>
			/// <returns>Root EPUBNav object, or null if the book has no table of contents.</returns>
			EPUBNav^ GetRootNav()
			{
				if (!m_doc) return nullptr;
				return EPUBNav::create(m_doc, EPUB_Document_getRootNav(m_doc));
			}
			/// <summary>
			/// Export all pages to a PDF document. Pages are appended to the PDF document.
			/// A premium license is required.
			/// </summary>
			/// <param name="doc">Opened, writable PDFDoc object.</param>
			/// <returns>True if succeeded, otherwise false.</returns>
			Boolean ExportPDF(pdf::PDFDoc^ doc)
			{
				if (!doc || !m_doc) return false;
				return EPUB_Document_exportPDF(m_doc, (PDF_DOC)doc->Handler);
			}
			/// <summary>
			/// Get if the file is opened
			/// </summary>
			property Boolean IsOpened
			{
				Boolean get() { return m_doc != NULL; }
			}
		private:
			class DOCXStreamInner :public IPDFStream
			{
			public:
				void Open(IRDStream^ stream)
				{
					m_stream = stream;
				}
				virtual bool Writeable() const
				{
					return m_stream->Writeable();
				}
				virtual unsigned long long GetLen() const
				{
					return m_stream->GetLength();
				}
				virtual unsigned long long GetPos() const
				{
					return m_stream->GetPosition();
				}
				virtual bool SetPos(unsigned long long off)
				{
					return m_stream->SetPosition(off);
				}
				virtual unsigned int Read(void* pBuf, unsigned int dwBuf)
				{
					ArrayReference<BYTE> tmp((BYTE*)pBuf, dwBuf);
					return m_stream->Read(tmp);
				}
				virtual unsigned int Write(const void* pBuf, unsigned int dwBuf)
				{
					ArrayReference<BYTE> tmp((BYTE*)pBuf, dwBuf);
					return m_stream->Write(tmp);
				}
				virtual void Close()
				{
					m_stream->Close();
					m_stream = nullptr;
				}
				virtual void Flush()
				{
					m_stream->Flush();
				}
			protected:
				IRDStream^ m_stream;
			};
			~EPUBDoc()
			{
				Close();
			}
			EPUB_DOC m_doc;
			DOCXStreamInner* m_inner;
		};
	}
}