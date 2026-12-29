#include "stdafx.h"
#include "myshell.h"
#include "DlgGemInlay.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgGemInlay::CDlgGemInlay(CWnd* pParent )
	: CDialog(CDlgGemInlay::IDD, pParent)
{
}


void CDlgGemInlay::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgGemInlay, CDialog)
END_MESSAGE_MAP()
