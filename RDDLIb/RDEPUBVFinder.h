#pragma once
#include "RDEPUB.h"
#include "RDEPUBVCallback.h"
#include "RDEPUBVThread.h"
#include "RDEPUBVPage.h"
using namespace RDDLib::epub;

namespace RDDLib
{
	namespace epubv
	{
		class CRDVFinder
		{
		private:
			String ^m_str;
			bool m_case;
			bool m_whole;
			bool mSkipBlank;
			bool m_cancel;
			int m_page_no;
			int m_page_find_index;
			int m_page_find_cnt;
			EPUBPage ^m_page;
			EPUBDoc ^m_doc;

			EPUBFinder ^m_finder;

			int m_dir;
			CRDEvent m_eve;
		public:
			CRDVFinder()
			{
				m_case = false;
				m_whole = false;
				mSkipBlank = false;
				m_page_no = -1;
				m_page_find_index = -1;
				m_page_find_cnt = 0;
				m_finder = nullptr;
				m_dir = 0;
				m_page = nullptr;
				m_doc = nullptr;
				m_cancel = true;
				m_str = nullptr;
			}
			~CRDVFinder()
			{
				find_end();
			}
			/// <summary>
			/// Set and activate text search mode
			/// </summary>
			/// <param name="doc">Document to search</param>
			/// <param name="page_start">First page to start search</param>
			/// <param name="str">Key word to search</param>
			/// <param name="match_case">True if search with case sensitive, otherwise false</param>
			/// <param name="whole">True if search with match whole word, otherwise false</param>
			void find_start(EPUBDoc ^doc, int page_start, String^ str, bool match_case, bool whole)
			{
				find_start(doc, page_start, str, match_case, whole, false);
			}
			/// <summary>
			/// Set and activate text search mode
			/// </summary>
			/// <param name="doc">Document to search</param>
			/// <param name="page_start">First page to start search</param>
			/// <param name="str">Key word to search</param>
			/// <param name="match_case">True if search with case sensitive, otherwise false</param>
			/// <param name="whole">True if search with match whole word, otherwise false</param>
			/// <param name="skipBlank">Line break will be taken as a blank symbol. Set this to true to search ignore the blank symbols, other wise false</param>
			void find_start(EPUBDoc^ doc, int page_start, String ^str, bool match_case, bool whole, bool skipBlank)
			{
				if (!doc || !str) return;
				m_str = str;
				m_case = match_case;
				m_whole = whole;
				mSkipBlank = skipBlank;
				m_doc = doc;
				m_page_no = page_start;
				if (m_finder)
					m_finder = nullptr;
				if (m_page)
				{
					m_page->Close();
					m_page = nullptr;
				}
				m_page_find_index = -1;
				m_page_find_cnt = 0;
			}
			int find_prepare(int dir)
			{
				if (!m_str) return 0;
				if (!m_cancel) m_eve.wait();
				m_dir = dir;
				m_eve.reset();
				if (!m_page)
				{
					m_cancel = false;
					return -1;
				}
				m_cancel = true;
				if (dir < 0)
				{
					if (m_page_find_index >= 0) m_page_find_index--;
					if (m_page_find_index < 0)
					{
						if (m_page_no <= 0)
						{
							return 0;
						}
						else
						{
							m_cancel = false;
							return -1;
						}
					}
					else
						return 1;
				}
				else
				{
					if (m_page_find_index < m_page_find_cnt) m_page_find_index++;
					if (m_page_find_index >= m_page_find_cnt)
					{
						if (m_page_no >= m_doc->PageCount - 1)
						{
							return 0;
						}
						else
						{
							m_cancel = false;
							return -1;
						}
					}
					else
						return 1;
				}
			}
			/// <summary>
			/// Start searching
			/// </summary>
			/// <returns>
			/// 0: Searching error
			/// 1: Searching finished
			/// </returns>
			int find()
			{
				int ret = 0;
				int pcnt = m_doc->PageCount;
				if (m_dir < 0)
				{
					while ((!m_page || m_page_find_index < 0) && m_page_no >= 0 && !m_cancel)
					{
						if (!m_page)
						{
							if (m_page_no >= pcnt) m_page_no = pcnt - 1;
							m_page = m_doc->GetPage(m_page_no);
							m_page->ObjsStart();
							m_finder = m_page->GetFinder(m_str, m_case, m_whole, mSkipBlank);
							m_page_find_cnt = m_finder ? m_finder->GetCount() : 0;
							m_page_find_index = m_page_find_cnt - 1;
						}
						if (m_page_find_index < 0)
						{
							if (m_finder)
								m_finder = nullptr;
							m_page->Close();
							m_page = nullptr;
							m_page_find_cnt = 0;
							m_page_no--;
						}
					}
					if (m_cancel || m_page_no < 0)
					{
						if (m_finder)
						{
							m_finder = nullptr;
						}
						if (m_page)
						{
							m_page->Close();
							m_page = nullptr;
						}
						ret = 0;//find error, notify UI process
					}
					else
						ret = 1;//find finished, notify UI process
				}
				else
				{
					while ((!m_page || m_page_find_index >= m_page_find_cnt) && m_page_no < pcnt && !m_cancel)
					{
						if (!m_page)
						{
							if (m_page_no < 0) m_page_no = 0;
							m_page = m_doc->GetPage(m_page_no);
							m_page->ObjsStart();
							m_finder = m_page->GetFinder(m_str, m_case, m_whole, mSkipBlank);
							if (!m_finder) m_page_find_cnt = 0;
							else m_page_find_cnt = m_finder->GetCount();
							m_page_find_index = 0;
						}
						if (m_page_find_index >= m_page_find_cnt)
						{
							if (m_finder)
							{
								m_finder = nullptr;
							}
							m_page->Close();
							m_page = nullptr;
							m_page_find_cnt = 0;
							m_page_no++;
						}
					}
					if (m_cancel || m_page_no >= pcnt)
					{
						if (m_finder)
						{
							m_finder = nullptr;
						}
						if (m_page)
						{
							m_page->Close();
							m_page = nullptr;
						}
						ret = 0;////find error, notify UI process
					}
					else
						ret = 1;//find finished, notify UI process
				}
				m_eve.notify();
				return ret;
			}
			/// <summary>
			/// get current found's bound.
			/// </summary>
			/// <returns>A PDFRect represent the bound</returns>
			RDRect find_get_pos()
			{
				RDRect rect;
				rect.left = 0;
				rect.right = 0;
				rect.top = 0;
				rect.bottom = 0;
				if (m_finder)
				{
					int ichar = m_finder->GetFirstChar(m_page_find_index);
					if (ichar < 0) return rect;
					rect = m_page->ObjsGetCharRect(ichar);
					return rect;
				}
				else
					return rect;
			}
			void find_draw_sel(IVCallback^canvas, CRDVPage *page, int index, double scrollx, double scrolly)
			{
				int ichar = m_finder->GetFirstChar(index);
				int ichar_end = m_finder->GetLastChar(index);

				String ^wstr = m_page->ObjsGetString(ichar, ichar_end);
				if (doesArabicSpecialCharsExist(wstr->Data()))
					ichar_end--;

				RDRect rect = m_page->ObjsGetCharRect(ichar);
				RDRect rect_word;
				RDRect rect_draw;
				rect_word = rect;
				ichar++;
				while (ichar < ichar_end)
				{
					rect = m_page->ObjsGetCharRect(ichar);
					float gap = (rect.bottom - rect.top) * 0.5f;
					if (rect_word.top == rect.top && rect_word.bottom == rect.bottom &&
						rect_word.right + gap > rect.left&& rect_word.left - gap < rect.right)
					{
						if (rect_word.left > rect.left) rect_word.left = rect.left;
						if (rect_word.right < rect.right) rect_word.right = rect.right;
					}
					else
					{
						rect_draw.left = page->GetVX(rect_word.left) - scrollx;
						rect_draw.top = page->GetVY(rect_word.top) - scrolly;
						rect_draw.right = page->GetVX(rect_word.right) - scrollx;
						rect_draw.bottom = page->GetVY(rect_word.bottom) - scrolly;
						canvas->vpDrawSelRect(rect_draw.left, rect_draw.top, rect_draw.right, rect_draw.bottom);
						rect_word = rect;
					}
					ichar++;
				}
				rect_draw.left = page->GetVX(rect_word.left) - scrollx;
				rect_draw.top = page->GetVY(rect_word.top) - scrolly;
				rect_draw.right = page->GetVX(rect_word.right) - scrollx;
				rect_draw.bottom = page->GetVY(rect_word.bottom) - scrolly;
				canvas->vpDrawSelRect(rect_draw.left, rect_draw.top, rect_draw.right, rect_draw.bottom);
			}
			void find_draw_mark(IVCallback^ canvas, CRDVPage *page, int index, double scrollx, double scrolly)
			{
				int ichar = m_finder->GetFirstChar(index);
				int ichar_end = m_finder->GetLastChar(index);
				String^ wstr = m_page->ObjsGetString(ichar, ichar_end);
				if (doesArabicSpecialCharsExist(wstr->Data()))
					ichar_end--;
				RDRect rect = m_page->ObjsGetCharRect(ichar);
				RDRect rect_word;
				RDRect rect_draw;
				rect_word = rect;
				ichar++;
				while (ichar < ichar_end)
				{
					rect = m_page->ObjsGetCharRect(ichar);
					float gap = (rect.bottom - rect.top) * 0.5f;
					if (rect_word.top == rect.top && rect_word.bottom == rect.bottom &&
						rect_word.right + gap > rect.left&& rect_word.left - gap < rect.right)
					{
						if (rect_word.left > rect.left) rect_word.left = rect.left;
						if (rect_word.right < rect.right) rect_word.right = rect.right;
					}
					else
					{
						rect_draw.left = page->GetVX(rect_word.left) - scrollx;
						rect_draw.top = page->GetVY(rect_word.top) - scrolly;
						rect_draw.right = page->GetVX(rect_word.right) - scrollx;
						rect_draw.bottom = page->GetVY(rect_word.bottom) - scrolly;
						canvas->vpDrawMarkRect(rect_draw.left, rect_draw.top, rect_draw.right, rect_draw.bottom);
						rect_word = rect;
					}
					ichar++;
				}
				rect_draw.left = page->GetVX(rect_word.left) - scrollx;
				rect_draw.top = page->GetVY(rect_word.top) - scrolly;
				rect_draw.right = page->GetVX(rect_word.right) - scrollx;
				rect_draw.bottom = page->GetVY(rect_word.bottom) - scrolly;
				canvas->vpDrawMarkRect(rect_draw.left, rect_draw.top, rect_draw.right, rect_draw.bottom);
			}
			void find_draw(IVCallback^canvas, CRDVPage *page, double scrollx, double scrolly)//draw current found
			{
				if (!m_cancel)
				{
					m_eve.wait();
					m_cancel = true;
				}
				if (!m_str) return;
				if (m_finder && m_page_find_index >= 0 && m_page_find_index < m_page_find_cnt)
				{
					for (int index = 0; index < m_page_find_cnt; index++)
					{
						if (index == m_page_find_index)
							find_draw_sel(canvas, page, index, scrollx, scrolly);
						else
							find_draw_mark(canvas, page, index, scrollx, scrolly);
					}
				}
			}
			inline int find_get_page()//get current found's page NO
			{
				return m_page_no;
			}
			inline void find_end()
			{
				if (!m_cancel)
				{
					m_cancel = true;
					m_eve.wait();
				}
				m_str = nullptr;
				if (m_finder)
				{
					m_finder = nullptr;
				}
				if (m_page)
				{
					m_page->Close();
					m_page = nullptr;
				}
			}

			static inline int ucs_find(const wchar_t* str, wchar_t code)
			{
				int ipos = 0;
				while (str[ipos] && str[ipos] != code)
					ipos++;
				if (str[ipos]) return ipos;
				else return -1;
			}
			static inline bool doesArabicSpecialCharsExist(const wchar_t* input)
			{
				//case of arabic 2 chars represented as 1
				return ucs_find(input, L'ﻷ') >= 0 || ucs_find(input, L'ﻸ') >= 0 || ucs_find(input, L'ﻼ') >= 0 || ucs_find(input, L'ﻻ') >= 0
					|| ucs_find(input, L'ﻹ') >= 0 || ucs_find(input, L'ﻺ') >= 0 || ucs_find(input, L'ﻵ') >= 0 || ucs_find(input, L'ﻶ') >= 0 || ucs_find(input, L'َ') >= 0
					|| ucs_find(input, L'ِ') >= 0 || ucs_find(input, L'ُ') >= 0 || ucs_find(input, L'ً') >= 0 || ucs_find(input, L'ٍ') >= 0 || ucs_find(input, L'ٌ') >= 0
					|| ucs_find(input, L'ْ') >= 0 || ucs_find(input, L'ّ') >= 0;
			}
		};
	}
}