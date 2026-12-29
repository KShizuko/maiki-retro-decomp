#if !defined(AFX_DLGHERO_H__3914FDC7_2A27_4FBA_8FDC_68B717E8687D__INCLUDED_)
#define AFX_DLGHERO_H__3914FDC7_2A27_4FBA_8FDC_68B717E8687D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgHero : public CDialog
{
public:
	CDlgHero(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_HERO };
	CListBox	m_ctlLook;
	CListBox	m_ctlArmor;
	CListBox	m_ctlAction;
	CListBox	m_ctlWeapon;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeListWeapon();
	afx_msg void OnSelchangeListAction();
	afx_msg void OnSelchangeListArmor();
	afx_msg void OnButtonMan();
	afx_msg void OnButtonWoman();
	afx_msg void OnButtonNoweapon();
	virtual void OnCancel();
	DECLARE_MESSAGE_MAP()
private:
	void FlashAction();
};

#endif
