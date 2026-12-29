#if !defined(AFX_DIALOGSETVIEW_H__F5C29B8E_FDE4_45A9_B02D_4C3003E5CE3E__INCLUDED_)
#define AFX_DIALOGSETVIEW_H__F5C29B8E_FDE4_45A9_B02D_4C3003E5CE3E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogSetView : public CDialog
{
public:
	CDialogSetView(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SETVIEW };
	CComboBox	m_ctrlRegionShow;
	BOOL    m_bResource;
	BOOL	m_bMinMap;
	BOOL	m_bBgLimit;
	BOOL	m_bShowCell;
	BOOL	m_bShowMask;
	BOOL	m_bShowArea;
	BOOL	m_bShowAltitude;
	BOOL	m_bTerrainRange;
	BOOL	m_bSceneRange;
	BOOL	m_bCoverRange;
	BOOL	m_bScrInfo;
	BOOL	m_bScale2;
	BOOL	m_bScale16;
	BOOL	m_bScale4;
	BOOL	m_bScale8;
	BOOL	m_bExit;

	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	afx_msg void OnCheckMask();
	afx_msg void OnCheckArea();
	afx_msg void OnCheckAltitude();
	afx_msg void OnCheckExit();
	afx_msg void OnCheckMinmap();
	afx_msg void OnCheckLimit();
	afx_msg void OnCheckCell();
	afx_msg void OnCheckCoverrange();
	afx_msg void OnCheckTrange();
	afx_msg void OnCheckSceneRange();
	afx_msg void OnCheckScrinfo();
	afx_msg void OnCheckScale2();
	afx_msg void OnCheckScale4();
	afx_msg void OnCheckScale8();
	afx_msg void OnCheckScale16();
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckResource();
	DECLARE_MESSAGE_MAP()
};

#endif
