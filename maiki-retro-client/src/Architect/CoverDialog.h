#if !defined(AFX_COVERDIALOG_H__DC6F663F_C1DC_4E4F_92D1_79853058E609__INCLUDED_)
#define AFX_COVERDIALOG_H__DC6F663F_C1DC_4E4F_92D1_79853058E609__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

typedef struct
{
	char szDescribe[64];
	char szAniFile[_MAX_PATH];
	char szAniIndex[64];
}CoverInfo;

#include <vector>
using namespace std;
typedef vector<CoverInfo*> VECTOR_COVER;

#include "BaseFunc.h"
class CCoverDialog : public CDialog
{
public:
	CCoverDialog(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_COVER };
	CButton	m_CheckCover;
	CComboBox	m_ctrlCList;
	CListBox	m_ctrlList;
	CString	m_setFI;
	CString	m_strH;
	CString	m_strW;
	CString	m_strX;
	CString	m_strY;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonFlashlist();
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonHide();
	afx_msg void OnSelchangeListCover();
	afx_msg void OnChangeEditFrameinterval();
	afx_msg void OnChangeEditH();
	afx_msg void OnChangeEditW();
	afx_msg void OnChangeEditX();
	afx_msg void OnChangeEditY();
	afx_msg void OnButtonAdd();
	afx_msg void OnCheckCover();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()
public:
	VECTOR_COVER m_setCover;
	DWORD m_dwTimeBegin;	
	int m_nX, m_nY, m_nW, m_nH;
	DWORD m_dwFrameIntercal;
	void FlashList();
};

#endif
