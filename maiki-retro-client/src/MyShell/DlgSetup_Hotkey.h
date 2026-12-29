#if !defined(AFX_DLGSETUP_HOTKEY_H__7C9858AF_855B_4F11_B485_8638C4BE511F__INCLUDED_)
#define AFX_DLGSETUP_HOTKEY_H__7C9858AF_855B_4F11_B485_8638C4BE511F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyList.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgSetup_Hotkey : public CDialog
{
public:
	int m_nHotKeyIndex;
	int m_nListIndex;
	void SetHotKeyList();
	BOOL m_bShow;
	void Show(int x,int y);
	CDlgSetup_Hotkey(CWnd* pParent = NULL);
	enum { IDD = IDD_DIALOG_SETUP_HOTKEY };
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyList	m_ListHotKeyN;
	CMyList	m_ListHotKeyM;
	CMyButton	m_BtnSetKey;
	CMyButton	m_BtnResetKey;
	CMyStatic	m_StaKey;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnResetkeys();
	afx_msg void OnBtnSetkey();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	DECLARE_MESSAGE_MAP()
};

#endif
