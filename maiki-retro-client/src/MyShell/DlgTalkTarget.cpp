#include "stdafx.h"
#include "myshell.h"
#include "DlgTalkTarget.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTalkTarget::CDlgTalkTarget(CWnd* pParent )
	: CDialog(CDlgTalkTarget::IDD, pParent)
{
	m_Pnt = CPoint(0,0);
	m_bLoad = false;
	m_bShow = false;
}


void CDlgTalkTarget::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TALKTARGET, m_ListBox);
}


BEGIN_MESSAGE_MAP(CDlgTalkTarget, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

LRESULT CDlgTalkTarget::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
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
			m_ListBox.SetFocus () ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTalkTarget::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}

BOOL CDlgTalkTarget::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgTalkTarget::GetWindowRect ( rect ) ;
	
	if ( ! ( m_ListBox.Init ( rect.left, rect.top, NULL, 1 ) ) )
		return false ;
	m_ListBox.SetFontColor ( 0xffff00 ) ;
	
	m_bLoad = true ;
	return TRUE;
}

void CDlgTalkTarget::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x;
	m_Pnt.y = y;
}

void CDlgTalkTarget::Show()
{
	if ( m_bLoad && m_bShow )
	{
		CRect rect;
		CDlgTalkTarget::GetWindowRect(rect);
		int nTop = m_Pnt.y - ( rect.Height() > 0 ? 0 : CMyBitmap::GetFontSize () + 4 ) ;
		CMyBitmap::ShowBlock(m_Pnt.x-2,nTop-2,m_Pnt.x + rect.Width() + 2,m_Pnt.y + rect.Height(),0xffb08a48);
		CMyBitmap::ShowBlock(m_Pnt.x-1,nTop-1,m_Pnt.x + rect.Width() + 1,m_Pnt.y + rect.Height() - 1,0xff0a1218);
		m_ListBox.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
}
