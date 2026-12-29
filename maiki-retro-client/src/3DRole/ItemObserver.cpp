#include "ItemObserver.h"
#include "Ani.h"
#include "ND_Bitmap.h"
#include "3DGameMap.h"
#include "Item.h"
#include "Hero.h"
CItemObserver g_objObserver;

CItemObserver::CItemObserver()
{
	m_bShowItem = false;
	m_bShowAction = true;
	m_nIndex = 0;
}

CItemObserver::~CItemObserver()
{

}
void CItemObserver::Show()
{
	if(m_bShowItem)
	{
		this->ShowBg();
	}
	if(m_bShowAction)
	{
		this->ShowAction();
	}
}
void CItemObserver::ShowBg()
{
}

int nFoc = -1;
int nRate[100]={0};
void CItemObserver::ShowAction()
{
	char szAction[20][8]=
	{
		"高兴",
		"悲伤",
		"行礼",
		"半跪",
		"坐下",
		"躺下",
		"轻伤",
		"重伤",
		"格挡",

		"死一",
		"死二",
		"物品",
		"受伤",

		"攻一",
		"攻二",
		"攻三",
		"小动",
		"警戒",
		"重置",
		"翻页"
	};
	char szArmor[10][8]=
	{
		"甲一",
		"甲二",
		"甲三",
		"甲四",
		"甲五",
		"甲六",
		"发一",
		"弓箭",
		"单兵",
		"翻页",
	};

	CMyPos posMouse;
	int nEvent = ::MouseCheck(posMouse.x, posMouse.y);
	BOOL bFoc = false;
	CMyPos posBegin = {5, 5};
	if(m_nIndex == 0)
	{
		for(int i = 0; i < 20; i ++)
		{
			CMyBitmap::ShowRect(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0xffffffff);
			CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x770000ff);
			
			if((posMouse.x > posBegin.x + 50 * i) && 
				(posMouse.y > posBegin.y) &&
				(posMouse.x < posBegin.x + 50 * (i + 1)) &&
				(posMouse.y < posBegin.y + 20))
			{
				bFoc = true;
				CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x77ffffff);
				if(nFoc != i)
				{
					nFoc = i;
					switch(i)
					{
					case 0:
						g_objHero.Emotion(_ACTION_LAUGH);
						break;
					case 1:
						g_objHero.Emotion(_ACTION_SAD);
						break;
					case 2:
						g_objHero.Emotion(_ACTION_SALUTE);
						break;
					case 3:
						g_objHero.Emotion(_ACTION_GENUFLECT);
						break;
					case 4:
						g_objHero.Emotion(_ACTION_SITDOWN);
						break;
					case 5:
						g_objHero.Emotion(_ACTION_FAINT);
						break;
					case 6:
						g_objHero.Emotion(_ACTION_BRUISE0);
						break;
					case 7:
						g_objHero.Emotion(_ACTION_BRUISE1);
						break;
					case 8:
						g_objHero.Emotion(_ACTION_DODGE0);
						break;
						
					case 9:
						{
							CMyPos posHero;
							g_objHero.GetPos(posHero);
							CCommand cmd;
							cmd.iType			=_COMMAND_DIE;
							cmd.iStatus			=_CMDSTATUS_BEGIN;
							cmd.posTarget.x		=posHero.x;
							cmd.posTarget.y		=posHero.y;
							
							g_objHero.SetCommand(&cmd);
						}
						break;
					case 10:
						{
							CMyPos posHero;
							g_objHero.GetPos(posHero);
							CCommand cmd;
							cmd.iType			=_COMMAND_DIE;
							cmd.iStatus			=_CMDSTATUS_BEGIN;
							cmd.posTarget.x		=posHero.x;
							cmd.posTarget.y		=posHero.y;
							cmd.dwData = 2;
							cmd.nDir = (g_objHero.GetDir() + 8) % 8;
							g_objHero.SetCommand(&cmd);
						}
						break;
					case 11:
						{
							g_objObserver.Switch();
						}
						break;
					case 12:
						{
						}
						break;
						
					case 13:
						g_objHero.Emotion(_ACTION_ATTACK0);
						break;
					case 14:
						g_objHero.Emotion(_ACTION_ATTACK1);
						break;
					case 15:
						g_objHero.Emotion(_ACTION_ATTACK2);
						break;
					case 16:
						g_objHero.Emotion(_ACTION_REST1);
						break;
					case 17:
						g_objHero.FlashLastAttackTime();
						break;
					case 18:
						{
						}
						break;
					case 19:
						m_nIndex = 1;
						break;
						
				}
			}
		}
		else
		{
			CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x770000ff);
		}
		
		
		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		sizeFont.iWidth = sizeFont.iWidth * 2;
		CMyBitmap::ShowString(posBegin.x + 50 * i + 25 - sizeFont.iWidth, posBegin.y + 10 - sizeFont.iHeight/2, 0xffffff00, szAction[i]);
		}
	}
	else
	{
		for(int i = 0; i < 10; i ++)
		{
			CMyBitmap::ShowRect(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0xffffffff);
			CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x770000ff);
			
			if((posMouse.x > posBegin.x + 50 * i) && 
				(posMouse.y > posBegin.y) &&
				(posMouse.x < posBegin.x + 50 * (i + 1)) &&
				(posMouse.y < posBegin.y + 20))
			{
				bFoc = true;
				CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x77ffffff);
				if(nFoc != i)
				{
					nFoc = i;
					switch(i)
					{
					case 0:
						g_objHero.SetArmor(2000010);
						break;
					case 1:
						g_objHero.SetArmor(2000020);
						break;
					case 2:
						g_objHero.SetArmor(2000030);
						break;
					case 3:
						g_objHero.SetArmor(2000040);
						break;
					case 4:
						g_objHero.SetArmor(2000050);
						break;
					case 5:
						g_objHero.SetArmor(2000060);
						break;
					case 6:
						g_objHero.SetHair(101);
						break;
					case 7:
						g_objHero.SetRWeapon(500000);
						g_objHero.SetLWeapon(1050000);
						break;
					case 8:
						g_objHero.SetRWeapon(410000);
						break;
					case 9:
						m_nIndex = 0;
						break;
						
				}
			}
		}
		else
		{
			CMyBitmap::ShowBlock(posBegin.x + 50 * i, posBegin.y, posBegin.x + 50 * (i + 1), posBegin.y + 20, 0x770000ff);
		}
		
		
		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		sizeFont.iWidth = sizeFont.iWidth * 2;
		CMyBitmap::ShowString(posBegin.x + 50 * i + 25 - sizeFont.iWidth, posBegin.y + 10 - sizeFont.iHeight/2, 0xffffff00, szArmor[i]);
		}
	}
	if(!bFoc)
		nFoc = -1;
}
