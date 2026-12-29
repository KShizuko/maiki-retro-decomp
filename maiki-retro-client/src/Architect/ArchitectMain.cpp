#include "stdafx.h"
#include "Architect.h"
#include "ArchitectDlg.h"
#include "ND_Bitmap.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "3DGameMap.h"
#include "../NDSound/NdSound.h"
#include "CoverDialog.h"
#include "DialogSetView.h"
#include "DialogResource.h"
#include "DialogRegion.h"
#include "3DMapEffectNew.h"

char g_szTerrianFlag[256][16];
extern CDialogSetView* g_pSetViewDialog;
extern CDialogResource* g_pResourceDialog;
void CArchitectDlg::MyInit()
{
	_SCR_WIDTH = 800;
	_SCR_HEIGHT = 600;
	extern BOOL GameInit(HWND hWnd);
	GameInit(this->m_ctrlPicMain.GetSafeHwnd());
	this->SetTimer(WM_TIMER, 30, NULL);
	CMyBitmap::GameCameraCreate();
	DXSoundinit ( this->GetSafeHwnd ( ) ) ;
	g_hGameWnd = this->GetSafeHwnd();
	m_nMouseOperate = _MOUSE_OPT_NONE;
	m_ctrlSliderMouse.SetRangeMax(100);
	m_ctrlSliderMouse.SetRangeMin(0);
	m_ctrlSliderMouse.SetPos(30);
	m_ctrlSliderMouse.ShowWindow(SW_SHOW);
	m_bMouseGrideBegin = false;
	this->LoadAreaList();
	
	m_strAltitude = "0";
	m_nAititude = 0;
	m_p2DMapCoverObj = NULL;
	m_p2DMapTerrainObj = NULL;
	m_pMapSound = NULL;
	m_p3DMapEffect = NULL;
	m_bScrInfo = true;
	g_objGameMap.m_bShowMiniMap = false;
	g_objGameMap.CleanForEditor();
	
	
	g_objGameMap.ClearRes ();
	g_objGameMap.SetShowRes (false);
	
	this->ResetAltData ();
	this->FlashLayer();
	this->UpdateData(false);
}
void CArchitectDlg::LoopCover()
{
	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer (true, true, D3DCOLOR_XRGB(0, 0, 255));
	CMySize sizeScr;
	sizeScr.iWidth = _SCR_WIDTH;
	sizeScr.iHeight = _SCR_HEIGHT;
	CMyBitmap::GameCameraBuild(sizeScr);
	
	extern CCoverDialog* g_pCoverDialog;
	MYASSERT(g_pCoverDialog);
	int nIndex = g_pCoverDialog->m_ctrlList.GetCurSel();
	if((nIndex >= 0) && (nIndex < g_pCoverDialog->m_setCover.size()))
	{
		CoverInfo* pInfo = g_pCoverDialog->m_setCover[nIndex];
		if(pInfo)
		{
			CAni* pAni = g_objGameDataSet.GetDataAni(pInfo->szAniFile, pInfo->szAniIndex);
			if(pAni)
			{
				int nFrameAmount = pAni->GetFrameAmount();
				int nFrameIndex = ((::TimeGet() - g_pCoverDialog->m_dwTimeBegin)/g_pCoverDialog->m_dwFrameIntercal)%nFrameAmount;
				pAni->Show(nFrameIndex, 0, 0);
			}
		}
	}
	CMyPos posOffset;
	posOffset.x = g_pCoverDialog->m_nX;
	posOffset.y = g_pCoverDialog->m_nY;

    CMyBitmap::ShowLine(posOffset.x-32, posOffset.y, posOffset.x+32, posOffset.y, 0xffffff);
    CMyBitmap::ShowLine(posOffset.x, posOffset.y-16, posOffset.x, posOffset.y+16, 0xffffff);

    CMyPos posA =  posOffset;
    CMyPos posB, posC, posD;
	int nDataW = g_pCoverDialog->m_nW;
	int nDataH = g_pCoverDialog->m_nH;
    posB.x = posA.x - 32*nDataW;
    posB.y = posA.y - 16*nDataW;

    posC.x = posA.x - 32*nDataW+32*nDataH;
    posC.y = posA.y - 16*nDataW-16*nDataH;

    posD.x = posA.x + 32*nDataH;
    posD.y = posA.y - 16*nDataH;

    CMyBitmap::ShowLine(posA.x, posA.y+16, posB.x, posB.y+16, 0xffffff);
    CMyBitmap::ShowLine(posC.x, posC.y+16, posB.x, posB.y+16, 0xffffff);
    CMyBitmap::ShowLine(posC.x, posC.y+16, posD.x, posD.y+16, 0xffffff);
    CMyBitmap::ShowLine(posA.x, posA.y+16, posD.x, posD.y+16, 0xffffff);

	CMyPos posMouse;
	int nEvent = ::MouseCheck(posMouse.x, posMouse.y);
	if(nEvent != _MOUSE_NONE)
	{
		g_pCoverDialog->m_nX = posMouse.x;
		g_pCoverDialog->m_nY = posMouse.y;
		char szTemp[64];
		sprintf(szTemp, "%d", posMouse.x);
		g_pCoverDialog->m_strX = szTemp;
		sprintf(szTemp, "%d", posMouse.y);
		g_pCoverDialog->m_strY = szTemp;
		g_pCoverDialog->UpdateData(false);
	}
	CMyBitmap::GameCameraSet(_SCR_WIDTH/2, _SCR_HEIGHT/2);

	CMyBitmap::End3D();
	CMyBitmap::Flip();
	
	g_objGameDataSet.Process();
	::MouseProcess();
}
void CArchitectDlg::Loop()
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
	posView.x += m_nViewOffsetX*_NORMAL_SCALE/g_objGameMap.GetScale();
	posView.y += m_nViewOffsetY*_NORMAL_SCALE/g_objGameMap.GetScale();
	this->ProcessMouseGride();
	if(g_pSetViewDialog->m_bBgLimit)
		g_objGameMap.SetViewPos(posView);
	else
		g_objGameMap.SetViewPos(posView, false, false);

	g_objGameMap.Show();
	
	BOOL bMiniMap = this->ProcessMiniMap();

	if(m_bMouseGrideBegin)
		this->ShowMouseGride();
	else
	{
		if(!bMiniMap)
			this->ProcessTerrain();
	}

	if (-1 != m_iAltMouseCount)
	{
		ShowAltLine();
	}

	g_objGameMap.ShowCell(g_pSetViewDialog->m_bShowCell, g_pSetViewDialog->m_bShowMask, g_pSetViewDialog->m_bShowArea, g_pSetViewDialog->m_bShowAltitude);
	g_objGameMap.ShowCellRange();
	CTerrainLayer* pLayer = g_objGameMap.GetTerrainLayer();
	MYASSERT(pLayer);
	pLayer->ShowRegion(g_pSetViewDialog->m_ctrlRegionShow.GetCurSel());
	if(g_pSetViewDialog->m_bScrInfo)
		this->ShowMouseInfo();
	this->ShowMiniMap();
	g_objGameMap.Process(NULL);

	CMyBitmap::End3D();
	CMyBitmap::Flip();

	::DXProcessSound(posView.x+_SCR_WIDTH/2, posView.y+_SCR_HEIGHT/2);

	g_objGameDataSet.Process();
	::MouseProcess();
}
void CArchitectDlg::Destroy()
{
	g_objGameDataSet.Destroy();
	CMyBitmap::Quit3D();
}
void CArchitectDlg::OnSaveDMap()
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("数据地图文件1.0\0*.DMap\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("存储数据地图文件1.0"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_OVERWRITEPROMPT,
						 0, 0,
                         TEXT(".DMap"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetSaveFileName( &ofn ) )
		{
			return;
		}
	}
	catch(...)
	{

	}
	g_objGameMap.SaveDataMap(strFileName);
	g_objGameMap.SaveMapRes (strFileName);
}
void CArchitectDlg::OnSaveTMap()
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("文本地图文件1.0\0*.TMap\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("文本数据地图文件1.0"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_OVERWRITEPROMPT,
						 0, 0,
                         TEXT(".TMap"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetSaveFileName( &ofn ) )
		{
			return;
		}
	}
	catch(...)
	{

	}
	g_objGameMap.SaveTextMap(strFileName);
	g_objGameMap.SaveMapRes (strFileName);
}
void CArchitectDlg::OnOpenTMap()
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("文本地图文件1.0\0*.TMap\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开文本地图文件1.0"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
						 0, 0,
                         TEXT(".TMap"), 0, NULL, NULL };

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

	g_objGameMap.LoadTextMap(strFileName);
	g_objGameMap.CleanForEditor();

	g_objGameMap.ClearRes ();
	g_objGameMap.SetShowRes (false);
	g_objGameMap.LoadMapRes (strFileName);
	
	CMyPos posDefaultView = {0, 0};
	g_objGameMap.SetViewPos(posDefaultView);
	this->FlashLayer();
}

void CArchitectDlg::OnOpenDMap()
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("数据地图文件1.0\0*.DMap\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开数据地图文件1.0"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
						 0, 0,
                         TEXT(".DMap"), 0, NULL, NULL };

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

	g_objGameMap.LoadDataMap(strFileName);
	g_objGameMap.CleanForEditor();

	g_objGameMap.ClearRes ();
	g_objGameMap.LoadMapRes(strFileName);	
	g_objGameMap.SetShowRes (false);
	
	CMyPos posDefaultView = {0, 0};
	g_objGameMap.SetViewPos(posDefaultView);
	this->FlashLayer();

}
void CArchitectDlg::ProcessViewPos()
{
	BOOL bLeftShift = GetKeyState( VK_LSHIFT ) >> 12;
	if(!bLeftShift)
		return;

	CMyPos posMouse = {0, 0};
	::MouseCheck(posMouse.x, posMouse.y);
	
	int nOffset = this->m_ctrlSliderMouse.GetPos();

	if(posMouse.x < 300)
		m_nViewOffsetX = -nOffset;
	if(posMouse.x > _SCR_WIDTH - 300)
		m_nViewOffsetX = nOffset;

	if(posMouse.y < 200)
		m_nViewOffsetY = -nOffset;
	if(posMouse.y > _SCR_HEIGHT - 200)
		m_nViewOffsetY = nOffset;
}
BOOL CArchitectDlg::ProcessMiniMap()
{
	if(!g_pSetViewDialog->m_bMinMap)
		return false;
	CMySize sizeMinMap = {0, 0};
	CMySize sizeBg = {0, 0};

	g_objGameMap.GetBgSize(sizeBg);
	if(sizeBg.iHeight >= sizeBg.iWidth)
	{
		sizeMinMap.iHeight = 256;
		sizeMinMap.iWidth = 256*sizeBg.iWidth/sizeBg.iHeight;
	}
	else
	{
		sizeMinMap.iWidth = 256;
		sizeMinMap.iHeight = 256*sizeBg.iHeight/sizeBg.iWidth;
	}
	if(GetKeyState(VK_LCONTROL) >> 12)  	
	{
		CMyPos posMouse;
		::MouseCheck(posMouse.x, posMouse.y);
		CMyPos posMinMap;
		posMinMap.x = _SCR_WIDTH - sizeMinMap.iWidth;
		posMinMap.y = 0;
		if((posMouse.x < posMinMap.x) || 
			(posMouse.y < posMinMap.y) ||
			(posMouse.x >= _SCR_WIDTH) ||
			(posMouse.y >= posMinMap.y + sizeMinMap.iHeight))
			return false;
		
		CMySize sizeWorld;
		g_objGameMap.GetWorldSize(sizeWorld);
		CMyPos posView;

		if(sizeMinMap.iWidth == 0)
			sizeMinMap.iWidth = 1;
		posView.x = sizeBg.iWidth * (posMouse.x - _SCR_WIDTH + sizeMinMap.iWidth) / sizeMinMap.iWidth;

		if(sizeMinMap.iHeight == 0)
			sizeMinMap.iHeight = 1;
		posView.y = sizeBg.iHeight * (posMouse.y) / sizeMinMap.iHeight;
		
		UINT uBgWorldX, uBgWorldY;
		g_objGameMap.GetBgWorldPos(uBgWorldX, uBgWorldY);
		posView.x += uBgWorldX;
		posView.y += uBgWorldY;


		g_objGameMap.SetViewPos(posView, false, false);
		return true;
	}
	return false;
}
void CArchitectDlg::ShowMiniMap()
{
	if(!g_pSetViewDialog->m_bMinMap)
		return;
	CMySize sizeMinMap = {0, 0};
	CMySize sizeBg = {0, 0};
	g_objGameMap.GetBgSize(sizeBg);
	
	if(sizeBg.iHeight >= sizeBg.iWidth)
	{
		sizeMinMap.iHeight = 256;
		if(sizeBg.iHeight == 0)
			sizeBg.iHeight = 1;
		sizeMinMap.iWidth = 256*sizeBg.iWidth/sizeBg.iHeight;
	}
	else
	{
		sizeMinMap.iWidth = 256;
		if(sizeBg.iWidth == 0)
			sizeBg.iWidth = 1;
		sizeMinMap.iHeight = 256*sizeBg.iHeight/sizeBg.iWidth;
	}
	
	CMyPos posMinMap;
	posMinMap.x = _SCR_WIDTH - sizeMinMap.iWidth;
	posMinMap.y = 0;
	CMyBitmap::ShowBlock(posMinMap.x, posMinMap.y, _SCR_WIDTH, sizeMinMap.iHeight, 0xff0000ff);
	CMyBitmap::ShowRect(posMinMap.x, posMinMap.y, _SCR_WIDTH, sizeMinMap.iHeight, 0xff00ffff);
	
	CMyPos posIcon = {1, 1};
	CMyPos posView;
	g_objGameMap.GetBgViewport(posView.x, posView.y);
	if(sizeBg.iWidth == 0)
		sizeBg.iWidth = 1;
	posIcon.x = posView.x * sizeMinMap.iWidth / sizeBg.iWidth;
	if(sizeBg.iHeight == 0)
		sizeBg.iHeight = 1;
	posIcon.y = posView.y * sizeMinMap.iHeight / sizeBg.iHeight;

	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	CMyBitmap::ShowString(_SCR_WIDTH - sizeMinMap.iWidth + posIcon.x - sizeFont.iWidth,
					posIcon.y - sizeFont.iWidth, 0xffffff, "★");
}
void CArchitectDlg::ProcessMouseGride()
{
	if((m_nMouseOperate != _MOUSE_OPT_SETMASK) &&
		(m_nMouseOperate != _MOUSE_OPT_CLEARMASK) &&
		(m_nMouseOperate != _MOUSE_OPT_SETAREA) &&
		(m_nMouseOperate != _MOUSE_OPT_SETALTITUDE) &&
		(m_nMouseOperate != _MOUSE_OPT_ADDREGION) &&
		(m_nMouseOperate != _MOUSE_OPT_COPYCOVER) &&
		(m_nMouseOperate != _MOUSE_OPT_SETRESOURCE) &&
		(m_nMouseOperate != _MOUSE_OPT_DELRESOURCE) )
	{
		m_bMouseGrideBegin = false;
		return;
	}

	int nEvent, x, y;
	nEvent = ::MouseCheck(x, y);
	if(!m_bMouseGrideBegin)
	{
		if(nEvent == _MOUSE_RIGHTCLICK)
		{
			m_bMouseGrideBegin = true;
			g_objGameMap.Mouse2Cell(x, y, m_posMouseStart.x, m_posMouseStart.y);
		}
		return;
	}

	if(nEvent == _MOUSE_RIGHTCLICK)
	{
		this->EndMouseGride();
		m_bMouseGrideBegin = false;
		return;
	}

	if(nEvent == _MOUSE_CLICK)
	{
		m_bMouseGrideBegin = false;
		return;
	}
}
void CArchitectDlg::ShowMouseGride()
{
	if(!m_bMouseGrideBegin)
		return;
	int nEvent, x, y;
	nEvent = ::MouseCheck(x, y);
	CMyPos posMouseEnd;
	g_objGameMap.Mouse2Cell(x, y, posMouseEnd.x, posMouseEnd.y);

	int nBeginX, nEndX, nBeginY, nEndY;
	if(m_posMouseStart.x < posMouseEnd.x)
	{
		nBeginX = m_posMouseStart.x;
		nEndX = posMouseEnd.x;
	}
	else
	{
		nEndX = m_posMouseStart.x;
		nBeginX = posMouseEnd.x;
	}

	if(m_posMouseStart.y < posMouseEnd.y)
	{
		nBeginY = m_posMouseStart.y;
		nEndY = posMouseEnd.y;
	}
	else
	{
		nEndY = m_posMouseStart.y;
		nBeginY = posMouseEnd.y;
	}

	for(int j = nBeginY; j < nEndY; j++)
	{
		for(int i = nBeginX; i < nEndX; i++)
		{
			CellInfo* pInfo = g_objGameMap.GetCell(i, j);
			if(pInfo)
			{
				if((j == nBeginY) || (j == nEndY-1) || (i == nBeginX) || (i == nEndX-1))
				{
					CMyPos posScr;
					g_objGameMap.Cell2Screen(i, j, posScr.x, posScr.y);
					CMySize sizeFont;
					CMyBitmap::GetFontSize(sizeFont);
					posScr.x -= sizeFont.iWidth/2;
					posScr.y -= sizeFont.iHeight/2;
					g_objGameMap.MapScaleShowPos(posScr.x, posScr.y);
					CMyBitmap::ShowString(posScr.x, posScr.y, 0xffff00, "★");
				}
			}
		}
	}
}

void CArchitectDlg::EndMouseGride()
{
	if(!m_bMouseGrideBegin)
		return;
	int nEvent, x, y;
	nEvent = ::MouseCheck(x, y);
	CMyPos posMouseEnd;
	g_objGameMap.Mouse2Cell(x, y, posMouseEnd.x, posMouseEnd.y);

	int nBeginX, nEndX, nBeginY, nEndY;
	if(m_posMouseStart.x < posMouseEnd.x)
	{
		nBeginX = m_posMouseStart.x;
		nEndX = posMouseEnd.x;
	}
	else
	{
		nEndX = m_posMouseStart.x;
		nBeginX = posMouseEnd.x;
	}

	if(m_posMouseStart.y < posMouseEnd.y)
	{
		nBeginY = m_posMouseStart.y;
		nEndY = posMouseEnd.y;
	}
	else
	{
		nEndY = m_posMouseStart.y;
		nBeginY = posMouseEnd.y;
	}
	
	for(int j = nBeginY; j < nEndY; j++)
	{
		for(int i = nBeginX; i < nEndX; i++)
		{
			CellInfo* pInfo = g_objGameMap.GetCell(i, j);
			if(pInfo)
			{
				switch(m_nMouseOperate)
				{
				case _MOUSE_OPT_SETRESOURCE:
					g_objGameMap.PutCellRes (i,j,g_pResourceDialog->m_idResTmp);
					break;
				case _MOUSE_OPT_DELRESOURCE:
					g_objGameMap.DelCellRes (i,j);
					break;
				case _MOUSE_OPT_COPYCOVER:
					{
						CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
						MYASSERT(pLayer);
						CMyPos posCell = {i, j};
						C2DMapCoverObj* pObj = pLayer->GetMapCoverObj(posCell);

						if(pObj)
						{
							C2DMapCoverObj* pNewObj = new C2DMapCoverObj;
							memcpy(pNewObj, pObj, sizeof(C2DMapCoverObj));
							posCell.x = i-nBeginX;
							posCell.y = j-nBeginY;
							pNewObj->SetPos(posCell);
							m_setMapCoverObj.push_back(pNewObj);
							m_setMapCoverObjPos.push_back(posCell);
							pLayer->AddMapObj(pNewObj);
						}						
					}
					break;
				case _MOUSE_OPT_SETMASK:
					{
						pInfo->m_infoLayer.usMask = 1;
					}
					break;
				case _MOUSE_OPT_CLEARMASK:
					{
						pInfo->m_infoLayer.usMask = 0;
					}
					break;
				case _MOUSE_OPT_SETAREA:
					{
						pInfo->m_infoLayer.usTerrain = this->m_ctrlAreaList.GetCurSel();
					}
					break;
				case _MOUSE_OPT_SETALTITUDE:
					{
						pInfo->m_infoLayer.sAltitude = m_nAititude;
					}
					break;
				}
			}
		}
	}
	if(m_nMouseOperate == _MOUSE_OPT_ADDREGION)
	{
		C2DMapRegion* pRegion = C2DMapRegion::CreateNew(nBeginX, nBeginY, nEndX-nBeginX, nEndY-nBeginY);

		RegionInfo* pInfo = pRegion->GetInfo();
		pInfo->m_dwType = g_pSetViewDialog->m_ctrlRegionShow.GetCurSel();
		CTerrainLayer* pTLayer = g_objGameMap.GetTerrainLayer();
		MYASSERT(pTLayer);
		pTLayer->AddRegion(pRegion);
	}
}
void CArchitectDlg::ProcessTerrain()
{
	int nEvent, x, y;
	nEvent = ::MouseCheck(x, y);
	CMyPos posCell;
	g_objGameMap.Mouse2Cell(x, y, posCell.x, posCell.y);
	switch(m_nMouseOperate)
	{
		case _MOUSE_OPT_ADD3DEFFECT:
		{
			CMyPos posWorld;
			g_objGameMap.Screen2World(x, y, posWorld.x, posWorld.y);
			if(m_p3DMapEffect)
				m_p3DMapEffect->SetWorldPos(posWorld);
			if(m_p3DMapEffect && nEvent == _MOUSE_CLICK)
			{
				m_p3DMapEffect = C3DMapEffectNew::CreateNew(posWorld, 
						m_StringBuffer.GetBuffer(0), false, true);
				m_p3DMapEffect->SetRotate(m_fAngleZ * D3DX_PI / 180, m_fAngleX * D3DX_PI / 180);
				((C3DMapEffectNew*)m_p3DMapEffect)->SetScale(m_fScaleX, m_fScaleY, m_fScaleZ);
				g_objGameMap.AddInteractiveObj(m_p3DMapEffect);
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				m_nMouseOperate = _MOUSE_OPT_NONE;
				m_p3DMapEffect->Die();
				m_p3DMapEffect = NULL;
			}
		}
		break;
		case _MOUSE_OPT_DEL3DEFFECT:
		{
			CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
			MYASSERT(pLayer);
			C3DMapEffect* pEffect = pLayer->Get3DFocusMapEffect();

			if(pEffect && nEvent == _MOUSE_CLICK)
				pEffect->Die();
			if(nEvent == _MOUSE_RIGHTCLICK)
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
		}
		break;
		case _MOUSE_OPT_MODIFY3DEFFECT:
		{
			CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
			MYASSERT(pLayer);
			C3DMapEffect* pEffect = pLayer->Get3DFocusMapEffect();

			if(pEffect && nEvent == _MOUSE_CLICK && MAP_3DEFFECTNEW == pEffect->GetObjType())
			{
				pEffect->SetRotate(m_fAngleZ * D3DX_PI / 180, m_fAngleX * D3DX_PI / 180);
				((C3DMapEffectNew*)pEffect)->SetScale(m_fScaleX, m_fScaleY, m_fScaleZ);
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
		}
		break;
		case _MOUSE_OPT_DELSOUNDOBJ:
		{
			CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
			MYASSERT(pLayer);
			CMapSound* pSound = pLayer->GetFocusSound();
			if(pSound && nEvent == _MOUSE_CLICK)
			{
				pLayer->DelObj(pSound);
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}
		}
		break;
		case _MOUSE_OPT_ADDSOUNDOBJ:
		{
			CMyPos posWorld;
			g_objGameMap.Screen2World(x, y, posWorld.x, posWorld.y);
			if(m_pMapSound)
			{
				m_pMapSound->SetWorldPos(posWorld);
			}
			if(nEvent == _MOUSE_CLICK)
			{
				CMyPos posWorld={0, 0};
				m_pMapSound = CMapSound::CreateNew(posWorld, m_iRange, 
											m_iVolume, m_StringBuffer.GetBuffer(0), m_uInterval);
				g_objGameMap.AddInteractiveObj(m_pMapSound);
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				pLayer->DelObj(m_pMapSound);
				m_pMapSound = NULL;
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}
		}
		break;

		case _MOUSE_OPT_COPYCOVER:
		{
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}
		}
		break;

		case _MOUSE_OPT_PASTCOVER:
		{
			if(nEvent == _MOUSE_CLICK)
			{
				int nAmount = m_setMapCoverObj.size();
				for(int i = 0; i < nAmount; i ++)
				{
					C2DMapCoverObj* pObj = m_setMapCoverObj[i];
					if(!pObj)
						continue;
					C2DMapCoverObj* pNewObj = new C2DMapCoverObj;
					if(pNewObj)
					{
						memcpy(pNewObj, pObj, sizeof(C2DMapCoverObj));
						CMyPos posObj = m_setMapCoverObjPos[i];
						posObj.x += posCell.x;
						posObj.y += posCell.y;
						pNewObj->SetPos(posObj);
						g_objGameMap.AddInteractiveObj(pNewObj);
					}
				}
			}
			else if(nEvent == _MOUSE_RIGHTCLICK)
			{
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
				int nAmount = m_setMapCoverObj.size();
				for(int i = 0; i < nAmount; i ++)
				{
					C2DMapCoverObj* pObj = m_setMapCoverObj[i];
					if(!pObj)
						continue;
					CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
					MYASSERT(pLayer);
					pLayer->DelObj(pObj);
					m_setMapCoverObj.clear();
					m_setMapCoverObjPos.clear();
				}
			}
			else
			{
				int nAmount = m_setMapCoverObj.size();
				for(int i = 0; i < nAmount; i ++)
				{
					C2DMapCoverObj* pObj = m_setMapCoverObj[i];
					if(!pObj)
						continue;
					CMyPos posObj = m_setMapCoverObjPos[i];
					posObj.x += posCell.x;
					posObj.y += posCell.y;
					pObj->SetPos(posObj);
				}
			}
		}
		break;

		case _MOUSE_OPT_PUTCOVER:
		{
			if(m_p2DMapCoverObj)
				m_p2DMapCoverObj->SetPos(posCell);
			if(nEvent == _MOUSE_CLICK)
			{
				C2DMapCoverObj* pObj = new C2DMapCoverObj;
				if(m_p2DMapCoverObj)
				{
					memcpy(pObj, m_p2DMapCoverObj, sizeof(C2DMapCoverObj));
					g_objGameMap.AddInteractiveObj(pObj);
				}

				CMyPos posMask;

				g_objGameMap.Mouse2Cell(x, y, posMask.x, posMask.y);

				if (m_bCoverMasked)
				{
					for (int x = posMask.x; x > posMask.x - m_dwWidth ; x--)
					{
						for (int y = posMask.y; y > posMask.y - m_dwHeight; y--)
						{
							CellInfo* pInfo = g_objGameMap.GetCell(x, y);
							if(pInfo)
							{
								pInfo->m_infoLayer.usMask = 1;
							}
						}
					}
				}
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				pLayer->DelObj(m_p2DMapCoverObj);
				m_p2DMapCoverObj = NULL;
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}

		}
		break;

		case _MOUSE_OPT_PUTTERRAIN:
		{
			if(m_p2DMapTerrainObj)
				m_p2DMapTerrainObj->SetPos(posCell);
			if(nEvent == _MOUSE_CLICK)
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				pLayer->PlaceTerrainObj(m_p2DMapTerrainObj);
				m_p2DMapTerrainObj = NULL;
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}
			if(nEvent == _MOUSE_RIGHTCLICK)
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				pLayer->DelObj(m_p2DMapTerrainObj);
				m_p2DMapTerrainObj = NULL;
				this->m_nMouseOperate = _MOUSE_OPT_NONE;
			}
		}
		break;

	}

	if((nEvent == _MOUSE_CLICK) && (m_nMouseOperate == _MOUSE_OPT_SELECTREGION))
	{
		CTerrainLayer* pLayer = g_objGameMap.GetTerrainLayer();
		MYASSERT(pLayer);
		extern CDialogRegion* g_pRegionDialog;
		g_pRegionDialog->SetRegion(pLayer->GetRegion(posCell, g_pSetViewDialog->m_ctrlRegionShow.GetCurSel()));
		return;
	}
	if((nEvent == _MOUSE_CLICK) && (m_nMouseOperate == _MOUSE_OPT_DELREGION))
	{
		CTerrainLayer* pLayer = g_objGameMap.GetTerrainLayer();
		MYASSERT(pLayer);
		pLayer->DelRegion(posCell, g_pSetViewDialog->m_ctrlRegionShow.GetCurSel());
		return;
	}
	

	if(nEvent == _MOUSE_CLICK || GetKeyState( VK_LCONTROL ) >> 12)
	{
		CellInfo* pInfo = g_objGameMap.GetCell(posCell.x, posCell.y);
		if(!pInfo)
			return;
		switch(m_nMouseOperate)
		{
		case _MOUSE_OPT_SETRESOURCE:
			g_objGameMap.PutCellRes (posCell.x,posCell.y,g_pResourceDialog->m_idResTmp);
			break;
		case _MOUSE_OPT_DELRESOURCE:
			g_objGameMap.DelCellRes (posCell.x,posCell.y);
			break;
		case _MOUSE_OPT_SETMASK:
			{
				pInfo->m_infoLayer.usMask = 1;
			}
			break;
		case _MOUSE_OPT_CLEARMASK:
			{
				pInfo->m_infoLayer.usMask = 0;
			}
			break;
		case _MOUSE_OPT_SETAREA:
			{
				pInfo->m_infoLayer.usTerrain = this->m_ctrlAreaList.GetCurSel();
			}
			break;
		case _MOUSE_OPT_SETALTITUDE:
			{
				pInfo->m_infoLayer.sAltitude = m_nAititude;
			}
			break;
		case _MOUSE_OPT_DELEXIT:
			{
				CTerrainLayer* pLayer = g_objGameMap.GetTerrainLayer();
				if(pLayer)
				{
					pLayer->DelPassage(posCell);
				}
			}
			break;
		case _MOUSE_OPT_ADDEXIT:
			{
				CTerrainLayer* pLayer = g_objGameMap.GetTerrainLayer();
				if(pLayer)
				{
					pLayer->AddPassage(posCell, atoi(m_strPassage));
				}
			}
			break;
		case _MOUSE_OPT_DELCOVER:
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				C2DMapCoverObj* pObj = pLayer->GetMapCoverObj(posCell);
				if(pObj)
					pLayer->DelObj(pObj);
			}
			break;
		case _MOUSE_OPT_DELTERRAIN:
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				MYASSERT(pLayer);
				pLayer->DelObj(pLayer->Get2DFocusMapTerrainObj());
			}
			break;
		}
	}
}
void CArchitectDlg::LoadAreaList()
{
     char szTitle[255];
     char szSubTitle[255];
     char szFile[]="terrian.ini";

     strcpy(szTitle, "文件头信息");
     strcpy(szSubTitle, "地形数量");
     int nAmount;
     if(!IniDataGet(szFile, szTitle, szSubTitle, nAmount))
		 return;

     for(int n = 0; n < nAmount; n ++)
     {
		 sprintf(szTitle, "地形%d", n);
		 strcpy(szSubTitle, "描述");
		 char szTemp[255]="";
		 IniStrGet(szFile, szTitle, szSubTitle, szTemp);
		 m_ctrlAreaList.InsertString(n, szTemp);
		 sprintf(szTitle, "地形%d", n);
		 strcpy(szSubTitle, "标志");
		 strcpy(szTemp, "");
		 IniStrGet(szFile, szTitle, szSubTitle, szTemp);
		 strcpy(g_szTerrianFlag[n], szTemp);
     }
	 m_ctrlAreaList.SetCurSel(0);
}
void CArchitectDlg::ShowMouseInfo()
{
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	char szInfo[1024];
	CMyPos posScr, posCell, posWorld;
	::MouseCheck(posScr.x, posScr.y);
	g_objGameMap.Screen2Cell(posScr.x, posScr.y, posCell.x, posCell.y);
	g_objGameMap.Screen2World(posScr.x, posScr.y, posWorld.x, posWorld.y);
	
	CMyBitmap::ShowBlock(0, 0, _SCR_WIDTH, sizeFont.iHeight*2, 0x77000000);
	sprintf(szInfo, "鼠标信息:屏幕坐标(%03d %03d) 格子坐标(%05d %05d) 世界坐标(%05d %05d)", 
			posScr.x, posScr.y, posCell.x, posCell.y, posWorld.x, posWorld.y);
	CMyBitmap::ShowString(0, 0, 0xffff00, szInfo);
	switch(m_nMouseOperate)
	{
		case _MOUSE_OPT_NONE:
			strcpy(szInfo, "当前操作:无操作");
			break;
		case _MOUSE_OPT_SETMASK:		
			strcpy(szInfo, "当前操作:设置掩码");
			break;
		case _MOUSE_OPT_CLEARMASK:	
			strcpy(szInfo, "当前操作:清除掩码");
			break;
		case _MOUSE_OPT_SETAREA:		
			strcpy(szInfo, "当前操作:设置地形");
			break;
		case _MOUSE_OPT_SETALTITUDE:
			strcpy(szInfo, "当前操作:设置高度");
			break;
		case _MOUSE_OPT_ADDEXIT:
			strcpy(szInfo, "当前操作:添加出口");
			break;
		case _MOUSE_OPT_DELEXIT:
			strcpy(szInfo, "当前操作:删除出口");
			break;
		case _MOUSE_OPT_PUTCOVER:
			strcpy(szInfo, "当前操作:放置遮罩");
			break;
		case _MOUSE_OPT_DELCOVER:
			strcpy(szInfo, "当前操作:删除遮罩");
			break;
		case _MOUSE_OPT_PUTTERRAIN:
			strcpy(szInfo, "当前操作:放置地形物件");
			break;
		case _MOUSE_OPT_DELTERRAIN:
			strcpy(szInfo, "当前操作:删除地形物件");
			break;
		case _MOUSE_OPT_ADDSOUNDOBJ:
			strcpy(szInfo, "当前操作：添加声音物件");
			break;
		case _MOUSE_OPT_DELSOUNDOBJ:
			strcpy(szInfo, "当前操作：删除声音物件");
			break;
		case _MOUSE_OPT_GETSOUNDOBJ:
			strcpy(szInfo, "当前操作：拾取声音物件");
			break;
		case _MOUSE_OPT_ADD3DEFFECT:
			strcpy(szInfo, "当前操作：添加3D特效");
			break;
		case _MOUSE_OPT_DEL3DEFFECT:
			strcpy(szInfo, "当前操作：删除3D特效");
			break;
		case _MOUSE_OPT_MODIFY3DEFFECT:
			strcpy(szInfo, "当前操作：修改3D特效");
			break;
		case _MOUSE_OPT_SELECTREGION:
			strcpy(szInfo, "当前操作：选择Region");
			break;
		case _MOUSE_OPT_ADDREGION:
			strcpy(szInfo, "当前操作：添加Region");
			break;
		case _MOUSE_OPT_DELREGION:
			strcpy(szInfo, "当前操作：删除Region");
			break;
		case _MOUSE_OPT_SETRESOURCE:
			sprintf(szInfo, "当前操作：添加资源: %s[%d]", g_pResourceDialog->m_szResName,g_pResourceDialog->m_idResTmp);
			break;
		case _MOUSE_OPT_DELRESOURCE:
			strcpy(szInfo, "当前操作：删除资源");
			break;
	}
	CMyBitmap::ShowString(0, sizeFont.iHeight, 0xffff00, szInfo);
		

	switch(m_nMouseOperate)
	{
	case _MOUSE_OPT_SETAREA:
		{
			int nIndex = this->m_ctrlAreaList.GetCurSel();
			if(nIndex > 0)
			{
				char szInfo[16];
				strcpy(szInfo, g_szTerrianFlag[nIndex]);
				CMyBitmap::ShowString(posScr.x+20, posScr.y-15, 0xffff00, szInfo);
			}
		}
		break;
	case _MOUSE_OPT_SETALTITUDE:
		{
			char szInfo[16];
			sprintf(szInfo, "%d", m_nAititude);
			CMyBitmap::ShowString(posScr.x+10, posScr.y-10, 0xffff00, szInfo);
		}
		break;
	}
}

void CArchitectDlg::FlashLayer()
{
	this->m_ctrlList.ResetContent();
	int nAmount = g_objGameMap.GetLayerAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = g_objGameMap.GetLayerByIndex(i);
		if(pLayer)
		{
			switch(pLayer->GetType())
			{
			case CMapLayer::LAYER_TERRAIN:
				this->m_ctrlList.InsertString(i, "地形层【不可删除】");
				break;
			case CMapLayer::LAYER_INTERACTIVE:
				this->m_ctrlList.InsertString(i, "交互层【不可删除】");
				break;
			case CMapLayer::LAYER_SURFACE:
				this->m_ctrlList.InsertString(i, "地表层【不可删除】");
				break;
			case CMapLayer::LAYER_SCENE:
				this->m_ctrlList.InsertString(i, "景物层");
				break;
			}
		}
	}
}
