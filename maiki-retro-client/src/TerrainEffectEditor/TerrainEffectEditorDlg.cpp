#include "stdafx.h"
#include "TerrainEffectEditor.h"
#include "TerrainEffectEditorDlg.h"

#include "ND_Bitmap.h"
#include "3DRoleData.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "../NDSound/NdSound.h"
#include "DialogExit.h"
#include "DialogNew.h"
#include "Player.h"
#include "Hero.h"
#include "3DRole.h"
#include "GamePlayerSet.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
char g_szTerrianFlag[256][16];

CTerrainEffectEditorDlg::CTerrainEffectEditorDlg(CWnd* pParent )
	: CDialog(CTerrainEffectEditorDlg::IDD, pParent)
{
	m_bCell = FALSE;
	m_strDelay = _T("");
	m_strLife = _T("");
	m_strOffsetX = _T("");
	m_strOffsetY = _T("");
	m_nShowType = -1;
	m_strZoom = _T("");
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	g_obj3DRoleData.Init();
	g_objGameDataSet.Init();
}

void CTerrainEffectEditorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_VMESH, m_ctlVMesh);
	DDX_Control(pDX, IDC_SLIDER_ZOOM, m_ctlZoom);
	DDX_Control(pDX, IDC_LIST_PART, m_ctlPart);
	DDX_Control(pDX, IDC_COMBO_D, m_ctlD);
	DDX_Control(pDX, IDC_COMBO_S, m_ctlS);
	DDX_Control(pDX, IDC_LIST_EDIT, m_ctrlListEdit);
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
	DDX_Control(pDX, IDC_MAIN_PIC, m_ctrlPic);
	DDX_Check(pDX, IDC_CHECK_CELL, m_bCell);
	DDX_Text(pDX, IDC_EDIT_DELAY, m_strDelay);
	DDX_Text(pDX, IDC_EDIT_LIFE, m_strLife);
	DDX_Text(pDX, IDC_EDIT_OFFSETX, m_strOffsetX);
	DDX_Text(pDX, IDC_EDIT_OFFSETY, m_strOffsetY);
	DDX_Radio(pDX, IDC_RADIO_G, m_nShowType);
	DDX_Text(pDX, IDC_STATIC_ZOOM, m_strZoom);
}

BEGIN_MESSAGE_MAP(CTerrainEffectEditorDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	ON_WM_TIMER()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_CHECK_CELL, OnCheckCell)
	ON_BN_CLICKED(IDC_BUTTON_TOCENTEL, OnButtonTocentel)
	ON_BN_CLICKED(IDC_BUTTON_FLASH, OnButtonFlash)
	ON_LBN_SELCHANGE(IDC_LIST, OnSelchangeList)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
	ON_BN_CLICKED(IDC_BB_PLAYER, OnBbPlayer)
	ON_BN_CLICKED(IDC_BUTTON_PLAY, OnButtonPlay)
	ON_BN_CLICKED(IDC_BUTTON_STOP, OnButtonStop)
	ON_BN_CLICKED(IDC_BUTTON_SET, OnButtonSet)
	ON_LBN_SELCHANGE(IDC_LIST_EDIT, OnSelchangeListEdit)
	ON_BN_CLICKED(IDC_BUTTON7, OnButtonflashEdit)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_LOAD, OnButtonLoad)
	ON_BN_CLICKED(IDC_BUTTON_NEW, OnButtonNew)
	ON_LBN_DBLCLK(IDC_LIST, OnDblclkList)
	ON_CBN_EDITCHANGE(IDC_COMBO_D, OnEditchangeComboD)
	ON_CBN_EDITCHANGE(IDC_COMBO_S, OnEditchangeComboS)
	ON_CBN_SELCHANGE(IDC_COMBO_D, OnSelchangeComboD)
	ON_CBN_SELCHANGE(IDC_COMBO_S, OnSelchangeComboS)
	ON_BN_CLICKED(IDC_BUTTON_M1, OnButtonM1)
	ON_BN_CLICKED(IDC_BUTTON_M2, OnButtonM2)
	ON_BN_CLICKED(IDC_BUTTON_M3, OnButtonM3)
	ON_BN_CLICKED(IDC_BUTTON_M4, OnButtonM4)
	ON_BN_CLICKED(IDC_BUTTON_UPDATETOFILE, OnButtonUpdatetofile)
	ON_LBN_SELCHANGE(IDC_LIST_PART, OnSelchangeListPart)
	ON_BN_CLICKED(IDC_RADIO_G, OnRadioG)
	ON_BN_CLICKED(IDC_RADIO_H, OnRadioH)
	ON_BN_CLICKED(IDC_RADIO_W, OnRadioW)
	ON_BN_CLICKED(IDC_BUTTON_HERO, OnButtonHero)
	ON_BN_CLICKED(IDC_BUTTON_SELECT, OnButtonSelect)
	ON_BN_CLICKED(IDC_BUTTON_ALL, OnButtonAll)
	ON_BN_CLICKED(IDC_BUTTON_LOADDMAP, OnButtonLoaddmap)
	ON_NOTIFY(NM_OUTOFMEMORY, IDC_SLIDER_ZOOM, OnOutofmemorySliderZoom)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_ZOOM, OnReleasedcaptureSliderZoom)
	ON_BN_CLICKED(IDC_BUTTON_CLONEPLYAER, OnButtonCloneplyaer)
	ON_BN_CLICKED(IDC_BUTTON_EDITRECOVER, OnButtonEditrecover)
	ON_BN_CLICKED(IDC_BUTTON_EDITCPOY, OnButtonEditcpoy)
END_MESSAGE_MAP()

BOOL CTerrainEffectEditorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);
	
	this->MyInit();
	return TRUE;
}

void CTerrainEffectEditorDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CTerrainEffectEditorDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CTerrainEffectEditorDlg::MyInit()
{
	_SCR_WIDTH = 800;
	_SCR_HEIGHT = 600;
	extern BOOL GameInit(HWND hWnd);
	GameInit(this->m_ctrlPic.GetSafeHwnd());
	this->SetTimer(WM_TIMER, 30, NULL);
	CMyBitmap::GameCameraCreate();
	DXSoundinit ( this->GetSafeHwnd ( ) ) ;
	g_hGameWnd = this->GetSafeHwnd();
	g_objGameMap.m_bShowMiniMap = false;
	g_objGameMap.LoadDataMap("bg.dmap");
	g_objGameMap.GetInteractiveLayer()->AddMapObj(&g_objHero);
	g_objGameMap.SetScale(_NORMAL_SCALE);
	g_objHero.SetName("大哥");
	g_objHero.ReplaceStatus(0);
	g_objHero.SetLook(1);
	this->OnButtonTocentel();
	extern UINT	g_uStatus;
	g_uStatus = _STATUS_NORMAL ;
	this->FlashList();
	m_p3DMapEffect = NULL;
	m_bPreview = false;
	m_nMouseOperate = 0;
	m_strDelay = "0";
	m_strLife = "0";
	m_strOffsetX = "0";
	m_strOffsetY = "0";
	m_nMouseUnit = -1;
	m_bPlayer = false;

	m_ctlS.InsertString(0, "ZERO");
	m_ctlS.InsertString(1, "ONE");
	m_ctlS.InsertString(2, "SRCCOLOR");
	m_ctlS.InsertString(3, "INVSRCCOLOR");
	m_ctlS.InsertString(4, "SRCALPHA");
	m_ctlS.InsertString(5, "INVSRCALPHA");
	m_ctlS.InsertString(6, "DESTALPHA");
	m_ctlS.InsertString(7, "INVDESTALPHA");
	m_ctlS.InsertString(8, "DESTCOLOR");
	m_ctlS.InsertString(9, "INVDESTCOLOR");
	m_ctlS.InsertString(10, "ISRCALPHASAT");
	m_ctlS.InsertString(11, "BOTHSRCALPHA");
	m_ctlS.InsertString(12, "BOTHINVSRCALPHA");
	m_ctlS.SetCurSel(5);

	m_ctlD.InsertString(0, "ZERO");
	m_ctlD.InsertString(1, "ONE");
	m_ctlD.InsertString(2, "SRCCOLOR");
	m_ctlD.InsertString(3, "INVSRCCOLOR");
	m_ctlD.InsertString(4, "SRCALPHA");
	m_ctlD.InsertString(5, "INVSRCALPHA");
	m_ctlD.InsertString(6, "DESTALPHA");
	m_ctlD.InsertString(7, "INVDESTALPHA");
	m_ctlD.InsertString(8, "DESTCOLOR");
	m_ctlD.InsertString(9, "INVDESTCOLOR");
	m_ctlD.InsertString(10, "ISRCALPHASAT");
	m_ctlD.InsertString(11, "BOTHSRCALPHA");
	m_ctlD.InsertString(12, "BOTHINVSRCALPHA");
	m_ctlD.SetCurSel(6);

	m_ctlVMesh.InsertString(0, "none");
	m_ctlVMesh.InsertString(1, "v_body");
	m_ctlVMesh.InsertString(2, "v_head");
	m_ctlVMesh.InsertString(3, "v_l_weapon");
	m_ctlVMesh.InsertString(4, "v_r_weapon");
	m_ctlVMesh.InsertString(5, "v_l_arm");
	m_ctlVMesh.InsertString(6, "v_r_arm");
	m_ctlVMesh.InsertString(7, "v_l_leg");
	m_ctlVMesh.InsertString(8, "v_r_leg");
	m_ctlVMesh.InsertString(9, "v_mantle");
	m_ctlVMesh.InsertString(10, "v_pet");

	m_nShowType = 0;
	m_dlgHero.Create(IDD_DIALOG_HERO, this);
	m_dlgHero.ShowWindow(SW_HIDE );
	m_ctlZoom.SetRangeMin(1);
	m_ctlZoom.SetRangeMax(600);
	m_ctlZoom.SetPos(100);
	m_strZoom = "100";
	this->UpdateData(false);
}

void CTerrainEffectEditorDlg::OnClose() 
{
	CDialogExit dialogExit;
	if(IDOK == dialogExit.DoModal())	
	{
		this->EndDialog(0);
	}
	else
	{
		return;
	}
}

void CTerrainEffectEditorDlg::ProcessViewPos()
{
	BOOL bLeftShift = GetKeyState( VK_LSHIFT ) >> 12;
	if(!bLeftShift)
		return;

	CMyPos posMouse = {0, 0};
	::MouseCheck(posMouse.x, posMouse.y);
	
	int nOffset = 30;

	if(posMouse.x < 300)
		m_nViewOffsetX = -nOffset;
	if(posMouse.x > _SCR_WIDTH - 300)
		m_nViewOffsetX = nOffset;

	if(posMouse.y < 200)
		m_nViewOffsetY = -nOffset;
	if(posMouse.y > _SCR_HEIGHT - 200)
		m_nViewOffsetY = nOffset;
}

void CTerrainEffectEditorDlg::Loop()
{
	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer (true, true, D3DCOLOR_XRGB(0, 0, 255));

	CMySize sizeScr;
	sizeScr.iWidth = _SCR_WIDTH;
	sizeScr.iHeight = _SCR_HEIGHT;
	m_nViewOffsetX	=	0;
	m_nViewOffsetY	=	0;

	CMyPos posView;
	g_objGameMap.GetViewPos(posView);
	this->ProcessViewPos();
	posView.x += m_nViewOffsetX;
	posView.y += m_nViewOffsetY;

	g_objGameMap.SetViewPos(posView);

	g_objGameMap.Show();
	
	

	g_objGameMap.ShowCell(this->m_bCell, false, false, false);

	CMySize sizeWorld; 
	g_objGameMap.GetWorldSize(sizeWorld);

	CMyPos posCenter;
	posCenter.x = sizeWorld.iWidth/2 - _SCR_WIDTH/2;
	posCenter.y = sizeWorld.iHeight/2 - _SCR_HEIGHT/2;

	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	CMySize sizeMap;
	g_objGameMap.GetMapSize(sizeMap);
	


	posCenter.x = sizeMap.iWidth/2;
	posCenter.y = sizeMap.iHeight/2;
	CMyPos posScreen;
	g_objGameMap.Cell2Screen(posCenter.x, posCenter.y, posScreen.x, posScreen.y);
	m_posCenterScreen = posScreen;
	CMyBitmap::ShowString(posScreen.x-sizeFont.iWidth, posScreen.y-sizeFont.iHeight/2,  0x00ffffff, "★");
	if(!m_bPlayer)
	{
		if(!m_bPreview)
		{
			if(m_p3DMapEffect)
			{
				m_p3DMapEffect->Die();
				m_p3DMapEffect = NULL;
			}
		}
		else
		{
			CMyPos posWorldCenter;
			CMySize sizeWorld;
			g_objGameMap.GetWorldSize(sizeWorld);
			posWorldCenter.x =  sizeWorld.iWidth/2;
			posWorldCenter.y =  sizeWorld.iHeight/2;
			
			if(m_p3DMapEffect)
				m_p3DMapEffect->SetWorldPos(posWorldCenter);
			
		}
	}
	else
	{
	}
	g_objGameMap.Process(NULL);
	CMyPos posHero;
	g_objHero.GetPos(posHero);

	if(!m_bPreview && !m_bPlayer)
	{

		CMyBitmap::ShowBlock(0, 0, _SCR_WIDTH, sizeFont.iHeight+10, 0xff0000ff);
		CMyBitmap::ShowString(5, 5, 0xff00ff00, "请使用F1切换到预览模式！");
		if(m_nMouseOperate == 1)
		{
			if(m_nMouseUnit >= 0)
			{
				int nAmount = m_setUnit.size();
				if(nAmount > m_nMouseUnit)
				{
					TerrainEffectUnitInfo* pInfo = m_setUnit[m_nMouseUnit];
					if(pInfo)
					{
						int nEvent, nX, nY;
						nEvent = ::MouseCheck(nX, nY);
						if((nX >= 0) && (nY >= 0) && (nX < _SCR_WIDTH) && (nY < _SCR_HEIGHT))
						{						
							pInfo->nOffsetX = nX - m_posCenterScreen.x;
							pInfo->nOffsetY = nY - m_posCenterScreen.y;
							if(nEvent == _MOUSE_CLICK)
							{
								TerrainEffectUnitInfo* pNewInfo = new TerrainEffectUnitInfo;
								MYASSERT(pNewInfo);
								memcpy(pNewInfo, pInfo, sizeof(TerrainEffectUnitInfo));
								m_setUnit.push_back(pNewInfo);
								this->FlashEditList();
								m_nMouseUnit = m_setUnit.size() - 1;
								
							}
							else if(nEvent == _MOUSE_RIGHTCLICK)
							{
								SAFE_DELETE(pInfo);
								m_setUnit.erase(m_setUnit.begin()+m_nMouseUnit);
								m_nMouseUnit = -1;
								m_nMouseOperate = 0;
								this->FlashEditList();
							}
						}
					}
				}
			}
		}
		int nAmount = m_setUnit.size();
		for(int i = 0; i < nAmount; i ++)
		{
			this->ShowUnit(i);
		}
	}
	else if(!m_bPlayer)
	{
		CMyBitmap::ShowBlock(0, 0, _SCR_WIDTH, sizeFont.iHeight+10, 0xff000000);
		CMyBitmap::ShowString(5, 5, 0xffffffff, "请使用F1切换到编辑模式！");
	}
	else
	{
		CMyBitmap::ShowBlock(0, 0, _SCR_WIDTH, sizeFont.iHeight+10, 0xff000000);
		CMyBitmap::ShowString(5, 5, 0xffffffff, "正在播放，按停止按钮返回！");
	}

	CMyBitmap::End3D();
	CMyBitmap::Flip();
	
	g_objGameDataSet.Process();
	::MouseProcess();	
}

void CTerrainEffectEditorDlg::OnTimer(UINT nIDEvent) 
{
	this->Loop();
	CDialog::OnTimer(nIDEvent);
}

void CTerrainEffectEditorDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, _MOUSE_RIGHTCLICK);
	
	CDialog::OnRButtonDown(nFlags, point);
	if(m_bPreview)
	{
		CMyPos posCell;
		g_objGameMap.Screen2Cell(x, y, posCell.x, posCell.y);
		g_objHero.SetPhysicalForce(100);
		g_objHero.Run(posCell.x, posCell.y);
	}
}

void CTerrainEffectEditorDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, 0);
	CDialog::OnMouseMove(nFlags, point);
}

void CTerrainEffectEditorDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, _MOUSE_CLICK);
	CDialog::OnLButtonDown(nFlags, point);
	if(m_bPreview)
	{
		CMyPos posCell;
		g_objGameMap.Screen2Cell(x, y, posCell.x, posCell.y);
		g_objHero.SetPhysicalForce(100);
		g_objHero.Walk(posCell.x, posCell.y);
	}
}

void CTerrainEffectEditorDlg::OnOK() 
{
	CDialog::OnOK();
}

void CTerrainEffectEditorDlg::OnCancel() 
{
	CDialogExit dialogExit;
	if(IDOK == dialogExit.DoModal())	
	{
		this->EndDialog(0);
	}
	else
	{
		return;
	}
	CDialog::OnCancel();
}

void CTerrainEffectEditorDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	g_objGameDataSet.Destroy();
	CMyBitmap::Quit3D();
	CDialog::OnClose();
}

void CTerrainEffectEditorDlg::OnCheckCell() 
{
	this->UpdateData();
}

void CTerrainEffectEditorDlg::OnButtonTocentel() 
{
	CMySize sizeWorld; 
	g_objGameMap.GetWorldSize(sizeWorld);
	CMyPos posCenter;
	posCenter.x = sizeWorld.iWidth/2 - _SCR_WIDTH/2;
	posCenter.y = sizeWorld.iHeight/2 - _SCR_HEIGHT/2;
	CMyPos posCell;
	g_objGameMap.World2Cell(sizeWorld.iWidth/2, sizeWorld.iHeight/2, posCell.x, posCell.y);
	g_objHero.SetPos(posCell);
	posCell.x = sizeWorld.iWidth/2;
	posCell.y = sizeWorld.iHeight/2;
	g_objHero.SetWorldPos(posCell);
	g_objGameMap.SetViewPos(posCenter);
}

void CTerrainEffectEditorDlg::FlashList()
{
	const char szFile[]="TerrainEffect.ini";
	this->m_ctrlList.ResetContent();

	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return;
	char szLine[256];
	int nIndex = 0;
	while(true)
	{
		int nReturn = fscanf(fp, "%s\n", szLine);
		if(EOF == nReturn)
			break;
		m_ctrlList.InsertString(nIndex, szLine);
		nIndex ++;
	}
	fclose(fp);
}

void CTerrainEffectEditorDlg::OnButtonFlash() 
{
	this->FlashList();
}

void CTerrainEffectEditorDlg::WinHelp(DWORD dwData, UINT nCmd) 
{
	m_bPreview = !m_bPreview;
	return;
	CDialog::WinHelp(dwData, nCmd);
}
void CTerrainEffectEditorDlg::Preview()
{
	int nSelect = m_ctlPart.GetCurSel();
	if(m_p3DMapEffect)
	{
		m_p3DMapEffect->Die();
		m_p3DMapEffect = NULL;
	}
	g_objHero.m_objEffect.Clear();
	C3DRole* pRole = (C3DRole*)g_objHero.m_pIRoleView;
	if(pRole->m_pRWeapon)
	{
		pRole->m_pRWeapon->QueryGame3DEffectEx()->Clear();
	}

	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex<0)
		return;
	CString m_objStr;
	this->m_ctrlList.GetText(nIndex, m_objStr);
	char* pszStr = m_objStr.GetBuffer(0);


	if(pszStr && strlen(pszStr) > 0)
	{
		if(m_nShowType == 0)
		{
			CMyPos posWorld = {0, 0};
			m_p3DMapEffect = C3DMapEffect::CreateNew(posWorld, pszStr, false);
			g_objGameMap.AddInteractiveObj(m_p3DMapEffect);
		}
		else if(m_nShowType == 1)
		{
			g_objHero.m_objEffect.Add(pszStr,false,0,g_objHero.GetLook());
		}
		else if(m_nShowType == 2)
		{
			C3DRole* pRole = (C3DRole*)g_objHero.m_pIRoleView;
			if(pRole->m_pRWeapon)
			{
				pRole->m_pRWeapon->QueryGame3DEffectEx()->Clear();
				pRole->m_pRWeapon->QueryGame3DEffectEx()->Add(pszStr);
			}
		}
		m_ctlPart.ResetContent();
		m_ctlPart.InsertString(m_ctlPart.GetCount(), "应用所有Part");
		CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*)g_obj3DRoleData.GetMy3DEffectInfo(pszStr);
		if(pInfo)
			for(int i = 0; i < pInfo->nAmount; i ++)
			{
				char szTemp[256];
				sprintf(szTemp, "应用Part%d", i);
				m_ctlPart.InsertString(m_ctlPart.GetCount(), szTemp);
			}
		this->UpdateData(false);
	}
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnSelchangeList() 
{
	if(m_bPreview)
		this->Preview();	
}

void CTerrainEffectEditorDlg::OnButtonAdd() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex < 0)
		return;

	TerrainEffectUnitInfo* pInfo= new TerrainEffectUnitInfo;
	MYASSERT(pInfo);
	this->UpdateData(true);
	m_setUnit.push_back(pInfo);
	pInfo->dwDelay	= atoi(this->m_strDelay.GetBuffer(0));
	pInfo->dwRandomDelay	= atoi(this->m_strLife.GetBuffer(0));
	pInfo->nOffsetX = atoi(this->m_strOffsetX.GetBuffer(0));
	pInfo->nOffsetY = atoi(this->m_strOffsetY.GetBuffer(0));

	CString objStr;
	this->m_ctrlList.GetText(nIndex, objStr);
	
	strcpy(pInfo->szIndex, objStr.GetBuffer(0));
	this->FlashEditList();
	m_nMouseUnit = m_setUnit.size()-1;
	m_nMouseOperate = 1;
}
void CTerrainEffectEditorDlg::DestroyUnit()
{
	int nAmount = m_setUnit.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo = m_setUnit[i];
		SAFE_DELETE(pInfo);			
	}
	m_setUnit.clear();
}
void CTerrainEffectEditorDlg::FlashEditList()
{
	this->m_ctrlListEdit.ResetContent();
	int nAmount = m_setUnit.size();
	int nIndex = 0;
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo = m_setUnit[i];
		if(pInfo)
		{
			char szIndex[64];
			sprintf(szIndex, "%d %s", i, pInfo->szIndex);
			m_ctrlListEdit.InsertString(i, szIndex);
		}
		else
		{
			m_ctrlListEdit.InsertString(i, "ERROR");
		}
	}
}
void CTerrainEffectEditorDlg::ShowUnit(int nIndex)
{
	int nAmount = m_setUnit.size();
	if(nIndex < 0 && nIndex >= nAmount)
		return;
	
	TerrainEffectUnitInfo* pInfo = m_setUnit[nIndex];
	if(!pInfo)
		return;

	CMyPos posScr;
	posScr.x = m_posCenterScreen.x + pInfo->nOffsetX;
	posScr.y = m_posCenterScreen.y + pInfo->nOffsetY;

	CMyBitmap::ShowBlock(posScr.x-16, posScr.y-16, posScr.x+16, posScr.y+16, 0xff0000ff);
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	char szIndex[64];
	sprintf(szIndex, "%d", nIndex);
	CMyBitmap::ShowString(posScr.x - strlen(szIndex)*sizeFont.iWidth/2,
						posScr.y - sizeFont.iHeight/2, 0xffffffff, szIndex);

}

void CTerrainEffectEditorDlg::OnButtonDel() 
{
	int nIndex = this->m_ctrlListEdit.GetCurSel();
	if(nIndex < 0 && nIndex > m_setUnit.size())
		return;
	TerrainEffectUnitInfo* pInfo = m_setUnit[nIndex];
	SAFE_DELETE(pInfo);
	m_setUnit.erase(m_setUnit.begin() + nIndex);
	this->FlashEditList();

	this->m_ctrlListEdit.SetCurSel(nIndex-1);
}

void CTerrainEffectEditorDlg::OnBbPlayer() 
{
	m_pobjUnit = new CTerainEffectUnit;
	CMyPos posWorldCenter;
	CMySize sizeWorld;
	g_objGameMap.GetWorldSize(sizeWorld);
	posWorldCenter.x =  sizeWorld.iWidth/2;
	posWorldCenter.y =  sizeWorld.iHeight/2;

	m_pobjUnit->SetPos(posWorldCenter);
	int nAmount = this->m_setUnit.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo = m_setUnit[i];
		TerrainEffectUnitInfo* pNewInfo = new TerrainEffectUnitInfo;
		memcpy(pNewInfo, pInfo, sizeof(TerrainEffectUnitInfo));
		m_pobjUnit->AddUnit(pNewInfo);
	}
	g_objGameMap.AddTerrainMagicUnit(m_pobjUnit);
}

void CTerrainEffectEditorDlg::OnButtonPlay() 
{
	m_bPlayer = true;
	m_pobjUnit = new CTerainEffectUnit;
	CMyPos posWorldCenter;
	CMySize sizeWorld;
	g_objGameMap.GetWorldSize(sizeWorld);
	posWorldCenter.x =  sizeWorld.iWidth/2;
	posWorldCenter.y =  sizeWorld.iHeight/2;

	m_pobjUnit->SetPos(posWorldCenter);
	int nAmount = this->m_setUnit.size();
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo = m_setUnit[i];
		TerrainEffectUnitInfo* pNewInfo = new TerrainEffectUnitInfo;
		memcpy(pNewInfo, pInfo, sizeof(TerrainEffectUnitInfo));
		m_pobjUnit->AddUnit(pNewInfo);
	}
	g_objGameMap.AddTerrainMagicUnit(m_pobjUnit);
}

void CTerrainEffectEditorDlg::OnButtonStop() 
{
	m_bPlayer = false;	
}

void CTerrainEffectEditorDlg::OnButtonSet() 
{
	int nIndex = this->m_ctrlListEdit.GetCurSel();
	if(nIndex < 0 && nIndex >= m_setUnit.size())
		return;

	TerrainEffectUnitInfo* pInfo= m_setUnit[nIndex];
	if(!pInfo)
		return;
	this->UpdateData(true);
	pInfo->dwDelay	= atoi(this->m_strDelay.GetBuffer(0));
	pInfo->dwRandomDelay	= atoi(this->m_strLife.GetBuffer(0));
	pInfo->nOffsetX = atoi(this->m_strOffsetX.GetBuffer(0));
	pInfo->nOffsetY = atoi(this->m_strOffsetY.GetBuffer(0));
}

void CTerrainEffectEditorDlg::OnSelchangeListEdit() 
{
	int nIndex = this->m_ctrlListEdit.GetCurSel();
	if(nIndex < 0 && nIndex >= m_setUnit.size())
		return;
	TerrainEffectUnitInfo* pInfo= m_setUnit[nIndex];
	if(!pInfo)
		return;

	char szStr[256];
	sprintf(szStr, "%u", pInfo->dwDelay);
	this->m_strDelay = szStr;
	sprintf(szStr, "%u", pInfo->dwRandomDelay);
	this->m_strLife = szStr;

	sprintf(szStr, "%d", pInfo->nOffsetX);
	this->m_strOffsetX = szStr;
	sprintf(szStr, "%d", pInfo->nOffsetY);
	this->m_strOffsetY = szStr;

	this->UpdateData(false);
}

void CTerrainEffectEditorDlg::OnButtonflashEdit() 
{
	this->FlashEditList();
}

void CTerrainEffectEditorDlg::OnLoad()
{
	KillTimer(WM_TIMER);
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");
    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("地效魔法文件1.0\0*.TME\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开地效魔法文件"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_OVERWRITEPROMPT,
						 0, 0,
                         TEXT(".TME"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetOpenFileName( &ofn ) )
		{
			this->SetTimer(WM_TIMER, 30, NULL);
			return;
		}
	}
	catch(...)
	{

	}
	FILE* fp = fopen(strFileName, "r");
	if(!fp)
	{
		this->SetTimer(WM_TIMER, 30, NULL);
		return;
	}
	int nAmount = 0;
	fread(&nAmount, sizeof(int), 1, fp);
	
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo = new TerrainEffectUnitInfo;
		MYASSERT(pInfo);
		fread(pInfo, sizeof(TerrainEffectUnitInfo), 1, fp);
		m_setUnit.push_back(pInfo);
	}
	fclose(fp);
	this->SetTimer(WM_TIMER, 30, NULL);
}
void CTerrainEffectEditorDlg::OnSave()
{
	KillTimer(WM_TIMER);
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("地效魔法文件1.0\0*.TME\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("存储地效魔法文件"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_OVERWRITEPROMPT,
						 0, 0,
                         TEXT(".TME"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetSaveFileName( &ofn ) )
		{
			this->SetTimer(WM_TIMER, 30, NULL);
			return;
		}
	}
	catch(...)
	{

	}
	FILE* fp = fopen(strFileName, "wb");
	if(!fp)
	{
		this->SetTimer(WM_TIMER, 30, NULL);
		return;
	}
	int nAmount = m_setUnit.size();
	fwrite(&nAmount, sizeof(int), 1, fp);
	
	for(int i = 0; i < nAmount; i ++)
	{
		TerrainEffectUnitInfo* pInfo= m_setUnit[i];
		MYASSERT(pInfo);
		fwrite(pInfo, sizeof(TerrainEffectUnitInfo), 1, fp);
	}
	fclose(fp);
	this->SetTimer(WM_TIMER, 30, NULL);
}

void CTerrainEffectEditorDlg::OnButtonSave() 
{
	this->OnSave();	
}

void CTerrainEffectEditorDlg::OnButtonLoad() 
{
	this->OnLoad();	
}

void CTerrainEffectEditorDlg::OnButtonNew() 
{
	CDialogNew dialogNew;
	if(IDOK == dialogNew.DoModal())	
	{
		this->DestroyUnit();
		this->FlashEditList();
	}
	else
	{
		return;
	}
	
}

void CTerrainEffectEditorDlg::OnDblclkList() 
{
}

void CTerrainEffectEditorDlg::OnEditchangeComboD() 
{
	this->UpdateData(true);
	int nS = m_ctlS.GetCurSel();
	int nD = m_ctlD.GetCurSel();
	if(m_bPreview)
	{
		if(m_ctlPart.GetCurSel() > 0)
		{
			if(m_p3DMapEffect)
				m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, m_ctlPart.GetCurSel() - 1, nS, nD);
		}
		if(m_ctlPart.GetCurSel() == 0)
		{
			if(m_p3DMapEffect)
				for(int i = 0; i < m_p3DMapEffect->QueryGame3DEffectEx()->GetPartAmount(0); i++)
				{
					m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, i, nS, nD);
				}
		}
	}
	this->Update();
}

void CTerrainEffectEditorDlg::OnEditchangeComboS() 
{
	this->UpdateData(true);
	int nS = m_ctlS.GetCurSel();
	int nD = m_ctlD.GetCurSel();
	if(m_bPreview)
	{
		if(m_ctlPart.GetCurSel() > 0)
		{
			if(m_p3DMapEffect)
				m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, m_ctlPart.GetCurSel() - 1, nS, nD);
		}
		if(m_ctlPart.GetCurSel() == 0)
		{
			if(m_p3DMapEffect)
				for(int i = 0; i < m_p3DMapEffect->QueryGame3DEffectEx()->GetPartAmount(0); i++)
				{
					m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, i, nS, nD);
				}
		}
	}
	this->Update();
}

void CTerrainEffectEditorDlg::OnSelchangeComboD() 
{
	int nSelect = m_ctlPart.GetCurSel();
	this->UpdateData(true);
	int nS = m_ctlS.GetCurSel()+1;
	int nD = m_ctlD.GetCurSel()+1;
	if(m_bPreview)
	{
		if(m_ctlPart.GetCurSel() > 0)
		{
			if(m_p3DMapEffect)
				m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, m_ctlPart.GetCurSel() - 1, nS, nD);
		}
		if(m_ctlPart.GetCurSel() == 0)
		{
			if(m_p3DMapEffect)
				for(int i = 0; i < m_p3DMapEffect->QueryGame3DEffectEx()->GetPartAmount(0); i++)
				{
					m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, i, nS, nD);
				}
		}
	}	
	this->Update();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnSelchangeComboS() 
{
	int nSelect = m_ctlPart.GetCurSel();
	this->UpdateData(true);
	int nS = m_ctlS.GetCurSel()+1;
	int nD = m_ctlD.GetCurSel()+1;
	if(m_bPreview)
	{
		if(m_ctlPart.GetCurSel() > 0)
		{
			if(m_p3DMapEffect)
				m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, m_ctlPart.GetCurSel() - 1, nS, nD);
		}
		if(m_ctlPart.GetCurSel() == 0)
		{
			if(m_p3DMapEffect)
				for(int i = 0; i < m_p3DMapEffect->QueryGame3DEffectEx()->GetPartAmount(0); i++)
				{
					m_p3DMapEffect->QueryGame3DEffectEx()->SetBlend(0, i, nS, nD);
				}
		}
	}	
	this->Update();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnButtonM1() 
{
	int nSelect = m_ctlPart.GetCurSel();
	m_ctlS.SetCurSel(5-1);
	m_ctlD.SetCurSel(6-1);

	this->UpdateData(false);
	this->OnSelchangeComboS();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnButtonM2() 
{
	int nSelect = m_ctlPart.GetCurSel();
	m_ctlS.SetCurSel(1);
	m_ctlD.SetCurSel(1);
	this->UpdateData(false);
	this->OnSelchangeComboS();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnButtonM3() 
{
	int nSelect = m_ctlPart.GetCurSel();
	m_ctlS.SetCurSel(1);
	m_ctlD.SetCurSel(9);
	this->UpdateData(false);
	this->OnSelchangeComboS();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::OnButtonM4() 
{
	int nSelect = m_ctlPart.GetCurSel();
	m_ctlS.SetCurSel(8);
	m_ctlD.SetCurSel(9);
	this->UpdateData(false);
	this->OnSelchangeComboS();
	m_ctlPart.SetCurSel(nSelect);
}

void CTerrainEffectEditorDlg::Update()
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex<0)
		return;
	CString m_objStr;
	this->m_ctrlList.GetText(nIndex, m_objStr);

	CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*)g_obj3DRoleData.GetMy3DEffectInfo(m_objStr.GetBuffer(255));
	if(pInfo)
	{
		if(m_ctlPart.GetCurSel() > 0)
		{
			pInfo->nASB[m_ctlPart.GetCurSel()-1] = m_ctlS.GetCurSel()+1;
			pInfo->nADB[m_ctlPart.GetCurSel()-1] = m_ctlD.GetCurSel()+1;
		}
		if(m_ctlPart.GetCurSel() == 0)
		{
			for(int i = 0; i < pInfo->nAmount; i ++)
			{
				pInfo->nASB[i] = m_ctlS.GetCurSel()+1;
				pInfo->nADB[i] = m_ctlD.GetCurSel()+1;
			}
		}
	}
	this->Preview();
}

void CTerrainEffectEditorDlg::OnButtonUpdatetofile() 
{
	g_obj3DRoleData.UpdateMy3DEffectInfo();	
}

void CTerrainEffectEditorDlg::OnButtonWeapon() 
{
}

void CTerrainEffectEditorDlg::OnSelchangeListPart() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex<0)
		return;
	CString m_objStr;
	this->m_ctrlList.GetText(nIndex, m_objStr);

	CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*)g_obj3DRoleData.GetMy3DEffectInfo(m_objStr.GetBuffer(255));

	int nS, nD;
	if(pInfo)
	{
		if(m_ctlPart.GetCurSel() > 0 && (m_ctlPart.GetCurSel()-1) <= pInfo->nAmount)
		{
			nD = pInfo->nADB[m_ctlPart.GetCurSel()-1];
			nS = pInfo->nASB[m_ctlPart.GetCurSel()-1];
		}
		else
		{
			nS = 5;
			nD = 6;
		}
	}
	m_ctlS.SetCurSel(nS-1);
	m_ctlD.SetCurSel(nD-1);
}

void CTerrainEffectEditorDlg::OnRadioG() 
{
	this->UpdateData();
	this->Preview();
}

void CTerrainEffectEditorDlg::OnRadioH() 
{
	this->UpdateData();
	this->Preview();
}

void CTerrainEffectEditorDlg::OnRadioW() 
{
	this->UpdateData();
	this->Preview();
}

void CTerrainEffectEditorDlg::OnButtonHero() 
{
	static int bShow = false;
	if(!bShow)
		m_dlgHero.ShowWindow(SW_SHOW);
	else
		m_dlgHero.ShowWindow(SW_HIDE);
	bShow = !bShow;
}

void CTerrainEffectEditorDlg::OnButtonSelect() 
{
	this->FlashList();
}

void CTerrainEffectEditorDlg::OnButtonAll() 
{
	const char szFile[]="ini/3Deffect.ini";
	this->m_ctrlList.ResetContent();

	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return;
	char szLine[256];
	char szIndex[256];
	int nIndex = 0;
	while(true)
	{	
		if(NULL == fgets(szLine, 255, fp))
			break;
		if(1 == sscanf(szLine, "[%s]", szIndex))
		{
			szIndex[strlen(szIndex)-1] = '\0';
			m_ctrlList.InsertString(nIndex, szIndex);
			nIndex ++;
		}
	}
	fclose(fp);
}

void CTerrainEffectEditorDlg::OnButtonLoaddmap() 
{
	this->KillTimer(WM_TIMER);
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("DMAP文件1.0\0*.DMAP\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开DMAP文件文件"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_OVERWRITEPROMPT,
						 0, 0,
                         TEXT(".DMAP"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetOpenFileName( &ofn ) )
		{
			this->SetTimer(WM_TIMER, 30, NULL);
			return;
		}
	}
	catch(...)
	{

	}
	g_objGameMap.LoadDataMap(strFileName);
	g_objGameMap.GetInteractiveLayer()->AddMapObj(&g_objHero);
	this->OnButtonTocentel();

	this->SetTimer(WM_TIMER, 30, NULL);
}

void CTerrainEffectEditorDlg::OnOutofmemorySliderZoom(NMHDR* pNMHDR, LRESULT* pResult) 
{
	*pResult = 0;
}

void CTerrainEffectEditorDlg::OnReleasedcaptureSliderZoom(NMHDR* pNMHDR, LRESULT* pResult) 
{
	this->UpdateData(true);
	int nPos = m_ctlZoom.GetPos();
	g_objHero.SetZoomPercent(nPos);
	sprintf(m_strZoom.GetBuffer(0), "%d", nPos);
	this->UpdateData(false);
	*pResult = 0;
}

void CTerrainEffectEditorDlg::OnButtonCloneplyaer() 
{
	static OBJID s_idPlayer = 1;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	CPlayer* pPlayer = CGamePlayerSet::CreateNewPlayer();
	if(pPlayer)
	{
		pPlayer->SetID(s_idPlayer ++);
		pPlayer->SetRoleType(_ROLE_PLAYER);
		pPlayer->Create(g_objHero.GetLook());
		pPlayer->SetRWeapon(g_objHero.GetRWeapon());
		pPlayer->SetHair(g_objHero.GetHair());
		pPlayer->SetArmor(g_objHero.GetArmor());
		pPlayer->SetPos(posHero);
		pPlayer->SetDir(g_objHero.GetDir());
	} 
	g_objGameMap.GetInteractiveLayer()->AddMapObj(pPlayer);
}

void CTerrainEffectEditorDlg::OnButtonEditrecover() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex<0)
		return;
	CString m_objStr;
	this->m_ctrlList.GetText(nIndex, m_objStr);
	
	CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*)g_obj3DRoleData.GetMy3DEffectInfo(m_objStr.GetBuffer(255));
	if(pInfo)
	{
		char szIdex[64];
		for(int i = 0; i < 64; i ++)
		{
			szIdex[i] = pInfo->szIndex[i];
			if(szIdex[i] == '+')
				szIdex[i] = '\0';
		}
		if(m_ctlVMesh.GetCurSel() > 0)
		{
			CString m_objMesh;
			this->m_ctlVMesh.GetText(m_ctlVMesh.GetCurSel(), m_objMesh);
			sprintf(pInfo->szIndex, "%s+%s", szIdex, m_objMesh.GetBuffer(255));
			m_ctrlList.DeleteString(nIndex);
			m_ctrlList.InsertString(nIndex, pInfo->szIndex);
			m_ctrlList.SetCurSel(nIndex);
		}
		if(m_ctlVMesh.GetCurSel() == 0)
		{
			strcpy(pInfo->szIndex, szIdex);
			m_ctrlList.DeleteString(nIndex);
			m_ctrlList.InsertString(nIndex, pInfo->szIndex);
			m_ctrlList.SetCurSel(nIndex);
		}
	}
	this->Preview();	
}

void CTerrainEffectEditorDlg::OnButtonEditcpoy() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex<0)
		return;
	CString m_objStr;
	this->m_ctrlList.GetText(nIndex, m_objStr);
	
	CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*)g_obj3DRoleData.GetMy3DEffectInfo(m_objStr.GetBuffer(255));
	if(pInfo)
	{
		char szIdex[64];
		for(int i = 0; i < 64; i ++)
		{
			szIdex[i] = pInfo->szIndex[i];
			if(szIdex[i] == '+')
				szIdex[i] = '\0';
		}
		if(m_ctlVMesh.GetCurSel() > 0)
		{
			CString m_objMesh;
			this->m_ctlVMesh.GetText(m_ctlVMesh.GetCurSel(), m_objMesh);
			sprintf(pInfo->szIndex, "%s+%s", szIdex, m_objMesh.GetBuffer(255));
			m_ctrlList.DeleteString(nIndex);
			m_ctrlList.InsertString(nIndex, pInfo->szIndex);
			m_ctrlList.SetCurSel(nIndex);
		}
		if(m_ctlVMesh.GetCurSel() == 0)
		{
			strcpy(pInfo->szIndex, szIdex);
			m_ctrlList.DeleteString(nIndex);
			m_ctrlList.InsertString(nIndex, pInfo->szIndex);
			m_ctrlList.SetCurSel(nIndex);
		}
	}
	this->Preview();		
}
