#if !defined(AFX_DLGKNIGHTAGEBILLBOARD_H__36723DED_3709_43F2_BD03_7E30CC56A7BD__INCLUDED_)
#define AFX_DLGKNIGHTAGEBILLBOARD_H__36723DED_3709_43F2_BD03_7E30CC56A7BD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "myedit.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgKnightageBillBoard : public CDialog
{
public:
	void SetBillBoard();
	BOOL m_bShow;
	CPoint m_Pnt;
	void Show(int x, int y);
	CDlgKnightageBillBoard(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_KNIGHTAGE_BILLBOARD };
	CMyStatic	m_StaWriter;
	CMyStatic	m_StaTime;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnBillBoard;
	CMyEdit	m_BillBoardEdt;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnBillboard();
	afx_msg void OnBtnCancel();
	afx_msg void OnSetfocusEdtBillboard();
	DECLARE_MESSAGE_MAP()
};

#endif
