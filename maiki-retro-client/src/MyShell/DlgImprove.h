#if !defined(AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_)
#define AFX_DLGIMPROVE_H__4370C54E_32A0_46F7_88CC_0E4A60256C90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"
#include "MyImage.h"

class CDlgImprove : public CDialog
{
public:
	CDlgImprove(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int 				m_nPntX ;
	int					m_nIconRealID ;
	OBJID				m_GoodID ;
	OBJID				m_GemID ;
	
public:
	void SetImproveType(int nType) { m_nImproveType = nType;}
	void OnCloseB();
	void ResetImproveDlg();
	DWORD GetMouseMoveId();
	void SetPickUpState(int nIconRealID );
	void Show();
	enum { IDD = IDD_DIALOG_IMPROVE };
	CMyButton	m_ImproveBtnCloseB;
	CMyButton	m_ImproveBtnClose;
	CMyImage	m_ImproveImaGood;
	CMyImage	m_ImproveImaGem;
	CMyButton	m_ImproveBtnImp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	int m_nImproveType;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnImproveImaGem();
	afx_msg void OnImproveImaGood();
	afx_msg void OnImproveBtnImp();
	afx_msg void OnImproveBtnClose();
	afx_msg void OnDoubleclickedImproveImaGem();
	afx_msg void OnDoubleclickedImproveImaGood();
	afx_msg void OnImproveBtnCloseb();
	DECLARE_MESSAGE_MAP()
};

#endif
