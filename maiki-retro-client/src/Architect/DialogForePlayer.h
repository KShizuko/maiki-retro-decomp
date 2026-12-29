#if !defined(AFX_DIALOGFOREPLAYER_H__07454EAA_1D62_445D_AB1F_DFD0215B0891__INCLUDED_)
#define AFX_DIALOGFOREPLAYER_H__07454EAA_1D62_445D_AB1F_DFD0215B0891__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDialogForePlayer : public CDialog
{
public:
	CDialogForePlayer(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_FOREPLAY };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnOK();
	virtual void OnCancel();
	DECLARE_MESSAGE_MAP()
};

#endif
