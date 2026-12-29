#if !defined(AFX_DLGHEAD_H__C3B20335_4721_4C43_A307_BF077BD05714__INCLUDED_)
#define AFX_DLGHEAD_H__C3B20335_4721_4C43_A307_BF077BD05714__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgHead : public CDialog
{
public:
	void Show();
	CDlgHead(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int					m_nFace ;
	int					m_nLook ;
	enum { IDD = IDD_DIALOG_HEAD };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaDuke;
	CMyImage	m_ImgHeadS;
	CMyImage	m_ImgHeadB;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnImgHeadb();
	DECLARE_MESSAGE_MAP()
};

#endif
