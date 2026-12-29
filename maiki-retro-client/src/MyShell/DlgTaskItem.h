#if !defined(AFX_DLGTASKITEM_H__035B5D44_5E1B_49F3_9410_3F1A1D1BE810__INCLUDED_)
#define AFX_DLGTASKITEM_H__035B5D44_5E1B_49F3_9410_3F1A1D1BE810__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyList.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgTaskItem : public CDialog
{
public:
	BOOL IsSetOk();
	void ReSetDlg();
	BOOL m_bShow;
	void Show();
	CDlgTaskItem(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TASKITEM };
	CMyEdit	m_EditItemSoul;
	CMyEdit	m_EditItemName;
	CMyEdit	m_EditItemMark;
	CMyEdit		m_EditItemAmount;
	CMyButton	m_BtnSetOk;
	CMyButton	m_BtnSetCancel;
	CMyButton	m_BtnClose;
	int		m_nItemAmount;
	int		m_nItemMark;
	int		m_nItemSoul;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL m_bSetOk;
	CPoint m_Pnt;

	afx_msg void OnBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnSetok();
	afx_msg void OnBtnSetcancel();
	DECLARE_MESSAGE_MAP()
};

#endif
