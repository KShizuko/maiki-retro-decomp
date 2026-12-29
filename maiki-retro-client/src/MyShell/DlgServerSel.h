#if !defined(AFX_DLGSERVERSEL_H__B21C91C1_0E7F_4867_951B_16D063355696__INCLUDED_)
#define AFX_DLGSERVERSEL_H__B21C91C1_0E7F_4867_951B_16D063355696__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgServerSel : public CDialog
{
public:
	CDlgServerSel(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SERVER };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	DECLARE_MESSAGE_MAP()
};

#endif
