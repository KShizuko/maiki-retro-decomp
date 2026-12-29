#include "stdafx.h"
#include "Architect.h"
#include "ArchitectDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CArchitectApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CArchitectApp::CArchitectApp()
{
}

CArchitectApp theApp;

CArchitectDlg* g_pDialog;
BOOL CArchitectApp::InitInstance()
{
	AfxEnableControlContainer();

#ifdef _AFXDLL
	Enable3dControls();
#else
	Enable3dControlsStatic();
#endif

	CArchitectDlg dlg;
	m_pMainWnd = &dlg;
	g_pDialog = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
	}
	else if (nResponse == IDCANCEL)
	{
	}

	return TRUE;
}
