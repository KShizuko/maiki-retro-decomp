#if !defined(AFX_CDialogResource_H__B788A3AB_7CD9_44B5_B77D_37557A9A33A4__INCLUDED_)
#define AFX_CDialogResource_H__B788A3AB_7CD9_44B5_B77D_37557A9A33A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogResource : public CDialog
{
public:
	CDialogResource(CWnd* pParent = NULL);
	void LoadResIni();
	
	char m_szResName[32];
	DWORD m_idResTmp;
	enum { IDD = IDD_DIALOG_RESOURCE };
	CListBox	m_ResList;
	CString	m_strSql;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnAdd();
	afx_msg void OnBtnClear();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSql();
	afx_msg void OnSelchangeResourceList();
	DECLARE_MESSAGE_MAP()
};

#endif
