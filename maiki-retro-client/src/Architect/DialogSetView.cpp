#include "stdafx.h"
#include "Architect.h"
#include "DialogSetView.h"
#include "ArchitectDlg.h"
#include "2DMapSceneObj.h"
#include "3DGameMap.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CArchitectDlg* g_pDialog;

CDialogSetView::CDialogSetView(CWnd* pParent )
	: CDialog(CDialogSetView::IDD, pParent)
{
	m_bResource = FALSE;
	m_bMinMap = FALSE;
	m_bBgLimit = FALSE;
	m_bShowCell = FALSE;
	m_bShowMask = FALSE;
	m_bShowArea = FALSE;
	m_bShowAltitude = FALSE;
	m_bTerrainRange = FALSE;
	m_bSceneRange = FALSE;
	m_bCoverRange = FALSE;
	m_bScrInfo = TRUE;
	m_bScale2 = FALSE;
	m_bScale16 = FALSE;
	m_bScale4 = FALSE;
	m_bScale8 = FALSE;
	m_bExit = FALSE;
}


void CDialogSetView::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_REGIONSHOW, m_ctrlRegionShow);
	DDX_Check(pDX, IDC_CHECK_RESOURCE, m_bResource);	
	DDX_Check(pDX, IDC_CHECK_MINMAP, m_bMinMap);
	DDX_Check(pDX, IDC_CHECK_LIMIT, m_bBgLimit);
	DDX_Check(pDX, IDC_CHECK_CELL, m_bShowCell);
	DDX_Check(pDX, IDC_CHECK_MASK, m_bShowMask);
	DDX_Check(pDX, IDC_CHECK_AREA, m_bShowArea);
	DDX_Check(pDX, IDC_CHECK_ALTITUDE, m_bShowAltitude);
	DDX_Check(pDX, IDC_CHECK_TRANGE, m_bTerrainRange);
	DDX_Check(pDX, IDC_CHECK_SCENE_RANGE, m_bSceneRange);
	DDX_Check(pDX, IDC_CHECK_COVERRANGE, m_bCoverRange);
	DDX_Check(pDX, IDC_CHECK_SCRINFO, m_bScrInfo);
	DDX_Check(pDX, IDC_CHECK_SCALE2, m_bScale2);
	DDX_Check(pDX, IDC_CHECK_SCALE16, m_bScale16);
	DDX_Check(pDX, IDC_CHECK_SCALE4, m_bScale4);
	DDX_Check(pDX, IDC_CHECK_SCALE8, m_bScale8);
	DDX_Check(pDX, IDC_CHECK_EXIT, m_bExit);
}


BEGIN_MESSAGE_MAP(CDialogSetView, CDialog)
	ON_BN_CLICKED(IDC_CHECK_MASK, OnCheckMask)
	ON_BN_CLICKED(IDC_CHECK_AREA, OnCheckArea)
	ON_BN_CLICKED(IDC_CHECK_ALTITUDE, OnCheckAltitude)
	ON_BN_CLICKED(IDC_CHECK_EXIT, OnCheckExit)
	ON_BN_CLICKED(IDC_CHECK_MINMAP, OnCheckMinmap)
	ON_BN_CLICKED(IDC_CHECK_LIMIT, OnCheckLimit)
	ON_BN_CLICKED(IDC_CHECK_CELL, OnCheckCell)
	ON_BN_CLICKED(IDC_CHECK_COVERRANGE, OnCheckCoverrange)
	ON_BN_CLICKED(IDC_CHECK_TRANGE, OnCheckTrange)
	ON_BN_CLICKED(IDC_CHECK_SCENE_RANGE, OnCheckSceneRange)
	ON_BN_CLICKED(IDC_CHECK_SCRINFO, OnCheckScrinfo)
	ON_BN_CLICKED(IDC_CHECK_SCALE2, OnCheckScale2)
	ON_BN_CLICKED(IDC_CHECK_SCALE4, OnCheckScale4)
	ON_BN_CLICKED(IDC_CHECK_SCALE8, OnCheckScale8)
	ON_BN_CLICKED(IDC_CHECK_SCALE16, OnCheckScale16)
	ON_BN_CLICKED(IDC_CHECK_RESOURCE, OnCheckResource)
END_MESSAGE_MAP()

void CDialogSetView::OnCheckMask() 
{
	this->UpdateData(true);
}

void CDialogSetView::OnCheckArea() 
{
	this->UpdateData(true);
}

void CDialogSetView::OnCheckAltitude() 
{
	this->UpdateData(true);	
}

void CDialogSetView::OnCheckExit() 
{
	this->UpdateData(true);	
}

void CDialogSetView::OnCheckResource() 
{
	this->UpdateData(true);	
	g_objGameMap.SetShowRes (m_bResource);
}

void CDialogSetView::OnCheckMinmap() 
{
	this->UpdateData(true);	
}

void CDialogSetView::OnCheckLimit() 
{
	this->UpdateData(true);	
}

void CDialogSetView::OnCheckCell() 
{
	this->UpdateData(true);	
}

void CDialogSetView::OnCheckCoverrange() 
{
	this->UpdateData(true);
	C2DMapCoverObj::s_bStroke = m_bCoverRange;
}

void CDialogSetView::OnCheckTrange() 
{
	this->UpdateData(true);
	C2DMapTerrainObjPart::s_bStroke = m_bTerrainRange;
}

void CDialogSetView::OnCheckSceneRange() 
{
	this->UpdateData(true);
	C2DMapSceneObj::s_bStroke = m_bSceneRange;
}

void CDialogSetView::OnCheckScrinfo() 
{
	this->UpdateData(true);
}

void CDialogSetView::OnCheckScale2() 
{
	this->UpdateData(true);

	if(m_bScale2)
	{
		m_bScale16	=	false;
		m_bScale4	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(128);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
	
}

void CDialogSetView::OnCheckScale4() 
{
	this->UpdateData(true);
	if(m_bScale4)
	{
		m_bScale16	=	false;
		m_bScale2	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(64);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
	
}

void CDialogSetView::OnCheckScale8() 
{
	this->UpdateData(true);
	if(m_bScale8)
	{
		m_bScale16	=	false;
		m_bScale4	=	false;
		m_bScale2	=	false;
		g_objGameMap.SetScale(32);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
	
}

void CDialogSetView::OnCheckScale16() 
{
	this->UpdateData(true);
	if(m_bScale16)
	{
		m_bScale2	=	false;
		m_bScale4	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(16);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);	
}

void CDialogSetView::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CDialogSetView::OnCancel() 
{
	return;
	CDialog::OnCancel();
}

BOOL CDialogSetView::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ctrlRegionShow.InsertString(0, "不显示");	
	for(int i = 0; i < 16; i ++)
	{
		char szTemp[256];
		sprintf(szTemp, "类型%d", i+1);
		m_ctrlRegionShow.InsertString(m_ctrlRegionShow.GetCount(), szTemp);	
	}
	m_ctrlRegionShow.SetCurSel(4);
	this->UpdateData(false);
	return TRUE;
}

