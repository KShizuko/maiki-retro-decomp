#include "stdafx.h"
#include "Architect.h"
#include "DialogSound.h"
#include "NdSound.h"
#include "ArchitectDlg.h"
#include "3DGameMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogSound::CDialogSound(CWnd* pParent )
	: CDialog(CDialogSound::IDD, pParent)
{
	m_strSound = _T("");
	m_strVolume = _T("");
	m_strRange = _T("");
	m_bSound = FALSE;
	m_uInterval = 0;
}


void CDialogSound::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_SOUND_FILE, m_strSound);
	DDX_Text(pDX, IDC_EDIT_VOLUME, m_strVolume);
	DDX_Text(pDX, IDC_EDIT_RANGE, m_strRange);
	DDX_Check(pDX, IDC_CHECK_SOUND, m_bSound);
	DDX_Text(pDX, IDC_EDIT_INTERVAL, m_uInterval);
}


BEGIN_MESSAGE_MAP(CDialogSound, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_LOADSOUND, OnButtonLoadsound)
	ON_BN_CLICKED(IDC_BUTTON_PLAYER, OnButtonPlayer)
	ON_EN_CHANGE(IDC_EDIT_VOLUME, OnChangeEditVolume)
	ON_EN_CHANGE(IDC_EDIT_RANGE, OnChangeEditRange)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
	ON_BN_CLICKED(IDC_CHECK_SOUND, OnCheckSound)
	ON_BN_CLICKED(IDC_BUTTON_ADDMUSIC, OnButtonAddmusic)
END_MESSAGE_MAP()

void CDialogSound::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CDialogSound::OnCancel() 
{
	return;
	CDialog::OnCancel();
}
void CDialogSound::OnButtonLoadsound() 
{
	this->OnOpenSound();
}
void CDialogSound::OnOpenSound()
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

 	char szCurDir[_MAX_PATH];
	char szFileName[_MAX_PATH];
	GetCurrentDirectory(_MAX_PATH,szCurDir);
    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("声音文件\0*.WAV\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开声音文件"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
						 0, 0,
                         TEXT(".WAV"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetOpenFileName( &ofn ) )
		{
			return;
		}
	}
	catch(...)
	{
		
	}
	int nLen = strlen(szCurDir);
	for(int k = 0; k < _MAX_PATH-nLen-1; k++)
	{
		szFileName[k] =  strFileName[nLen+k+1];
	}
	m_strSound = szFileName;
	this->UpdateData(false);
}

void CDialogSound::OnButtonPlayer() 
{
	char szSound[_MAX_PATH];
	strcpy(szSound, m_strSound.GetBuffer(0));
	int nLen = strlen(szSound);
	if((szSound[nLen-3] == 'm' || szSound[nLen-3] == 'M') &&
		(szSound[nLen-2] == 'p' || szSound[nLen-2] == 'P') &&
		(szSound[nLen-1] == '3' || szSound[nLen-1] == '3'))
	{
		DXCloseMedia(szSound);
		DXPlayMedia(szSound);
	}
	else
	{
		DXCloseSound(szSound);
		DXPlaySound(szSound, 0, 0, 0, 0, atoi(m_strVolume.GetBuffer(0)));
	}
}

BOOL CDialogSound::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_strVolume = "100";
	m_strRange = "1000";
	m_bSound = true;
	CMapSound::s_bStroke = true;
	this->UpdateData(false);
	return TRUE;
}

void CDialogSound::OnChangeEditVolume() 
{
	this->UpdateData(true);
}

void CDialogSound::OnChangeEditRange() 
{
	this->UpdateData(true);
}

void CDialogSound::OnButtonAdd() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_iRange			= atoi(m_strRange.GetBuffer(0));
	g_pDialog->m_iVolume		= atoi(m_strVolume.GetBuffer(0));
	g_pDialog->m_uInterval		= m_uInterval;
	g_pDialog->m_StringBuffer	= m_strSound;

	g_pDialog->m_nMouseOperate = 11;
	CMyPos posWorld={0, 0};
	g_pDialog->m_pMapSound = CMapSound::CreateNew(posWorld, atoi(m_strRange.GetBuffer(0)), 
								atoi(m_strVolume.GetBuffer(0)), m_strSound.GetBuffer(0), m_uInterval);	
	g_objGameMap.AddInteractiveObj(g_pDialog->m_pMapSound);
	g_pDialog->m_pMapSound->Play();
}

void CDialogSound::OnButtonDel() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_nMouseOperate = 12;
}

void CDialogSound::OnCheckSound() 
{
	this->UpdateData(true);
	CMapSound::s_bStroke = m_bSound;
}

void CDialogSound::OnButtonAddmusic() 
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");
	
	char szCurDir[_MAX_PATH];
	char szFileName[_MAX_PATH];
	GetCurrentDirectory(_MAX_PATH,szCurDir);
    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
		TEXT("音乐文件\0*.MP3\0所有文件\0*.*\0\0"), NULL,
		0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
		TEXT("打开音乐文件"),
		OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
		0, 0,
		TEXT(".MP3"), 0, NULL, NULL };
	
	try
	{
		if( TRUE != GetOpenFileName( &ofn ) )
		{
			return;
		}
	}
	catch(...)
	{
		
	}
	int nLen = strlen(szCurDir);
	for(int k = 0; k < _MAX_PATH-nLen-1; k++)
	{
		szFileName[k] =  strFileName[nLen+k+1];
	}
	m_strSound = szFileName;
	this->UpdateData(false);	
}

BOOL CDialogSound::PreTranslateMessage(MSG* pMsg) 
{
	return CDialog::PreTranslateMessage(pMsg);
}
