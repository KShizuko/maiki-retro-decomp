#if !defined(AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_)
#define AFX_DLGTRADE_H__FDF39A2D_36C3_48F1_85CD_854601D04581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyCheck.h"

class CDlgTrade : public CDialog
{
public:
	CDlgTrade(CWnd* pParent = NULL);
	
	BOOL		m_bShow ;
private:
	CPoint		m_Pnt ;
	BOOL		m_bMoneyAdd ;
public:
	void ResetTrade();
	void SetNpcMoney ();
	void SetNpcGridContain();
	void SetMpcGridContain();
	void Show();
	enum { IDD = IDD_DIALOG_TRADE };
	CMyCheck	m_NpcAgreeChk;
	CMyStatic	m_TradeStaMpcName;
	CMyImage	m_MpcAgreeChk;
	CMyCheck	m_MoneyNpcOkChk;
	CMyImage	m_MoneyMpcOkChk;
	CMyButton	m_TradeCloseB;
	CMyGrid	m_TradeGriNpc ;
	CMyGrid m_TradeGriMpc ;
	CMyStatic m_TradeStaNpcName ;
	CMyStatic m_TradeStaNpcMoney ;
	CMyEdit	  m_TradeEdtMpcMoney ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTradeBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnTradeBtnMpcagree();
	afx_msg void OnBtnHelp();
	afx_msg void OnTradeCloseb();
	afx_msg void OnTradeBtnMoneynpcok();
	afx_msg void OnTradeBtnMoneympcok();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
