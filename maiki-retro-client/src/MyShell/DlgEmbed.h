#if !defined(AFX_DLGEMBED_H__806211B4_80E3_406D_9455_3CD1085724CC__INCLUDED_)
#define AFX_DLGEMBED_H__806211B4_80E3_406D_9455_3CD1085724CC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyImage.h"

class CDlgEmbed : public CDialog
{
public:
	void OnCloseB();
	void InsertMonster(OBJID idMonster);
	void SetPickUpState (  int nRealIcon );
	void Show();
	CDlgEmbed(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	CPoint				m_Pnt ;
	int					m_nRealIcon ;
	OBJID				m_GoodID ;
	OBJID				m_Gem1ID ;
	OBJID				m_MonsterID ;
	
	enum { IDD = IDD_DIALOG_EMBED };
	CMyImage	m_EmbedImaMonster;
	CMyButton	m_EmbedBtnCancel;
	CMyButton	m_EmbedBtnClose;
	CMyImage	m_EmbedImaGood;
	CMyImage	m_EmbedImaGem1;
	CMyButton	m_EmbedBtnEmbed;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnEmbedImaGood();
	afx_msg void OnEmbedClose();
	afx_msg void OnEmbedImaGem1();
	afx_msg void OnDoubleclickedEmbedImaGood();
	afx_msg void OnDoubleclickedEmbedImaGem1();
	afx_msg void OnEmbedBtnEmbed();
	afx_msg void OnDoubleclickedEmbedImaMonster();
	afx_msg void OnEmbedBtnCancel();
	DECLARE_MESSAGE_MAP()
};

#endif
