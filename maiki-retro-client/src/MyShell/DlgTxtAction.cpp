#include "stdafx.h"
#include "myshell.h"
#include "DlgTxtAction.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTxtAction::CDlgTxtAction(CWnd* pParent )
	: CDialog(CDlgTxtAction::IDD, pParent)
{
	m_bLoad = false ;
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;		
}


void CDlgTxtAction::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TXTACTION, m_ListTxtAction);
}


BEGIN_MESSAGE_MAP(CDlgTxtAction, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

LRESULT CDlgTxtAction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_ENABLE)
	{
		if ( wParam == false )
		{
			m_bShow = false ;
		}
		else
		{
			m_bShow = true ;
			m_ListTxtAction.SetFocus () ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}	
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTxtAction::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CDlgTxtAction::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgTxtAction::GetWindowRect ( rect ) ;
	
	int nHeight = 10* (CMyBitmap::GetFontSize () + 4);
	CRect BRect;
	m_ListTxtAction.GetWindowRect(BRect);
	m_ListTxtAction.MoveWindow(0,0,BRect.Width(),nHeight);
	if ( ! ( m_ListTxtAction.Init ( rect.left, rect.top, NULL, 1 ) ) )
		return false ;
	m_ListTxtAction.SetFontColor ( 0xffff00 ) ;
	
	m_bLoad = true ;
	
	return TRUE;
}

void CDlgTxtAction::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x;
	m_Pnt.y = y;
}



void CDlgTxtAction::Show()
{
	if ( m_bLoad && m_bShow )
	{
		CRect rect;
		CDlgTxtAction::GetWindowRect(rect);
		CMyBitmap::ShowBlock(m_Pnt.x-2,m_Pnt.y-2,
			m_Pnt.x + rect.Width(),m_Pnt.y + rect.Height() + 55,0x4c000000);
		m_ListTxtAction.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}
