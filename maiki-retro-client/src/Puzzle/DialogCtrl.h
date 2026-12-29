#if !defined(AFX_DIALOGCTRL_H__28B127DE_0214_4F68_99A1_0765E775B619__INCLUDED_)
#define AFX_DIALOGCTRL_H__28B127DE_0214_4F68_99A1_0765E775B619__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogCtrl : public CDialog
{
public:
	CDialogCtrl(CWnd* pParent = NULL);
	virtual ~CDialogCtrl(){;}
	enum { IDD = IDD_DIALOG_CTRL };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	DECLARE_MESSAGE_MAP()
};

#endif
