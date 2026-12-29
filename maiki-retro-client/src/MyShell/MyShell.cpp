#include "stdafx.h"
#include "MyShell.h"
#include "GameDataset.h"
#include "3droledata.h"
#include "BkWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CMyShellApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

char	g_strControlAni[32] ;
char	g_strMagicAni[32] ;
BOOL	g_bPickUp ;
BOOL	g_bMouseMoveIn ;
CBrush  g_StockBrush;

CMyShellApp::CMyShellApp()
{
	strcpy ( g_strControlAni, "ani/Control.Ani" ) ;
	strcpy ( g_strMagicAni, "ani/Magic.Ani" ) ;
	g_bPickUp = false ;
	g_bMouseMoveIn = false ;
}

CMyShellApp theApp;

CBkWnd *g_pBkWnd = NULL ;

BOOL CMyShellApp::InitInstance()
{
	AfxEnableControlContainer();

	g_objGameDataSet.Init();
	
#ifndef _DEBUG
	if (strcmp(this->m_lpCmdLine, "blacknull") != 0)
	{
		::MessageBox ( NULL, g_objGameDataSet.GetStr ( 10047 ), g_objGameDataSet.GetStr ( 10017 ), MB_OK|MB_ICONERROR ) ;
		return false;
	}
#endif
	
#ifdef _AFXDLL
	Enable3dControls();
#else
	Enable3dControlsStatic();
#endif

	
	g_StockBrush.CreateStockObject( NULL_BRUSH );
	g_pBkWnd = new CBkWnd ;
	m_pMainWnd = g_pBkWnd ;

	g_pBkWnd->Create() ;
	g_pBkWnd->ShowWindow( SW_SHOW ) ;
	g_pBkWnd->SetWindowText( (char*)g_objGameDataSet.GetStr(10375) ) ;
	::SetWindowPos(g_pBkWnd->m_hWnd, HWND_TOPMOST,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
	::SetWindowPos(g_pBkWnd->m_hWnd, HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
	
	return TRUE;
}

const char* CMyShellApp::StringChange(const char *strText, BYTE btType)
{
	CString strTemp;
	strTemp = strText ;
	switch ( btType )
	{
	case 0:
		strTemp.Replace ( "\\t", "\t" ) ;
		strTemp.Replace ( "\\n", "\n" ) ;
		strcpy( ( char* )strText, strTemp ) ;
		break ;
	case 1:
		if ( -1 == strTemp.Find ( "~" ) )
			return strText ;
		strTemp.Replace ( "~", " " ) ;
		strcpy ( ( char* ) strText, strTemp ) ;
		break ;
	case 2:
		{
			int nLen = strlen ( strText ) ;
			if ( nLen > 3 && nLen < 7 )
					strTemp.Insert ( nLen - 3, ',' ) ;
			else if ( nLen >= 7 )
			{
				strTemp.Insert ( nLen - 6, ',' ) ;
				strTemp.Insert ( nLen - 2, ',' ) ;
			}
			strcpy ( ( char* ) strText, strTemp ) ;
		}
		break ;
	}
	
	return strText ;
}

BOOL CMyShellApp::OnIdle(LONG lCount) 
{
	static DWORD timeLoop	=0;
	DWORD timeNow	=::TimeGet();
	if (timeNow < timeLoop+30 && timeNow != timeLoop)
	{
		::Sleep( timeLoop + 30 - timeNow ) ;
	}
	else
	{
		timeLoop	=::TimeGet();
		g_pBkWnd->m_MyShellDlg.OnTimer( 1 ) ;
	}
	return TRUE ;
}

int CMyShellApp::ExitInstance() 
{
	if(g_pBkWnd !=NULL)
	{
		g_pBkWnd->DestroyWindow();
		delete g_pBkWnd;
	}
	return CWinApp::ExitInstance();
}
