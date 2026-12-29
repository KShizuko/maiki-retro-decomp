#include "stdafx.h"
#include "Puzzle.h"
#include "DialogCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogCtrl::CDialogCtrl(CWnd* pParent )
	: CDialog(CDialogCtrl::IDD, pParent)
{
}


void CDialogCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogCtrl, CDialog)
END_MESSAGE_MAP()
