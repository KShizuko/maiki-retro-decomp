#if !defined(AFX_DLGPROGRESS_H__7BA0DA9E_A767_4C93_A658_0538136563C4__INCLUDED_)
#define AFX_DLGPROGRESS_H__7BA0DA9E_A767_4C93_A658_0538136563C4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyProgress.h"
#include "MyStatic.h"
#include "MyButton.h"

#include "game3deffectex.h"

class CDlgProgress : public CDialog
{
public:
	void Show();
	CDlgProgress(CWnd* pParent = NULL);
	BOOL				m_bShow ;
	BOOL				m_bLevUp ;
	int					m_nHeroXp;
	CPoint				m_Pnt ;
private:
	BYTE				m_btCurMovePrg ;
	CGame3DEffectEx		m_EffectExXp ;	
public:
	void ShowMsgFlash();
	CRect m_PrgRect[4];
	void SetProgressValue();
	enum { IDD = IDD_DIALOG_PROGRESS };
	CMyButton	m_BadStatusImg;
	CMyProgress	m_PrgHeroXpBase;
	CMyImage	m_ImgMsgFlash;
	CMyProgress	m_PrgHeroXp;
	CMyProgress	m_PrgHeroForce2;
	CMyProgress	m_PrgHeroMp;
	CMyProgress	m_PrgHeroHp;
	CMyProgress	m_PrgHeroForce;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	DWORD m_dwFlashTime;
	int m_iMouseMove;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnImgMsgflash();
	DECLARE_MESSAGE_MAP()
};

#endif
