#include "stdafx.h"
#include "TerrainEffectEditor.h"
#include "TerrainEffectEditorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CTerrainEffectEditorApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CTerrainEffectEditorApp::CTerrainEffectEditorApp()
{
}

CTerrainEffectEditorApp theApp;

BOOL CTerrainEffectEditorApp::InitInstance()
{
	AfxEnableControlContainer();

	CTerrainEffectEditorDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
	}
	else if (nResponse == IDCANCEL)
	{
	}

	return FALSE;
}
