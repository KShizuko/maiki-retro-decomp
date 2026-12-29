#if !defined(AFX_DLGXP_H__F6B281AF_5C64_48B6_AB7F_DFAC3A3CEC07__INCLUDED_)
#define AFX_DLGXP_H__F6B281AF_5C64_48B6_AB7F_DFAC3A3CEC07__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyButton.h"

class CDlgXp : public CDialog
{
public:
	void ChooseXp(OBJID XpId);
	void CheckXpSkill();
	void SetTeamMagicImg(OBJID idMagic);
	void SetFly( BOOL bFly );
	void SetTransform ( BOOL bTrans );
	void SetBooth ( BOOL bOpen );
	void SetReborn(BOOL bDie=true);
	void InitXpDialog();
	void Show();
	CDlgXp(CWnd* pParent = NULL);
	
	BOOL		m_bShow ;
	BYTE		m_btBoothType ;
	BOOL		m_bDie ;
	BOOL		m_bTransform ;
	BOOL		m_bFly ;
	BOOL		m_bSkillEnable[5];
private:
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
	CRect		m_PrgRect[6];
	CPoint		m_Pnt ;
	DWORD		m_XpIdType[5] ;
	int			m_nCurBase ;
	enum { IDD = IDD_DIALOG_XP };
	CMyImage	m_XpImg5;
	CMyImage	m_XpImg4;
	CMyImage	m_XpImg3;
	CMyImage	m_XpImg2;
	CMyImage	m_XpImg1;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL m_bMouseMove;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnXpImg1();
	afx_msg void OnXpImg2();
	afx_msg void OnXpImg3();
	afx_msg void OnXpImg4();
	afx_msg void OnXpImg5();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
