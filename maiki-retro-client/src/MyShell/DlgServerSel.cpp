#include "stdafx.h"
#include "myshell.h"
#include "DlgServerSel.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgServerSel::CDlgServerSel(CWnd* pParent )
	: CDialog(CDlgServerSel::IDD, pParent)
{
}


void CDlgServerSel::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgServerSel, CDialog)
END_MESSAGE_MAP()
