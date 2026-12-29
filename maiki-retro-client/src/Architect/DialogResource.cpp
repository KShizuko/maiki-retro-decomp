#include "stdafx.h"
#include "Architect.h"

#include "DialogResource.h"
#include "ArchitectDlg.h"

#include "3dgamemap.h"
#include <map>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

std::map<DWORD, std::string> g_setResMap;
CDialogResource::CDialogResource(CWnd* pParent )
	: CDialog(CDialogResource::IDD, pParent)
{
	m_strSql = _T("");
}


void CDialogResource::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_RESOURCE_LIST, m_ResList);
	DDX_Text(pDX, IDC_EDIT_SQL, m_strSql);
}


BEGIN_MESSAGE_MAP(CDialogResource, CDialog)
	ON_BN_CLICKED(IDC_BTN_ADD, OnBtnAdd)
	ON_BN_CLICKED(IDC_BTN_CLEAR, OnBtnClear)
	ON_BN_CLICKED(IDC_BTN_SQL, OnBtnSql)
	ON_LBN_SELCHANGE(IDC_RESOURCE_LIST, OnSelchangeResourceList)
END_MESSAGE_MAP()

LRESULT CDialogResource::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_COMMAND) 
	{
		if (wParam == 1|| wParam == 2) 
		{
			return true;
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDialogResource::OnBtnAdd() 
{
	int nIndex = this->m_ResList.GetCurSel();
	
	if(nIndex < 0)
		return;
	
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_nMouseOperate = 21;

	CMyPos posWorld={0, 0};
	char strIndex[128];
	m_ResList.GetText(nIndex, strIndex);	
	
	sscanf (strIndex,"%s %d",&m_szResName,&m_idResTmp);
}

void CDialogResource::OnBtnClear() 
{
	extern CArchitectDlg* g_pDialog;
	
	g_pDialog->m_nMouseOperate = 22;	
}


void CDialogResource::LoadResIni()
{
	g_setResMap.clear();
	char szTitle[255];
	char szSubTitle[255];
	char szFile[]="Mapresource.ini";
	
	strcpy(szTitle, "资源信息");
	strcpy(szSubTitle, "模版数量");
	int nAmount;
	if(!IniDataGet(szFile, szTitle, szSubTitle, nAmount))
		return;

	for(int i=0;i<nAmount;i++)
	{
		sprintf (szTitle,"TMP%d",i);
		strcpy (szSubTitle, "NAME");

		char szName[32]="";
		IniStrGet(szFile, szTitle, szSubTitle, szName);
		strcpy (szSubTitle, "ID");
		int idTmp;
		IniDataGet (szFile,szTitle,szSubTitle,idTmp);

		char szInfo[64]="";
		sprintf(szInfo,"%s %d",szName,idTmp);
		m_ResList.InsertString(i, szInfo);		
		g_setResMap[idTmp] = szName;
	}
}

BOOL CDialogResource::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->LoadResIni ();
	m_strSql = _T("INSERT INTO cq_mapres VALUES(1000, %u, %u, %u);");
	this->UpdateData(false);
	return TRUE;
}

void CDialogResource::OnBtnSql() 
{
	this->UpdateData(true);
	char szTemp[1024];
	sprintf(szTemp, "%s\n", m_strSql);
	g_objGameMap.BuildMapResSql("res.sql", szTemp);
}

void CDialogResource::OnSelchangeResourceList() 
{
	int nIndex = this->m_ResList.GetCurSel();
	
	if(nIndex < 0)
		return;
	CString m_strIndex;
	m_ResList.GetText(nIndex, m_strIndex);	
	
	sscanf (m_strIndex,"%s %d",&m_szResName,&m_idResTmp);	
}
