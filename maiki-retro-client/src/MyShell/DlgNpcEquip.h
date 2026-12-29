#if !defined(AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_)
#define AFX_DLGNPCEQUIP_H__46045E5D_C390_4D48_9FB2_AC710C9C9CFC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgNpcEquip : public CDialog
{
public:
	void Show();
	CDlgNpcEquip(CWnd* pParent = NULL);
	BOOL	m_bShow ;
private:
	CPoint		m_Pnt ;
	int 		m_nPntX ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;

	int					m_nMouseMovePosition ;

public:
	int GetMouseMovePosition();
	void SetNpcEquip();
	enum { IDD = IDD_DIALOG_NPCEQUIP };
	CMyStatic	m_StaName;
	CMyStatic	m_StaFaction;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgMount;
	CMyImage	m_ImgWeapon;
	CMyImage	m_ImgMantle;
	CMyImage	m_ImgShoe;
	CMyImage	m_ImgNeck;
	CMyImage	m_ImgHead;
	CMyImage	m_ImgGear;
	CMyImage	m_ImgBody;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnNpcequipClose();
	DECLARE_MESSAGE_MAP()
};

#endif
