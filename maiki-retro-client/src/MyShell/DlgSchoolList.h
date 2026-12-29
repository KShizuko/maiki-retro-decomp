#if !defined(AFX_DLGSCHOOLLIST_H__22685B6A_C9A6_48C5_922E_D8AB60F8028A__INCLUDED_)
#define AFX_DLGSCHOOLLIST_H__22685B6A_C9A6_48C5_922E_D8AB60F8028A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyList.h"

class CDlgSchoolList : public CDialog
{
public:
	void SetSchoolList();
	void Show();
	BOOL m_bShow;
	CDlgSchoolList(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SCHOOLLIST };
	CMyList	m_ListSecSchool;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;

	afx_msg void OnBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
