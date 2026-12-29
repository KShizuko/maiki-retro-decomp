#include "stdafx.h"
#include "myshell.h"
#include "dlgroomlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgRoomLg::CDlgRoomLg(CWnd* pParent )
	: CDialog(CDlgRoomLg::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	g_obj91Sdk.Init();
}


void CDlgRoomLg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ROOMLG_BTN_RETURN, m_BtnReturn);
	DDX_Control(pDX, IDC_LIST_ROOMINFO, m_ListInfo);
}


BEGIN_MESSAGE_MAP(CDlgRoomLg, CDialog)
	ON_WM_MOVE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_ROOMLG_BTN_RETURN, OnRoomlgBtnReturn)
END_MESSAGE_MAP()

void CDlgRoomLg::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x ;
	m_Pnt.y = y ;
}
BOOL CDlgRoomLg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CRect rect ;
	CDlgRoomLg::GetWindowRect ( rect ) ;	
	m_BtnReturn.Init ( rect.left, rect .top, "Button540" );	
	
	m_ListInfo.Init(rect.left,rect.top);	
	m_ListInfo.SetFontColor(0xffffff);
	m_ListInfo.SetParentCob ( this ) ;
	
	return TRUE;

}

HBRUSH CDlgRoomLg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	
	return g_StockBrush ;
}

void CDlgRoomLg::Show()
{
	if ( m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
			"Dialog86",
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, 
				m_Pnt.x,
				m_Pnt.y );
			ShowAni->Show( 1, 
				m_Pnt.x+256,
				m_Pnt.y);
		}
		else 
			return ;

		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ListInfo.Show(m_Pnt.x ,m_Pnt.y);
		
	}
}

LRESULT CDlgRoomLg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			m_bShow = false ;
		}
		else
		{
			m_bShow = true ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
	}
	
	return CDialog::WindowProc(message, wParam, lParam);
	
}

void CDlgRoomLg::OnRoomlgBtnReturn() 
{
	g_obj91Sdk.EnterRoom(1020);
}
void CDlgRoomLg::SetParentWnd(CWnd *pParentWnd)
{
	m_ParentWnd = pParentWnd ;
}

void CDlgRoomLg::SetListInfo( )
{
	m_ListInfo.ResetContent();

	CString str;
	
	int nAmount = g_obj91Sdk.GetRoomInfoAmount();
	for( int i = 0; i < nAmount; ++i )
	{
		CGroupSummary* pInfo = g_obj91Sdk.GetRoomInfoList(i);
		if (pInfo)
		{
			str.Format("%s   %u    %u",pInfo->m_strGroupName.c_str(),
				pInfo->m_dwMemberTotal,pInfo->m_dwManager);

			m_ListInfo.InsertString(i,str); 
		}
	}
}


