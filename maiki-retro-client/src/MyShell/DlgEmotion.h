#if !defined(AFX_DLGEMOTION_H__53782E37_68F6_4570_B44B_4C43AB897E03__INCLUDED_)
#define AFX_DLGEMOTION_H__53782E37_68F6_4570_B44B_4C43AB897E03__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyStatic.h"

class CDlgEmotion : public CDialog
{
public:
	int GetCurSelEmotion();
	BOOL m_bShow;
	void Show();
	CDlgEmotion(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_EMOTION };
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageRight;
	CMyButton	m_BtnPageLeft;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnPageleft();
	afx_msg void OnBtnPageright();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
private:
	int m_nCurPage;
	int m_nCurSelEmotion;
	CPoint m_Pnt;
};

#endif
