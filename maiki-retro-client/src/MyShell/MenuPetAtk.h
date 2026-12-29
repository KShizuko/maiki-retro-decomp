#if !defined(AFX_MENUPETATK_H__F4D3E476_F34B_4513_8DDD_219C88E526A6__INCLUDED_)
#define AFX_MENUPETATK_H__F4D3E476_F34B_4513_8DDD_219C88E526A6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"

class CMenuPetAtk : public CDialog
{
public:
	CMenuPetAtk(CWnd* pParent = NULL);

	void   Show();
	void   ShowPetAtk(int nIndex);
	void   SetPetAtkStatus(OBJID idPetItem);
	CPoint m_Pnt;
	BOOL   m_bShow;
	OBJID  m_idPetItem;
	int	   m_nPetIndex;
	enum { IDD = IDD_MENU_PETATK };
	CMyButton	m_BtnAtkStatus2;
	CMyButton	m_BtnAtkStatus1;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnAtkstatus1();
	afx_msg void OnBtnAtkstatus2();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
