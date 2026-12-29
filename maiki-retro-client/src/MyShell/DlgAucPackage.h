#if !defined(AFX_DLGAUCPACKAGE_H__A81E682A_82CB_41DC_85B0_754CA172D482__INCLUDED_)
#define AFX_DLGAUCPACKAGE_H__A81E682A_82CB_41DC_85B0_754CA172D482__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyGrid.h"
#include "MyImage.h"

class CDlgAucPackage : public CDialog
{
public:
	CDlgAucPackage(CWnd* pParent = NULL);
private:
	CPoint m_Pnt;
public:
	BOOL m_bShow;
public:
	void SetAucPackage();
	void SetAuctionNpcId(OBJID idNpc);
	void Show();
	enum { IDD = IDD_DIALOG_AUCPACKAGE };
	CMyImage	m_ImgMoneyItem;
	CMyButton	m_BtnClose;
	CMyGrid	m_GridAucitem;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	OBJID m_AuctionNpcId;

	afx_msg void OnBtnClose();
	afx_msg void OnImgMoneyitem();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
