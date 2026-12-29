#include "stdafx.h"
#include "myshell.h"
#include "DlgQGood.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQGood::CDlgQGood(CWnd* pParent )
	: CDialog(CDlgQGood::IDD, pParent)
{
	m_bShow = false;
	m_Pnt = CPoint( 0,0 );
}


void CDlgQGood::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgQGood, CDialog)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

void CDlgQGood::Show()
{
	
}

LRESULT CDlgQGood::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
		if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}

	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgQGood::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgQGood::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	return TRUE;
}
