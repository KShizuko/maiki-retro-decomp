#if !defined(AFX_DIALOGEFFECT_H__71B0948C_06CC_421C_A376_FD75738DFC5F__INCLUDED_)
#define AFX_DIALOGEFFECT_H__71B0948C_06CC_421C_A376_FD75738DFC5F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogEffect : public CDialog
{
public:
	CDialogEffect(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_MAP_EFFECT };
	CListBox	m_ctrlList;
	BOOL	m_bShow;
	DWORD	m_dwWidth;
	DWORD	m_dwHeight;
	float	m_fAngleX;
	float	m_fAngleY;
	float	m_fAngleZ;
	float	m_fScaleX;
	float	m_fScaleZ;
	float	m_fScaleY;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonFlash();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonModify();
	afx_msg void OnCheckShow();
	afx_msg void OnButtonDel();
	afx_msg void OnChangeEditAll();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()
public:
	void Flash();
};

#endif
