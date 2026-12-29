#include <fvec.h>

#include "stdafx.h"
#include "Architect.h"
#include "CoverDialog.h"
#include "BaseFunc.h"
#include "ArchitectDlg.h"
#include "2DMapCoverObj.h"
#include "3DGameMap.h"
#include "InteractiveLayer.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CCoverDialog::CCoverDialog(CWnd* pParent )
	: CDialog(CCoverDialog::IDD, pParent)
{
	m_setFI = _T("");
	m_strH = _T("");
	m_strW = _T("");
	m_strX = _T("");
	m_strY = _T("");
}


void CCoverDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_COVER, m_CheckCover);
	DDX_Control(pDX, IDC_COMBO_SHOWWAY, m_ctrlCList);
	DDX_Control(pDX, IDC_LIST_COVER, m_ctrlList);
	DDX_Text(pDX, IDC_EDIT_FRAMEINTERVAL, m_setFI);
	DDX_Text(pDX, IDC_EDIT_H, m_strH);
	DDX_Text(pDX, IDC_EDIT_W, m_strW);
	DDX_Text(pDX, IDC_EDIT_X, m_strX);
	DDX_Text(pDX, IDC_EDIT_Y, m_strY);
}


BEGIN_MESSAGE_MAP(CCoverDialog, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_FLASHLIST, OnButtonFlashlist)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_HIDE, OnButtonHide)
	ON_LBN_SELCHANGE(IDC_LIST_COVER, OnSelchangeListCover)
	ON_EN_CHANGE(IDC_EDIT_FRAMEINTERVAL, OnChangeEditFrameinterval)
	ON_EN_CHANGE(IDC_EDIT_H, OnChangeEditH)
	ON_EN_CHANGE(IDC_EDIT_W, OnChangeEditW)
	ON_EN_CHANGE(IDC_EDIT_X, OnChangeEditX)
	ON_EN_CHANGE(IDC_EDIT_Y, OnChangeEditY)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_CHECK_COVER, OnCheckCover)
END_MESSAGE_MAP()

void CCoverDialog::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CCoverDialog::OnCancel() 
{
	return;
	CDialog::OnCancel();
}

void CCoverDialog::FlashList()
{
	int nAmount = m_setCover.size();
	int i = 0;
	for(i = 0; i < nAmount; i ++)
	{
		CoverInfo* pInfo = m_setCover[i];
		SAFE_DELETE(pInfo);
	}
	m_setCover.clear();	
	m_ctrlList.ResetContent();
	const char szIniFile[] = "map.ini";
	char szTitle[64];
	char szSubTitle[64];
	
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "CoverAmount");
	nAmount = 0;
	if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nAmount))
		return;
	int nCounter = 0;	
	for(i = 0; i < nAmount; i ++)
	{	
		CoverInfo infoCover;
		sprintf(szTitle, "Cover%d", i);
		strcpy(szSubTitle, "Describe");
		if(!::IniStrGet(szIniFile, szTitle, szSubTitle, infoCover.szDescribe))
			continue;

		strcpy(szSubTitle, "AniFile");
		if(!::IniStrGet(szIniFile, szTitle, szSubTitle, infoCover.szAniFile))
			continue;

		strcpy(szSubTitle, "AniTitle");
		if(!::IniStrGet(szIniFile, szTitle, szSubTitle, infoCover.szAniIndex))
			continue;

		CoverInfo* pInfo = new CoverInfo;
		MYASSERT(pInfo);
		memcpy(pInfo, &infoCover, sizeof(CoverInfo));
		m_setCover.push_back(pInfo);
		m_ctrlList.InsertString(nCounter, pInfo->szDescribe);
		nCounter ++;
	}
}

void CCoverDialog::OnButtonFlashlist() 
{
	this->FlashList();
}

void CCoverDialog::OnClose() 
{
	int nAmount = m_setCover.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CoverInfo* pInfo = m_setCover[i];
		SAFE_DELETE(pInfo);
	}
	m_setCover.clear();

	CDialog::OnClose();
}

BOOL CCoverDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->FlashList();
	this->m_setFI = "100";
	this->m_strW = "2";
	this->m_strH = "2";
	this->m_strX = "0";
	this->m_strY = "0";
	this->UpdateData(false);
	m_nX = 0;
	m_nY = 0;
	m_nW = 2;
	m_nH = 2;
	m_dwFrameIntercal = 100;
	m_ctrlCList.InsertString(0, "普通模式");
	m_ctrlCList.InsertString(1, "叠加模式");
	m_ctrlCList.SetCurSel(0);

	return TRUE;
}

void CCoverDialog::OnButtonHide() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_bCover = false;
	g_pDialog->UpdateData(false);
	this->ShowWindow(SW_HIDE);
}

void CCoverDialog::OnSelchangeListCover() 
{
	m_dwTimeBegin = ::TimeGet();
}

void CCoverDialog::OnChangeEditFrameinterval() 
{
	this->UpdateData();
	m_dwFrameIntercal = atoi(m_setFI);	
}

void CCoverDialog::OnChangeEditH() 
{
	this->UpdateData();
	m_nH = atoi(m_strH);
}

void CCoverDialog::OnChangeEditW() 
{
	this->UpdateData();
	m_nW = atoi(m_strW);	
}

void CCoverDialog::OnChangeEditX() 
{
	this->UpdateData();
	m_nX = atoi(m_strX);	
}

void CCoverDialog::OnChangeEditY() 
{
	this->UpdateData();
	m_nY = atoi(m_strY);	
}

void CCoverDialog::OnButtonAdd() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_dwWidth		= m_nW;
	g_pDialog->m_dwHeight		= m_nH;

	int nIndex = this->m_ctrlList.GetCurSel();
	if((nIndex < 0) || (nIndex >= m_setCover.size()))
		return;
	CoverInfo* pInfo = m_setCover[nIndex];
	if(!pInfo)
		return;

	g_pDialog->m_bCover = false;
	g_pDialog->UpdateData(false);
	g_pDialog->m_nMouseOperate = 7;
	
	C2DMapCoverObj* pObj = C2DMapCoverObj::CreateNew(pInfo->szAniFile, pInfo->szAniIndex);
	MYASSERT(pObj);

	CMyPos posOffset;
	posOffset.x = m_nX;
	posOffset.y = m_nY;
	pObj->SetOffset(posOffset);
	CMySize infoSize;
	infoSize.iHeight = m_nH;
	infoSize.iWidth = m_nW;
	pObj->SetBase(infoSize);
	nIndex = this->m_ctrlCList.GetCurSel();
	if(nIndex == 1)
		pObj->SetShowWay(_SHOWWAY_ADDITIVE);
	else
		pObj->SetShowWay(_SHOWWAY_NORMAL);
	pObj->SetFrameInterval(this->m_dwFrameIntercal);	
	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	MYASSERT(pLayer);
	pLayer->AddMapObj(pObj);
	g_pDialog->m_p2DMapCoverObj = pObj;
}

void CCoverDialog::OnCheckCover() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_bCoverMasked	= (0 != m_CheckCover.GetCheck());
}

BOOL CCoverDialog::PreTranslateMessage(MSG* pMsg) 
{
	return CDialog::PreTranslateMessage(pMsg);
}
