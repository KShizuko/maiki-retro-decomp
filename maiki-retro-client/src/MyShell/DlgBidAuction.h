#if !defined(AFX_DLGBIDAUCTION_H__A9137852_759A_4B8F_A6CC_944629F02696__INCLUDED_)
#define AFX_DLGBIDAUCTION_H__A9137852_759A_4B8F_A6CC_944629F02696__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyImage.h"

class CDlgBidAuction : public CDialog
{
public:
	void SetAuctionData();
	void SetAuctionNpcId(OBJID idNpc);
	BOOL m_bShow;
	OBJID m_AuctionNpcId;
	void Show();
	CDlgBidAuction(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_BIDAUCTION };
	CMyStatic	m_StaNowValue;
	CMyStatic	m_StaBidName;
	CMyImage	m_ImgAuctionItem;
	CMyEdit	m_EditBidValue;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnBid;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;

	afx_msg void OnBtnBid();
	afx_msg void OnBtnClose();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	DECLARE_MESSAGE_MAP()
};

#endif
