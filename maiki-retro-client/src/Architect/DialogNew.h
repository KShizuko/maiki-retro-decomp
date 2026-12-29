#if !defined(AFX_DIALOGNEW_H__6B2DFBFF_2455_4927_8A69_A0A21B21BEE8__INCLUDED_)
#define AFX_DIALOGNEW_H__6B2DFBFF_2455_4927_8A69_A0A21B21BEE8__INCLUDED_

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

	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
};

#endif
