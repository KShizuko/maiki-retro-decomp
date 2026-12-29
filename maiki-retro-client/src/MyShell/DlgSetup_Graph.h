#if !defined(AFX_DLGSETUP_GRAPH_H__953135C0_D886_4785_94CE_302C86F3FBD3__INCLUDED_)
#define AFX_DLGSETUP_GRAPH_H__953135C0_D886_4785_94CE_302C86F3FBD3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyCheck.h"

class CDlgSetup_Graph : public CDialog
{
public:
	void Show(int x,int y);
	BOOL m_bShow;
	CDlgSetup_Graph(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SETUP_GRAPH };
	CMyCheck	m_ChkWeather;
	CMyCheck	m_ChkShadow;
	CMyCheck	m_ChkRoleName;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnChkRolename();
	afx_msg void OnChkShadow();
	afx_msg void OnChkWeather();
	DECLARE_MESSAGE_MAP()
};

#endif
