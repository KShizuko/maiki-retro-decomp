#if !defined(AFX_DLGTBOARDDETIAL_H__B1025286_FE20_4F8B_91FD_B8AD5C8A297D__INCLUDED_)
#define AFX_DLGTBOARDDETIAL_H__B1025286_FE20_4F8B_91FD_B8AD5C8A297D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTboardDetial : public CDialog
{
public:
	void SetTboardInfo();
	void SetInfoMode(int nMode);
	BOOL m_bShow;
	void Show();
	CDlgTboardDetial(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TBOARDDETIAL };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTDegree;
	CMyStatic	m_StaName;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaJob;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancelBoard;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	int m_nViewMode;
	CPoint m_Pnt;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnCancelboard();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
