#if !defined(AFX_DLGTBOARDLIST_H__C520B296_5AF2_4907_8DAB_DA908A61F70A__INCLUDED_)
#define AFX_DLGTBOARDLIST_H__C520B296_5AF2_4907_8DAB_DA908A61F70A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyList.h"
#include "MyButton.h"

class CDlgTboardList : public CDialog
{
public:
	void SetTboardList();
	void Show();
	BOOL m_bShow;
	CDlgTboardList(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TBOARDLIST };
	CMyList	m_ListTboard;
	CMyButton	m_BtnUppage;
	CMyButton	m_BtnDownPage;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDownpage();
	afx_msg void OnBtnUppage();
	DECLARE_MESSAGE_MAP()
};

#endif
