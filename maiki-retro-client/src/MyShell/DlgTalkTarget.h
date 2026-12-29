#if !defined(AFX_DLGTALKTARGET_H__4653F5D5_AED7_4B2E_894E_3AA097870924__INCLUDED_)
#define AFX_DLGTALKTARGET_H__4653F5D5_AED7_4B2E_894E_3AA097870924__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyList.h"

class CDlgTalkTarget : public CDialog
{
public:
	BOOL m_bShow;
	void Show();
	CDlgTalkTarget(CWnd* pParent = NULL);
	
	enum { IDD = IDD_DIALOG_TALKTARGET };
	CMyList	m_ListBox;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
private:
	BOOL m_bLoad;
};

#endif
