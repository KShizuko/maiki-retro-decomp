#if !defined(AFX_DLGNORMSG_H__6F6E951C_5BB9_4716_9856_FC52BB4892AB__INCLUDED_)
#define AFX_DLGNORMSG_H__6F6E951C_5BB9_4716_9856_FC52BB4892AB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyPackButton.h"

const int _MSGDLG_SETRECT=25;

class CDlgNorMsg : public CDialog
{
public:
	void ResetDlgRect();
	void Show();
	CDlgNorMsg(CWnd* pParent = NULL);
	BOOL m_bShow;
	CPoint m_Pnt;
	int m_nMsgUpDown;
	enum { IDD = IDD_DIALOG_NORMSG };
	CMyPackButton	m_btnChange;
	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
