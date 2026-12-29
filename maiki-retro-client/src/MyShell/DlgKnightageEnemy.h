#if !defined(AFX_DLGKNIGHTAGEENEMY_H__1274FD72_E75D_4D66_9AB0_6A7FB4C9AEFA__INCLUDED_)
#define AFX_DLGKNIGHTAGEENEMY_H__1274FD72_E75D_4D66_9AB0_6A7FB4C9AEFA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "mylist.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "DlgKnightageState.h"

class CDlgKnightageEnemy : public CDialog
{
public:
	void SetFriendList();
	void SetEnemyList();
	void Show(int x, int y);
	CPoint m_Pnt;
	BOOL   m_bShow;
	int	   m_ListMode;
	int    m_nCurSelIndex;
	CDlgKnightageEnemy(CWnd* pParent = NULL);
	CDlgKnightageState m_DlgKnightageState;

	enum { IDD = IDD_DIALOG_KNIGHTAGE_ENEMY };
	CMyCheck	m_ChkFriendList;
	CMyCheck	m_ChkEnemyList;
	CMyButton	m_BtnDelEnemy;
	CMyButton	m_BtnAddEnemy;
	CMyList	m_EnemyList;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnBtnAddenemy();
	afx_msg void OnBtnDelenemy();
	afx_msg void OnChkEnemylist();
	afx_msg void OnChkFriendlist();
	afx_msg void OnSetfocusListEnemy();
	DECLARE_MESSAGE_MAP()
};

#endif
