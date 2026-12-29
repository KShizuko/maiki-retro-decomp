#include "stdafx.h"
#include "Architect.h"
#include "TerrainDialog.h"
#include "ArchitectDlg.h"
#include "3DGameMap.h"
#include "Interactivelayer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CTerrainDialog::CTerrainDialog(CWnd* pParent )
	: CDialog(CTerrainDialog::IDD, pParent)
{
}


void CTerrainDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
}


BEGIN_MESSAGE_MAP(CTerrainDialog, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_HIDE, OnButtonHide)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_FLASH, OnButtonFlash)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
END_MESSAGE_MAP()

void CTerrainDialog::OnCancel() 
{
	return;
	CDialog::OnCancel();
}

void CTerrainDialog::OnOK() 
{
	return;	
	CDialog::OnOK();
}

void CTerrainDialog::OnButtonHide() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_bTerrain = false;
	g_pDialog->UpdateData(false);
	this->ShowWindow(SW_HIDE);
}

void CTerrainDialog::FlashList()
{
	int nAmount = m_setTerrain.size();
	int i = 0;
	for(i = 0; i < nAmount; i ++)
	{
		TerrainInfo* pInfo = m_setTerrain[i];
		SAFE_DELETE(pInfo);
	}
	m_setTerrain.clear();	
	m_ctrlList.ResetContent();
	const char szIniFile[] = "map.ini";
	char szTitle[64];
	char szSubTitle[64];
	
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "TerrainObjAmount");
	nAmount = 0;
	if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nAmount))
		return;
	int nCounter = 0;	
	for(i = 0; i < nAmount; i ++)
	{	
		TerrainInfo infoTerain;
		sprintf(szTitle, "TerrainObj%d", i);
		strcpy(szSubTitle, "Describe");
		if(!::IniStrGet(szIniFile, szTitle, szSubTitle, infoTerain.szDescribe))
			continue;

		strcpy(szSubTitle, "DataFile");
		if(!::IniStrGet(szIniFile, szTitle, szSubTitle, infoTerain.szDataFile))
			continue;


		TerrainInfo* pInfo = new TerrainInfo;
		MYASSERT(pInfo);
		memcpy(pInfo, &infoTerain, sizeof(TerrainInfo));
		m_setTerrain.push_back(pInfo);
		m_ctrlList.InsertString(nCounter, pInfo->szDescribe);
		nCounter ++;
	}
}

void CTerrainDialog::OnDestroy() 
{
	CDialog::OnDestroy();
	
	int nAmount = m_setTerrain.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainInfo* pInfo = m_setTerrain[i];
		SAFE_DELETE(pInfo);
	}
	m_setTerrain.clear();
}

void CTerrainDialog::OnButtonFlash() 
{
	this->FlashList();
}


void CTerrainDialog::OnButtonAdd() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if((nIndex < 0) || (nIndex >= m_setTerrain.size()))
		return;
	TerrainInfo* pInfo = m_setTerrain[nIndex];
	if(!pInfo)
		return;

	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_bTerrain = false;
	g_pDialog->UpdateData(false);
	C2DMapTerrainObj* pObj = new C2DMapTerrainObj;
	MYASSERT(pObj);
	pObj->Load(pInfo->szDataFile);

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	MYASSERT(pLayer);
	pLayer->AddMapObj(pObj);
	g_pDialog->m_p2DMapTerrainObj = pObj;
	g_pDialog->m_nMouseOperate = 9;
}

BOOL CTerrainDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->FlashList();
	return TRUE;
}
