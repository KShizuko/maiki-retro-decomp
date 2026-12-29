#if !defined(AFX_DIALOGEXIT_H__C656DE83_2955_4FED_AEA7_78C701750F58__INCLUDED_)
#define AFX_DIALOGEXIT_H__C656DE83_2955_4FED_AEA7_78C701750F58__INCLUDED_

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

protected:

	DECLARE_MESSAGE_MAP()
};

#endif
