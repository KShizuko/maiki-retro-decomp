#if !defined(AFX_DLGTEACHERBOARD_H__27AE49FE_0352_4D42_9D93_B19AA96DB7DB__INCLUDED_)
#define AFX_DLGTEACHERBOARD_H__27AE49FE_0352_4D42_9D93_B19AA96DB7DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyEdit.h"

class CDlgTeacherBoard : public CDialog
{
public:
	void Show();
	BOOL m_bShow;
	CDlgTeacherBoard(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TEACHERBOARD };
	CMyEdit	m_EditTitle;
	CMyEdit	m_EditInfo;
	CMyButton	m_BtnUpBoard;
	CMyButton	m_BtnHelp;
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
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnUpboard();
	DECLARE_MESSAGE_MAP()
};

#endif
