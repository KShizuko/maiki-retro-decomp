#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Graph.h"

#include "Hero.h"
#include "Role.h"
#include "3DGamemap.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSetup_Graph::CDlgSetup_Graph(CWnd* pParent )
	: CDialog(CDlgSetup_Graph::IDD, pParent)
{
	m_bShow = false;
	m_Pnt = CPoint( 0,0 );
}


void CDlgSetup_Graph::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHK_WEATHER, m_ChkWeather);
	DDX_Control(pDX, IDC_CHK_SHADOW, m_ChkShadow);
	DDX_Control(pDX, IDC_CHK_ROLENAME, m_ChkRoleName);
}


BEGIN_MESSAGE_MAP(CDlgSetup_Graph, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_CHK_ROLENAME, OnChkRolename)
	ON_BN_CLICKED(IDC_CHK_SHADOW, OnChkShadow)
	ON_BN_CLICKED(IDC_CHK_WEATHER, OnChkWeather)
END_MESSAGE_MAP()

LRESULT CDlgSetup_Graph::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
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

HBRUSH CDlgSetup_Graph::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgSetup_Graph::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgSetup_Graph::GetWindowRect ( rect ) ;
	m_ChkRoleName.Init(rect.left,rect.top,"Check190",2);
	m_ChkShadow.Init(rect.left,rect.top,"Check190",2);
	m_ChkWeather.Init(rect.left,rect.top,"Check190",2);
	m_ChkWeather.SetCheckValue(1);
	return TRUE;
}

void CDlgSetup_Graph::Show(int x, int y)
{
	if (m_bShow)
	{
		m_ChkRoleName.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ChkShadow.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ChkWeather.Show(m_Pnt.x+x,m_Pnt.y+y);
	}
}

void CDlgSetup_Graph::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	m_Pnt.x = x;
	m_Pnt.y = y;
}

void CDlgSetup_Graph::OnChkRolename() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	g_objGameMap.SetShowMapObjInfoFlag(m_ChkRoleName.GetCheckValue());
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_SETUP_SHIFT, m_ChkRoleName.GetCheckValue() ) ;
}

void CDlgSetup_Graph::OnChkShadow() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	if (m_ChkShadow.GetCheckValue()==1)
	{
		CRole::s_nShadowType = CRole::SHADOW_REAL ;			
	}
	else
	{
		CRole::s_nShadowType = CRole::SHADOW_NONE ;			
	}
}

void CDlgSetup_Graph::OnChkWeather() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	
}
