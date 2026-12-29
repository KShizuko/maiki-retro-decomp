#if !defined(AFX_DIALOGREGION_H__D52D8D42_0F52_4210_95CF_5CBF1AC258F9__INCLUDED_)
#define AFX_DIALOGREGION_H__D52D8D42_0F52_4210_95CF_5CBF1AC258F9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "2DMapRegion.h"

class CDialogRegion : public CDialog
{
public:
	CDialogRegion(CWnd* pParent = NULL);
	C2DMapRegion* m_pRegion;
	enum { IDD = IDD_DIALOG_REGION };
	CEdit	m_ctrlStr;
	DWORD	m_dwCx;
	DWORD	m_dwCy;
	DWORD	m_dwData0;
	DWORD	m_dwData1;
	DWORD	m_dwData2;
	DWORD	m_dwData3;
	DWORD	m_dwType;
	DWORD	m_dwX;
	DWORD	m_dwY;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnButtonAddnew();
	afx_msg void OnButtonSel();
	afx_msg void OnButtonModify();
	afx_msg void OnButtonDel();
	DECLARE_MESSAGE_MAP()
public:
	void SetRegion(C2DMapRegion* pRegion);

};

#endif
