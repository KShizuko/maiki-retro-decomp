#if !defined(AFX_DLGKNIGHTAGE_H__F393BD90_38F7_433B_8F97_112591833FCB__INCLUDED_)
#define AFX_DLGKNIGHTAGE_H__F393BD90_38F7_433B_8F97_112591833FCB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "mybutton.h"
#include "myCheck.h"
#include "DlgKnightagebase.h"
#include "DlgKnightageenemy.h"
#include "DlgKnightageMemList.h"
#include "DlgKnightageBillboard.h"

class CDlgKnightage : public CDialog
{
public:
	void HideCurDlg(BOOL flag);
	void ShowChildDlg();
	void FlashKnightage();
	CDlgKnightageBase		m_DlgKnightageBase;
	CDlgKnightageEnemy		m_DlgKnightageEnemy;
	CDlgKnightageMemList	m_DlgKnightageMemList;
	CDlgKnightageBillBoard	m_DlgKnightageBillBoard;
	BOOL m_bShow;
	void Show();
	int m_PntX;
	int m_iCurDlg;
	CPoint m_Pnt;
	CDlgKnightage(CWnd* pParent = NULL);
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;
	enum { IDD = IDD_DIALOG_KNIGHTAGE };
	CMyCheck	m_ChkMember;
	CMyCheck	m_ChkEnemy;
	CMyCheck	m_ChkBillBoard;
	CMyCheck	m_ChkBase;
	CMyButton	m_CloseBtn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnClose();
	afx_msg void OnChkBase();
	afx_msg void OnChkBillboard();
	afx_msg void OnChkEnemy();
	afx_msg void OnChkMember();
	DECLARE_MESSAGE_MAP()
};

#endif
