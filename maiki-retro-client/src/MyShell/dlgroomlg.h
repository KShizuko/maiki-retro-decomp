#if !defined(AFX_DLGROOMLG_H__BBB177FD_E6FB_49BF_8F35_E07AE832FF60__INCLUDED_)
#define AFX_DLGROOMLG_H__BBB177FD_E6FB_49BF_8F35_E07AE832FF60__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"

class CDlgRoomLg : public CDialog
{
public:
	CDlgRoomLg(CWnd* pParent = NULL);
	void	SetParentWnd( CWnd* pParentWnd );
	void SetListInfo();
	
	void	Show ();
	LONG	m_bShow ;
	
	enum { IDD = IDD_DIALOG_ROOMLG };
private:
	CPoint		m_Pnt ;
	CWnd*		m_ParentWnd ;
public:
	CMyButton	m_BtnReturn;
	CMyList		m_ListInfo;
	
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnMove(int x, int y);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnRoomlgBtnReturn();
	DECLARE_MESSAGE_MAP()
};

#endif
