#include "stdafx.h"
#include "myshell.h"
#include "DlgBigmap.h"

#include "3dGameMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgBigmap::CDlgBigmap(CWnd* pParent )
	: CDialog(CDlgBigmap::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
}


void CDlgBigmap::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgBigmap, CDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_WM_MOVE()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

void CDlgBigmap::OnBtnClose() 
{
	DXPlaySound("Sound/window_close.wav");
	CDlgBigmap::EnableWindow(false);
}

void CDlgBigmap::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x;
	m_Pnt.y = y;
}

BOOL CDlgBigmap::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect;
	CDlgBigmap::GetWindowRect(rect);

	m_BtnClose.Init(rect.left, rect.top,"Button532");
	
	return TRUE;
}

void CDlgBigmap::Show()
{
	if (m_bShow)
	{

		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
			"Dialog531",
			EXIGENCE_IMMEDIATE ) ;
		
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y ) ;
			ShowAni->Show( 1, m_Pnt.x, m_Pnt.y + 256) ;
			ShowAni->Show( 2, m_Pnt.x + 128, m_Pnt.y + 256) ;
			ShowAni->Show( 3, m_Pnt.x + 256, m_Pnt.y ) ;
			ShowAni->Show( 4, m_Pnt.x + 512, m_Pnt.y ) ;
			ShowAni->Show( 5, m_Pnt.x + 512, m_Pnt.y + 128) ;
			ShowAni->Show( 6, m_Pnt.x + 256, m_Pnt.y + 256) ;
			ShowAni->Show( 7, m_Pnt.x + 384, m_Pnt.y + 256 ) ;
			ShowAni->Show( 8, m_Pnt.x + 512, m_Pnt.y + 256) ;
		}
		else
			return ;
		
		CMyPos posMap;
		posMap.x = m_Pnt.x + 8;
		posMap.y = m_Pnt.y + 7;
		CMySize sizeDlg;
		sizeDlg.iWidth = 512;
		sizeDlg.iHeight = 328;
		g_objGameMap.m_objRadar.ShowBigMap(posMap,g_objGameMap.GetIDDoc(),sizeDlg);
		
		ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
			"Dialog532",
			EXIGENCE_IMMEDIATE ) ;
		
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y ) ;
			ShowAni->Show( 1, m_Pnt.x + 256, m_Pnt.y ) ;
			ShowAni->Show( 2, m_Pnt.x , m_Pnt.y + 256) ;
			ShowAni->Show( 3, m_Pnt.x + 128, m_Pnt.y + 256) ;
			ShowAni->Show( 4, m_Pnt.x + 256, m_Pnt.y + 256) ;
			ShowAni->Show( 5, m_Pnt.x + 384, m_Pnt.y + 256) ;
			ShowAni->Show( 6, m_Pnt.x + 512, m_Pnt.y  ) ;
			ShowAni->Show( 7, m_Pnt.x + 512, m_Pnt.y + 128 ) ;
			ShowAni->Show( 8, m_Pnt.x + 512, m_Pnt.y + 256) ;
		}
		else
			return ;
		
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	}
}

LRESULT CDlgBigmap::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_ENABLE)
	{
		m_bShow = wParam;
		if(m_bShow)
			DXPlaySound("Sound/Open.wav");
		else
			DXPlaySound("Sound/window_close.wav");
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;		
		else if (wParam == 2)
		{
			CDlgBigmap::OnBtnClose();
			return true;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgBigmap::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{	
	pDC->SetBkMode ( TRANSPARENT ) ;	
	return g_StockBrush;
}
