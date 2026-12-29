#if !defined(AFX_DLGCOVERLIST_H__E496A07C_D4F2_4879_9048_05AA18BB9DDF__INCLUDED_)
#define AFX_DLGCOVERLIST_H__E496A07C_D4F2_4879_9048_05AA18BB9DDF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgCoverList : public CDialog
{
public:
	CDlgCoverList(CWnd* pParent = NULL);
	void SetCoverList();
	enum { IDD = IDD_DIALOG_COVERLIST };
	CListBox	m_CoverList;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnButtonReset();
	afx_msg void OnButtonLookon();
	afx_msg void OnDblclkListCover();
	DECLARE_MESSAGE_MAP()
};

#endif
