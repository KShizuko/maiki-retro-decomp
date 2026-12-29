#if !defined(AFX_DLGKNIGHTAGESTATE_H__44EF6233_1110_4EF7_AA49_BEC3553155AD__INCLUDED_)
#define AFX_DLGKNIGHTAGESTATE_H__44EF6233_1110_4EF7_AA49_BEC3553155AD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "mystatic.h"
#include "mybutton.h"

class CDlgKnightageState : public CDialog
{
public:
	CWnd* m_ParentWnd;
	void SetParentWnd(CWnd *pParentWnd);
	void SetStateData();
	void Show();
	CDlgKnightageState(CWnd* pParent = NULL);
	CPoint m_Pnt;
	BOOL   m_bShow;
	enum { IDD = IDD_DIALOG_KNIGHTAGE_STATE };
	CMyStatic	m_StaSynLev;
	CMyButton	m_CloseBtn;
	CMyStatic	m_StaNumber;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaHeadName;
	CMyStatic	m_StaFamor;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()
};

#endif
