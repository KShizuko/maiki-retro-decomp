#if !defined(AFX_NEWPUZZLE_H__68AA5061_80D1_44A6_9DF0_C701B11619B0__INCLUDED_)
#define AFX_NEWPUZZLE_H__68AA5061_80D1_44A6_9DF0_C701B11619B0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CNewPuzzle : public CDialog
{
public:
	CNewPuzzle(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_NEWPUZZLE };
	CString	m_strH;
	CString	m_strW;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	afx_msg void OnChangeEditH();
	DECLARE_MESSAGE_MAP()
};

#endif
