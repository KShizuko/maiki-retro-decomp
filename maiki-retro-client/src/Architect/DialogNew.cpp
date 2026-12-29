#include "stdafx.h"
#include "Architect.h"
#include "DialogNew.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogNew::CDialogNew(CWnd* pParent )
	: CDialog(CDialogNew::IDD, pParent)
{
}


void CDialogNew::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogNew, CDialog)
END_MESSAGE_MAP()

void CDialogNew::OnOK() 
{
	CDialog::OnOK();
}
