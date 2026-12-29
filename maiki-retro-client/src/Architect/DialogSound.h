#if !defined(AFX_DIALOGSOUND_H__95BA5E65_0E65_48CB_AA6B_9CAAE767591E__INCLUDED_)
#define AFX_DIALOGSOUND_H__95BA5E65_0E65_48CB_AA6B_9CAAE767591E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogSound : public CDialog
{
public:
	CDialogSound(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SOUND };
	CString	m_strSound;
	CString	m_strVolume;
	CString	m_strRange;
	BOOL	m_bSound;
	UINT	m_uInterval;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonLoadsound();
	afx_msg void OnButtonPlayer();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditVolume();
	afx_msg void OnChangeEditRange();
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonDel();
	afx_msg void OnCheckSound();
	afx_msg void OnButtonAddmusic();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()
private:
	void OnOpenSound();
};

#endif
