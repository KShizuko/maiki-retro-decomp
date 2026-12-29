#if !defined(AFX_DIALOGEXIT_H__C0637360_15F2_4A84_9EBE_9E0BD53116F1__INCLUDED_)
#define AFX_DIALOGEXIT_H__C0637360_15F2_4A84_9EBE_9E0BD53116F1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogExit : public CDialog
{
public:
	CDialogExit(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_EXIT };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

protected:

	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_MESSAGE_MAP()
};

#endif
