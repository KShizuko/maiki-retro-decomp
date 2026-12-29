#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup.h"

#include "hero.h"
#include "NetMsg.h"
#include "Role.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
	#define DXSetSoundVolume
	#define DXSetMusicVolume
#endif

CDlgSetup::CDlgSetup(CWnd* pParent )
	: CDialog(CDlgSetup::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nScreenMode = 0 ;
	m_nInterface = 0 ;
}


void CDlgSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SETUP_BTN_RELOGIN, m_SetupBtnRelogin);
	DDX_Control(pDX, IDC_SETUP_BTN_OTHER, m_SetupBtnChat);
	DDX_Control(pDX, IDC_SETUP_BTN_MUSIC, m_SetupBtnMusic);
	DDX_Control(pDX, IDC_SETUP_BTN_RETURN, m_SetupBtnReturn);
	DDX_Control(pDX, IDC_SETUP_BTN_GRAPH, m_SetupBtnGraph);
	DDX_Control(pDX, IDC_SETUP_BTN_HOTKEY, m_SetupBtnHotkey);
	DDX_Control(pDX, IDC_SETUP_BTN_EXIT, m_SetupBtnExit);
	DDX_Control(pDX, IDC_SETUP_BTN_DELETE, m_SetupBtnDelete);
}


BEGIN_MESSAGE_MAP(CDlgSetup, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_SETUP_BTN_EXIT, OnSetupBtnExit)
	ON_BN_CLICKED(IDC_SETUP_BTN_DELETE, OnSetupBtnDelete)
	ON_BN_CLICKED(IDC_SETUP_BTN_HOTKEY, OnSetupBtnHotkey)
	ON_BN_CLICKED(IDC_SETUP_BTN_OTHER, OnSetupBtnOther)
	ON_BN_CLICKED(IDC_SETUP_BTN_MUSIC, OnSetupBtnMusic)
	ON_BN_CLICKED(IDC_SETUP_BTN_RETURN, OnSetupBtnReturn)
	ON_BN_CLICKED(IDC_SETUP_BTN_GRAPH, OnSetupBtnGraph)
	ON_BN_CLICKED(IDC_SETUP_BTN_RELOGIN, OnSetupBtnRelogin)
END_MESSAGE_MAP()

LRESULT CDlgSetup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			m_bShow = false ;
			DXPlaySound ( "Sound/window_close.wav" ) ;			
		}
		else
		{
			m_bShow = true ;
			DXPlaySound ( "Sound/Open.wav" ) ;
			ProcessCheck(0);
			m_SetupBtnGraph.SetCheckValue(1);			
			SetScreenMode(m_nScreenMode);
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgSetup::OnSetupBtnExit () ;
			return true ;
		}

	}
	else if ( message == WM_HSCROLL )
	{
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgSetup::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	
	return g_StockBrush ;
}

BOOL CDlgSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgSetup::GetWindowRect ( rect ) ;

	m_DlgGraph.Create(IDD_DIALOG_SETUP_GRAPH,this);
	m_DlgGraph.ShowWindow(SW_SHOW);
	m_DlgGraph.EnableWindow(false);

	m_DlgMusic.Create(IDD_DIALOG_SETUP_MUSIC,this);
	m_DlgMusic.ShowWindow(SW_SHOW);
	m_DlgMusic.EnableWindow(false);
	
	m_DlgSChat.Create(IDD_DIALOG_SETUP_CHAT,this);
	m_DlgSChat.ShowWindow(SW_SHOW);
	m_DlgSChat.EnableWindow(false);
	
	m_DlgHotkey.Create(IDD_DIALOG_SETUP_HOTKEY,this);
	m_DlgHotkey.ShowWindow(SW_SHOW);
	m_DlgHotkey.EnableWindow(false);
	m_SetupBtnExit.Init ( rect.left, rect.top, "Button103" );
	m_SetupBtnDelete.Init ( rect.left, rect.top, "Button102" );
	m_SetupBtnReturn.Init ( rect.left, rect.top, "Button540" );
	m_SetupBtnRelogin.Init( rect.left, rect.top, "Button104" );
	
	m_SetupBtnGraph.Init ( rect.left, rect.top, "Button1014", 2 ) ;
	m_SetupBtnMusic.Init ( rect.left, rect.top, "Button1015", 2 ) ;
	m_SetupBtnHotkey.Init ( rect.left, rect.top, "Button107", 2 );
	m_SetupBtnChat.Init ( rect.left, rect.top, "Button108", 2 );

	m_SetupBtnGraph.SetCheckValue(1);
	return TRUE;
}

void CDlgSetup::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x ;
	m_Pnt.y = y ;
}

void CDlgSetup::Show()
{
	if ( m_bShow ) 
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog10",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			if (m_nScreenMode == 3 && m_DlgSChat.m_nChatSetMode == 2)
			{
				ShowAni->Show ( 5,
					m_Pnt.x,
					m_Pnt.y ) ;
			}
			else
				ShowAni->Show ( m_nScreenMode,
					m_Pnt.x,
					m_Pnt.y ) ;
		}
		else 
			return ;

		m_SetupBtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnDelete.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnReturn.Show ( m_Pnt.x, m_Pnt.y );
		m_SetupBtnRelogin.Show( m_Pnt.x,m_Pnt.y);
		m_SetupBtnGraph.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnMusic.Show ( m_Pnt.x , m_Pnt.y ) ;
		m_SetupBtnHotkey.Show ( m_Pnt.x , m_Pnt.y ) ;
		m_SetupBtnChat.Show ( m_Pnt.x , m_Pnt.y ) ;

		switch(m_nScreenMode)
		{
		case 0:
			m_DlgGraph.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 1:
			m_DlgMusic.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 2:
			m_DlgHotkey.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 3:
			m_DlgSChat.Show(m_Pnt.x,m_Pnt.y);
			break;
		}
	}
}


void CDlgSetup::OnSetupBtnExit() 
{
	DXPlaySound ( "Sound/Dlg_Ok.wav" ) ;
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT ) ;	
}


void CDlgSetup::OnSetupBtnDelete() 
{
	DXPlaySound ( "Sound/Exit_Ok.wav" ) ;
	if ( IDOK == this->MessageBox ( CMyShellApp::StringChange ( g_objGameDataSet.GetStr ( 10042 ) ), g_objGameDataSet.GetStr ( 10040 ) , MB_OKCANCEL|MB_ICONWARNING ) )
	{
		if ( IDOK == this->MessageBox ( g_objGameDataSet.GetStr ( 10043 ), g_objGameDataSet.GetStr ( 10040 ), MB_OKCANCEL|MB_ICONWARNING ) )
		{
			char szFullFilePath[_MAX_PATH];
			sprintf(szFullFilePath, "LOG\\%s\\%s\\setup.ini", g_szServerName, g_objHero.GetName());
			::DeleteFile(szFullFilePath);
			
			g_objHero.DeleteRole();		
		}
		CDlgSetup::OnSetupBtnReturn ( ) ;
	}
}

void CDlgSetup::Exit()
{
	this->OnSetupBtnReturn () ;
}

void CDlgSetup::OnSetupBtnMusic() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	CDlgSetup::ProcessCheck ( 1 ) ;
	m_SetupBtnMusic.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnHotkey() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	CDlgSetup::ProcessCheck ( 2 ) ;
	m_SetupBtnHotkey.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnOther() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	CDlgSetup::ProcessCheck ( 3 ) ;
	m_SetupBtnChat.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::ProcessCheck(int nCurMode)
{
	if ( nCurMode != m_nScreenMode )
	{
		switch ( m_nScreenMode )
		{
		case 0:
			m_SetupBtnGraph.SetCheckValue ( 0 ) ;
			m_DlgGraph.EnableWindow(false);
			break ;
		case 1:
			m_SetupBtnMusic.SetCheckValue ( 0 ) ;
			m_DlgMusic.EnableWindow(false);
			break ;
		case 2:
			m_SetupBtnHotkey.SetCheckValue ( 0 ) ;
			m_DlgHotkey.EnableWindow(false);
			break ;
		case 3:
			m_SetupBtnChat.SetCheckValue ( 0 ) ;
			m_DlgSChat.EnableWindow(false);
			break ;
		}
	}

	m_nScreenMode = nCurMode ;
}

void CDlgSetup::OnSetupBtnReturn() 
{
	DXPlaySound("Sound/window_close.wav");
	CDlgSetup::EnableWindow(false);
}

void CDlgSetup::SetScreenMode(int mode)
{
	switch(mode) 
	{
	case 0:
		m_DlgGraph.EnableWindow(true);
		break;
	case 1:
		m_DlgMusic.EnableWindow(true);
		break;
	case 2:
		m_DlgHotkey.EnableWindow(true);
		break;
	case 3:
		m_DlgSChat.EnableWindow(true);
		break;
	default:
		break;
	}
}

void CDlgSetup::OnResourceLose()
{

}

void CDlgSetup::OnSetupBtnGraph() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	ProcessCheck(0);
	m_SetupBtnGraph.SetCheckValue(1);
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnRelogin() 
{
	DXPlaySound ( "Sound/Dlg_Ok.wav" ) ;
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT_LOGIN ) ;		
}
