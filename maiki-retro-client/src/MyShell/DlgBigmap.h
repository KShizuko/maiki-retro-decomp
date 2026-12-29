#if !defined(AFX_DLGBIGMAP_H__23D70966_C9CE_4C91_88F7_84881A0B5E9F__INCLUDED_)
#define AFX_DLGBIGMAP_H__23D70966_C9CE_4C91_88F7_84881A0B5E9F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"

class CDlgBigmap : public CDialog
{
public:
	void Show();
	CDlgBigmap(CWnd* pParent = NULL);
	BOOL		m_bShow;

private:
	CPoint				m_Pnt ;
	
	enum { IDD = IDD_DIALOG_BIGMAP };
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	afx_msg void OnBtnClose();
	afx_msg void OnMove(int x, int y);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	DECLARE_MESSAGE_MAP()
};

#endif
