#include "m_map.h"
#include "basefunc.h"
#include "3dgamemap.h"
#include "role.h"
#include "gameplayerset.h"
#include "hero.h"
#include "allmsg.h"
#include "gamemsg.h"
#include "allchanel.h"
#include "GameDataSet.h"
#include "Rc5_321216.h"
#include "LocalEncrypt.h"

#define	REPLAY_OK_STR		"ANSWER_OK"

HWND	g_hMyWnd	=NULL;
UINT	g_uStatus	=_STATUS_NONE;

const unsigned char RC5PASSWORD_KEY[] = {0x3C, 0xDC, 0xFE, 0xE8, 0xC4, 0x54, 0xD6, 0x7E,0x16, 0xA6, 0xF8, 0x1A, 0xE8, 0xD0, 0x38, 0xBE};

int GameLoginServer(const char* pszAccount, const char* pszPsw, const char* pszServer, const char* pszServerName)
{
	g_objHero.Reset();

#ifdef _ACCOUNT_DISABLE
	if (!g_objNetwork.Init(pszServer, _PORT_GAMESERVER))
	{
		g_uStatus	=_STATUS_EXIT;

		char szMsg[256];
		sprintf(szMsg, "Cannot reach the server. It may be under maintenance, or the network is busy. Please try again later.");
		g_objEntrance.AddMsg(szMsg);

		return -1;
	}

	g_uStatus	=_STATUS_LOGIN;
		
	CMsgLogin msg;
	if (msg.Create(_VERSION, pszAccount, pszPsw))
		msg.Send();

	return 0;

#else
	if (!g_objNetwork.Init(pszServer, _PORT_ACCOUNTSERVER))
	{
		g_uStatus	=_STATUS_EXIT;

		char szMsg[256];
		sprintf(szMsg, "Cannot reach the server. It may be under maintenance, or the network is busy. Please try again later.");
		g_objEntrance.AddMsg(szMsg);

		::Sleep(5000);
		return -1;
	}

	char szPwdCopy[16];
	strcpy(szPwdCopy, pszPsw);
	CRc5_321216* pRc5 = new(CRc5_321216);
	if(!pRc5)
		return -1;
	pRc5->Rc5InitKey(RC5PASSWORD_KEY);
	pRc5->Rc5Encrypt(szPwdCopy, 16);
	delete(pRc5);
	pRc5 = NULL;

	CMsgAccount msg;
	if (msg.Create(pszAccount, szPwdCopy, pszServerName))
		msg.Send();

	g_uStatus	=_STATUS_ACCOUNT;
	return 0;
#endif
}

void GameScreenMsg(const char* pszMsg)
{
	if (!pszMsg)
		return;

	int nScrWidth=0, nScrHeight=0;
	CMyBitmap::GetScreenSize(nScrWidth, nScrHeight);

	int nFontWidth=0, nFontHeight=0;
	nFontHeight	=CMyBitmap::GetFontSize();
	nFontWidth	=nFontHeight/2;

	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer ( true, true, D3DCOLOR_XRGB ( 0, 0, 0 ) );

	int nShowX	=(nScrWidth-strlen(pszMsg)*nFontWidth)/2;
	int nShowY	=(nScrHeight-nFontHeight)/2;

	CMyBitmap::ShowString(nShowX, nShowY, 0x00ffffff, pszMsg);

	CMyBitmap::End3D ();
	CMyBitmap::Flip ();
}

BOOL GameInit(HWND hWnd)
{
	g_hMyWnd	=hWnd;
	
	if (!CMyBitmap::Init3DEx (	hWnd,
								_SCR_WIDTH,
								_SCR_HEIGHT,
								1,
								1))
		return false;				                  
	
	MYASSERT (CMyBitmap::GameFontCreate());

	g_objHero.Create(2);

#ifdef _NETWORK_DISABLE
	MYASSERT (g_objGameMap.LoadDataMap ("map/map/desert.DMap"));
	g_objGameMap.m_idDoc = 1000;

	g_objHero.SetPos(501, 645);
	g_objGameMap.AddInteractiveObj(&g_objHero);
#endif

	g_objGameMsg.SetShowLines(6);
	return true;
}


int nFrameRate	=0;
int GameMain()
{
	if (_STATUS_EXIT == g_uStatus)
	{
		const char* pszMsg	=g_objEntrance.GetLastMsg();
		if (pszMsg)
		{
			if (0 == stricmp(REPLAY_OK_STR, pszMsg))
			{
				g_uStatus	=_STATUS_NONE;
			}
			else
			{
				::MessageBox(NULL, pszMsg, g_objGameDataSet.GetStr(100001), MB_OK|MB_ICONERROR);
				g_uStatus	=_STATUS_DESTROY;
			}
		}
		
		return g_uStatus;
	}
	else if (_STATUS_REGISTER == g_uStatus)
	{
		GameScreenMsg(g_objGameDataSet.GetStr(100002));

		g_objNetwork.ProcessNetMsg();
		const char* pszMsg	=g_objRegister.GetLastMsg();
		if (pszMsg)
		{
			g_uStatus	=_STATUS_EXIT;
			g_objEntrance.AddMsg(pszMsg);
		}

		return g_uStatus;
	}
	else if (_STATUS_ACCOUNT == g_uStatus)
	{
		GameScreenMsg(g_objGameDataSet.GetStr(100003));

		g_objNetwork.ProcessNetMsg();
		return g_uStatus;
	}
	else if (_STATUS_LOGIN == g_uStatus)
	{
		GameScreenMsg(g_objGameDataSet.GetStr(100004));

		g_objNetwork.ProcessNetMsg();

		const char* pszMsg	=g_objEntrance.GetLastMsg();
		if (pszMsg)
		{
			if (0 != stricmp(REPLAY_OK_STR, pszMsg))
			{
				g_objEntrance.AddMsg(pszMsg);
				g_uStatus	=_STATUS_EXIT;
			}
		}

		return g_uStatus;
	}

	static DWORD timeLoop	=0;
	DWORD timeNow	=::TimeGet();
	if (timeNow < timeLoop+30)
		::Sleep(timeLoop+30-timeNow);

	nFrameRate	=(nFrameRate+1000/__max(1, int(::TimeGet()-timeLoop)))/2;
	timeLoop	=::TimeGet();
	
	int nMouseX, nMouseY;
	int nEvent	=::MouseCheck(nMouseX, nMouseY);

	int nMapX, nMapY;
	g_objGameMap.Screen2Cell(nMouseX, nMouseY, nMapX, nMapY);

	if (nEvent)
	{
	}

	CMyPos posHeroAlign	=g_objHero.GetAlignPos();
	g_objPlayerSet.Process(posHeroAlign.x, posHeroAlign.y);

	g_objGameMap.Process(NULL);

	CMyPos posWorld;
	g_objHero.GetWorldPos(posWorld);

	posWorld.x	-=_SCR_WIDTH/2;
	posWorld.y	-=_SCR_HEIGHT/2;

	g_objGameMap.SetViewPos(posWorld);

	::MouseProcess();

	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer ( true, false, D3DCOLOR_XRGB ( 255, 0, 0 ) );
	
	g_objGameMap.Show();

	g_objPlayerSet.ShowX();
	
	g_objGameMsg.Show();

	CMyPos posView;
	g_objGameMap.GetBgViewport(posView.x, posView.y);

	CMyPos posHero;
	g_objHero.GetPos(posHero);
	
	CMyPos posAlign	=g_objHero.GetAlignPos();
	
	char szMsg[256] = "";
	sprintf(szMsg, "Hero(%03d,%03d [%03d, %03d]), Dir:%d, Viewport(%03d,%03d)", 
		posHero.x, posHero.y, posAlign.x, posAlign.y, 
		g_objHero.GetDir(), 
		posView.x, posView.y);

	CMyBitmap::ShowString(10, 10, 0xffffff, szMsg);

	extern DWORD g_dwEgLoad, g_dwImLoad, g_dwNmLoad;
	sprintf(szMsg, "FrameRate:%02d, Player:%02d, [%03d,%03d], Eg:%u, Im:%u, Nm:%u", 
		nFrameRate,
		g_objPlayerSet.GetPlayerAmount(),
		nMapX, nMapY,
		g_dwEgLoad,
		g_dwImLoad,
		g_dwNmLoad);
	CMyBitmap::ShowString(10, 30, 0xffffff, szMsg);

	int nScrX, nScrY;
	g_objGameMap.Cell2Screen(nMapX, nMapY, nScrX, nScrY);

	CMyBitmap::ShowLine(nScrX, nScrY-16, nScrX-32, nScrY, 0xff000000);
	CMyBitmap::ShowLine(nScrX, nScrY-16, nScrX+32, nScrY, 0xff000000);
	CMyBitmap::ShowLine(nScrX, nScrY+16, nScrX-32, nScrY, 0xff000000);
	CMyBitmap::ShowLine(nScrX, nScrY+16, nScrX+32, nScrY, 0xff000000);

	CMyBitmap::End3D ();
	CMyBitmap::Flip ();

	g_objGameDataSet.Process();

#ifndef _NETWORK_DISABLE
	g_objNetwork.ProcessNetMsg();
#endif

	return g_uStatus;
}
