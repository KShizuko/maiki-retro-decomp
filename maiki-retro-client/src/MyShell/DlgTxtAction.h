#if !defined(AFX_DLGTXTACTION_H__FC7766D6_CB92_4300_9154_7CED9F5DE545__INCLUDED_)
#define AFX_DLGTXTACTION_H__FC7766D6_CB92_4300_9154_7CED9F5DE545__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyList.h"

class CDlgTxtAction : public CDialog
{
public:
	void Show();
	CDlgTxtAction(CWnd* pParent = NULL);
	BOOL		m_bShow ;
	enum { IDD = IDD_DIALOG_TXTACTION };
	CMyList	m_ListTxtAction;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL		m_bLoad ;
	CPoint		m_Pnt ;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
