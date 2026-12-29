#if !defined(AFX_DIALOGSCENELAYER_H__E4C71F54_CF0A_455F_A01A_CD8C8923B37A__INCLUDED_)
#define AFX_DIALOGSCENELAYER_H__E4C71F54_CF0A_455F_A01A_CD8C8923B37A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogSceneLayer : public CDialog
{
public:
	CDialogSceneLayer(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SCENELAYER };
	CString	m_strXRate;
	CString	m_strYRate;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnButtonSetrate();
	afx_msg void OnButtonLoadpuzzle();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
public:
	void* m_pData;
public:
	void OnAddPuzzle();
};

#endif
