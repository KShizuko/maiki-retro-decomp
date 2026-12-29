#if !defined(AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_)
#define AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyStatic.h"
#include "MyImage.h"

class CDlgQuery_Role : public CDialog
{
public:
	void Show ( int xPos, int yPos );
	CDlgQuery_Role(CWnd* pParent = NULL);
	void SetRoleInfo () ;

private:
	CPoint	m_DlgPnt ;
	int		m_nShowType ;
public:
	enum { IDD = IDD_DIALOG_QUERY_ROLE };
	CMyStatic	m_StaPotential;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStrong;
	CMyStatic	m_StaSmart;
	CMyStatic	m_StaPk;
	CMyStatic	m_StaLev;
	CMyStatic	m_StaHa;
	CMyStatic	m_StaFere;
	CMyStatic	m_StaFamor;
	CMyStatic	m_StaEnergy;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
