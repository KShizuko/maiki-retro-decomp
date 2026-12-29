#include "stdafx.h"
#include "Architect.h"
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
	ON_WM_CREATE()
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDialogExit::PreCreateWindow(CREATESTRUCT& cs) 
{
	cs.dwExStyle = cs.dwExStyle =  WS_EX_TOPMOST;
	return CDialog::PreCreateWindow(cs);
}

BOOL CDialogExit::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	return TRUE;
}

int CDialogExit::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
		
	BringWindowToTop();
	return 0;
}

void CDialogExit::OnTimer(UINT nIDEvent) 
{
	CDialog::OnTimer(nIDEvent);
}
