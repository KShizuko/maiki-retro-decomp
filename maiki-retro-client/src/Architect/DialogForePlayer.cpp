#include "stdafx.h"
#include "Architect.h"
#include "DialogForePlayer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogForePlayer::CDialogForePlayer(CWnd* pParent )
	: CDialog(CDialogForePlayer::IDD, pParent)
{
}


void CDialogForePlayer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogForePlayer, CDialog)
END_MESSAGE_MAP()

void CDialogForePlayer::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CDialogForePlayer::OnCancel() 
{
	return;
	CDialog::OnCancel();
}
