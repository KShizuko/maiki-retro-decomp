#if !defined(AFX_DIALOGNEW_H__485BEA1B_D0EC_4F9C_A39B_1DF14DB449B4__INCLUDED_)
#define AFX_DIALOGNEW_H__485BEA1B_D0EC_4F9C_A39B_1DF14DB449B4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogNew : public CDialog
{
public:
	CDialogNew(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_NEW };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	DECLARE_MESSAGE_MAP()
};

#endif
