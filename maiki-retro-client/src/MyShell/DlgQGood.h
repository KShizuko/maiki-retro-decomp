#if !defined(AFX_DLGQGOOD_H__F0D52391_A424_4576_9D82_0187632812BE__INCLUDED_)
#define AFX_DLGQGOOD_H__F0D52391_A424_4576_9D82_0187632812BE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgQGood : public CDialog
{
public:
	BOOL m_bShow;
	void Show();
	CDlgQGood(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_QGOOD };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
