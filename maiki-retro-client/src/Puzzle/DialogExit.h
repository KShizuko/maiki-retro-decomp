#if !defined(AFX_DIALOGEXIT_H__B7172D77_196F_4E40_9ED3_1EF57F81E58F__INCLUDED_)
#define AFX_DIALOGEXIT_H__B7172D77_196F_4E40_9ED3_1EF57F81E58F__INCLUDED_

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
