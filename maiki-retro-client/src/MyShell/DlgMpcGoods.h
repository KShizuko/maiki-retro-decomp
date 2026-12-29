#if !defined(AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_)
#define AFX_DLGMPCGOODS_H__93A5C16D_1A12_482A_8C65_E2BB4658DAEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyCheck.h"

class CDlgMpcGoods : public CDialog
{
public:
	void Show();
	CDlgMpcGoods(CWnd* pParent = NULL);
	BOOL	m_bShow ;
private:
	CPoint		m_Pnt ;
	int 		m_nPntX ;
	BYTE		m_btCurPage ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;

	CPoint				m_PickUpMousePnt ;
	int					m_nPickUpItemPosition ;
	int					m_nPickUpItemID ;

	int					m_nMouseMovePosition ;
public:
	void SetStoneGrid();
	void SetGridContain ();
	void HeroEquipItem( int nPos );
	int GetMouseMovePosition();
	int GetPickUpPosition();
	CPoint GetPickUpMousePnt();
	void SetPickUpItemID( int nID );
	enum { IDD = IDD_DIALOG_MPCGOODS };
	CMyGrid	m_MpcStonesGri;
	CMyCheck	m_ChkStones;
	CMyCheck	m_ChkGoods;
	CMyGrid		m_MpcGoodsGri;
	CMyStatic	m_MpcGoodsMoneySta ;
	CMyButton	m_MpcGoodsCloseBtn ;
	CMyButton	m_MpcGoodsMoneyBtn ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMpcgoodsBtnClose();
	afx_msg void OnMpcgoodsBtnMoney();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnChkGoods();
	afx_msg void OnChkStones();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	DECLARE_MESSAGE_MAP()
};

#endif
