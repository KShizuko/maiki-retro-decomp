#if !defined(AFX_DLGGEMINLAY_H__F2F7A57B_DE0B_4448_8AE5_548D2EE87E0E__INCLUDED_)
#define AFX_DLGGEMINLAY_H__F2F7A57B_DE0B_4448_8AE5_548D2EE87E0E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgGemInlay : public CDialog
{
public:
	CDlgGemInlay(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_GEM };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	DECLARE_MESSAGE_MAP()
};

#endif
