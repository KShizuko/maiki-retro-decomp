#include "stdafx.h"
#include "TerrainEffectEditor.h"
#include "DialogExit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogExit::CDialogExit(CWnd* pParent )
	: CDialog(CDialogExit::IDD, pParent)
{
}


void CDialogExit::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogExit, CDialog)
END_MESSAGE_MAP()
