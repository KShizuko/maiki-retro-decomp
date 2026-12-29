#if !defined(AFX_DLGTASKMONSTER_H__A7A6E852_511E_4087_8EA0_438CBE141527__INCLUDED_)
#define AFX_DLGTASKMONSTER_H__A7A6E852_511E_4087_8EA0_438CBE141527__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "Mybutton.h"
#include "MyList.h"
#include "MyStatic.h"
#include "MyEdit.h"

class CDlgTaskMonster : public CDialog
{
public:
	BOOL IsSetOk();
	void ReSetDlg();
	CPoint m_Pnt;
	BOOL m_bShow;
	void Show();
	CDlgTaskMonster(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TASKMONSTER };
	CMyEdit	m_EditMonsterType;
	CMyEdit	m_EditMonsterLev;
	CMyEdit	m_EditMonsterGrow;
	CMyButton	m_BtnSetOk;
	CMyButton	m_BtnSetCancel;
	CMyButton	m_BtnClose;
	int		m_nMonsterGrow;
	int		m_nMonsterLev;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL m_bSetOk;

	afx_msg void OnBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnSetcancel();
	afx_msg void OnBtnSetok();
	DECLARE_MESSAGE_MAP()
};

#endif
