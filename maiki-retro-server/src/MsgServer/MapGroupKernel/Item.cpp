#include "Item.h"
#include "ItemType.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "User.h"
#include "MsgEudemonAttrib.h"
#include "netmsg.h"
#include "AllMsg.h"

#define WARGHOSTVALUE_LIMIT  1024

MYHEAP_IMPLEMENTATION(CItem,s_heap)
CItem::CItem()
{

	SetObjType(OBJ_ITEM);
	m_nSoul	= 0;
}

CItem::~CItem()
{
}

bool CItem::CreateItemInfo(ItemInfoStruct& info, DWORD dwValue, CNpcType* pType, int nQuality )
{
	if (!pType)
		return false;

	DWORD dwItemQuality = 0;

	if (nQuality == 0)	
	{
		int nRand = ::RandGet(100);
		if (nRand >= 0 && nRand < 30)
			dwItemQuality = 5;
		else if (nRand >= 30 && nRand <70)
			dwItemQuality = 4;
		else
			dwItemQuality = 3;
	}
	else
		dwItemQuality = nQuality;

	DWORD dwItemSort	= 0;
	DWORD dwItemColor	= 0;
	DWORD dwItemLev		= 0;

	int nRand = ::RandGet(1200);
	if (nRand >= 0 && nRand < 20)
	{
		dwItemSort	= 160;

		dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_SHOES);
	}
	else if (nRand >= 20 && nRand < 50)
	{
		DWORD dwSort[2] = {120, 121};
		dwItemSort = dwSort[::RandGet(2)];

		dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_NECKLACE);
	}
	else if (nRand >= 50 && nRand < 100)
	{
		DWORD dwSort[3] = {150, 151, 152};
		dwItemSort = dwSort[::RandGet(3)];

		dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_RING);
	}
	else if (nRand >= 100 && nRand < 400)
	{
		DWORD dwSort[6] = {111, 112, 113, 114, 117, 118};
		dwItemSort = dwSort[::RandGet(6)];

		if (dwItemSort <= 118)
			dwItemColor = ::RandGet(7)+3;

		dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_ARMET);
	}
	else if (nRand >= 400 && nRand < 700)
	{
		DWORD dwSort[5] = {130, 131, 132, 133, 134};
		dwItemSort	= dwSort[::RandGet(5)];
		dwItemColor = ::RandGet(7)+3;
		dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_ARMOR);
	}
	else 
	{
		int nRate = ::RandGet(100);
		if (nRate >= 0 && nRate < 20)
		{
			dwItemSort = 421;
		}
		else if (nRate >= 20 && nRate < 40)
		{
			return false;
		}
		else if (nRate >= 40 && nRate < 80)
		{
			DWORD dwSort[11] = {410, 420, 421, 430, 440, 450, 460, 480, 481, 490, 500};
			dwItemSort = dwSort[::RandGet(11)];
		}
		else
		{
			DWORD dwSort[6] = {510, 530, 560, 561, 580, 900};
			dwItemSort = dwSort[::RandGet(6)];

			if (900 == dwItemSort)
				dwItemColor = ::RandGet(7)+3;
		}

		if (900 == dwItemSort)
		{
			dwItemColor = ::RandGet(7)+3;
			dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_SHIELD);
		}
		else
		{
			dwItemLev	= pType->GetInt(NPCTYPEDATA_DROP_WEAPON);
		}
	}

	if (dwItemLev == 99)
		return false;
		
	{
		int nRate = ::RandGet(100);
		if (nRate < 50)
		{
			DWORD dwLev = dwItemLev;
			dwItemLev = ::RandGet(dwLev/2)+dwLev/3;

			if (dwItemLev >= 1)
				dwItemLev--;
		}
		else if (nRate >= 80)
		{
			if ((dwItemSort >= 110 && dwItemSort <= 114) ||
					(dwItemSort >= 130 && dwItemSort <= 134) ||
						(dwItemSort >= 900 && dwItemSort <= 999))
			{
				dwItemLev = __min(dwItemLev+1, 9);
			}
			else
			{
				dwItemLev = __min(dwItemLev+1, 23);
			}
		}
	}

	OBJID idItemType = dwItemSort*1000+dwItemColor*100+dwItemLev*10+dwItemQuality;

	CItemTypeData* pItemType = ItemType()->QueryItemType(idItemType);
	if (!pItemType)
		return false;

	memset(&info, 0L, sizeof(info));

	info.id			= ID_NONE;
	info.idOwner	= ID_NONE;
	info.idPlayer	= ID_NONE;
	info.idType		= idItemType;

	info.nAmountLimit	= pItemType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT)*::RandomRateGet(0.3);
	if (info.nAmountLimit < 1)
		info.nAmountLimit = 1;

	if (dwItemQuality > 5)
		info.nAmount = info.nAmountLimit*(50+::RandGet(50))/100;
	else
	{
		DWORD dwPrice = pItemType->GetInt(ITEMTYPEDATA_PRICE);
		if (dwPrice <= 0)
			dwPrice = 1;

		info.nAmount = 3*info.nAmountLimit*dwValue/dwPrice;
		if (info.nAmount >= info.nAmountLimit)
			info.nAmount = info.nAmountLimit;

		if (info.nAmount < 1)
		{
			info.nAmount = 1;
		}
	}

	if (idItemType >= 400000 && idItemType < 599999)	
	{
		int nRate = ::RandGet(100);
		if (nRate < 5)
		{
			info.nGem1 = 0xff;
			info.nGem2 = 0xff;
		}
		else if (nRate < 20)
		{
			info.nGem1 = 0xff;
		}
	}

	return true;
}

int	CItem::CalcRepairMoney()
{
	int nRecoverDurability = __max(0, GetInt(ITEMDATA_AMOUNTLIMIT) - GetInt(ITEMDATA_AMOUNT));
	
	if (nRecoverDurability == 0)
		return 0;

	int nRepairCost	= 0;
	if (GetInt(ITEMDATA_AMOUNTLIMIT) > 0)
		nRepairCost	= GetInt(ITEMDATA_PRICE) * nRecoverDurability / GetInt(ITEMDATA_AMOUNTLIMIT) / 2;
	
	return __max(1, nRepairCost);
}

DWORD CItem::GetSellPrice()
{
	if(GetInt(ITEMDATA_AMOUNTLIMIT) == 0)
		return 0;

	int nAmount = this->GetInt(ITEMDATA_AMOUNT);
	if (nAmount > this->GetInt(ITEMDATA_AMOUNTLIMIT))
		nAmount = this->GetInt(ITEMDATA_AMOUNTLIMIT);

	DWORD dwPrice = GetInt(ITEMDATA_PRICE);
	dwPrice	= dwPrice + MulDiv(dwPrice, GetQuality()*5, 100) + MulDiv(dwPrice, GetInt(ITEMDATA_LUCK)*5, 100);
	dwPrice = MulDiv(dwPrice/3, nAmount, GetInt(ITEMDATA_AMOUNT_ORIGINAL));

	if(IsNeedIdent())
		dwPrice = UNIDENT_SALE_FEE;

	if(IsArrowSort())
		dwPrice = 0;

	return dwPrice;
}

CItem*	CItem::Split(int nNum)
{
	CHECKF(IsPileEnable());

	int nCurrNum = GetInt(ITEMDATA_AMOUNT);
	CHECKF(nNum > 0 && nNum < nCurrNum);

	DEBUG_TRY
	CItemPtr pItem = Clone();
	CHECKF(pItem);

	pItem->SetInt(ITEMDATA_AMOUNT, nNum, UPDATE_TRUE);
	this->SetInt(ITEMDATA_AMOUNT, nCurrNum - nNum, UPDATE_TRUE);

	return pItem;
	DEBUG_CATCH("item split")

	return NULL;
}

CItem*	CItem::Clone()
{
	CItemPtr pItem = CreateNew();
	IF_NOT(pItem)
		return NULL;

	ItemInfoStruct	info;
	GetInfo(&info);
	info.id		= ID_NONE;
	if (this->IsEudemon())
	{
		ASSERT (m_pEudemonData);
		if(pItem->Create(m_pData->GetRecord(), &info, m_pEudemonData->GetRecord(), true))
			return pItem;
	}
	else
	{
		if(pItem->Create(m_pData->GetRecord(), &info, NULL, true))
			return pItem;
	}

	pItem->ReleaseByOwner();
	return NULL;
}

int	CItem::GetItemType(OBJID idType)
{
	if(GetItemSort(idType) == ITEMSORT_WEAPON1 || GetItemSort(idType) == ITEMSORT_WEAPON2)
		return  ((idType%100000)/1000)*1000;
	else
		return  ((idType%100000)/10000)*10000;
}
int	CItem::GetItemSubType()
{
	return (GetInt(ITEMDATA_TYPE)%1000000)/1000;
}

int	CItem::GetLevel(void)
{
	if (this->IsShield() || this->IsArmor() || this->IsHelmet())
		return (GetInt(ITEMDATA_TYPE)%100)/10;
	else
		return (GetInt(ITEMDATA_TYPE)%1000)/10;
}

bool CItem::ChangeType	(OBJID idNewType)
{
	CItemTypeData *pType = ItemType()->QueryItemType(idNewType);
	if(!pType)
	{
		LOGERROR("ChangeType类型[%d]错误!", idNewType);

		return false;
	}
	
	m_pType = pType;
	this->SetInt(ITEMDATA_TYPE, idNewType);

	m_pAddition = ItemAddition()->QueryItemAddition(idNewType, GetInt(ITEMDATA_ADDITION));

	return true;
}
bool CItem::ChangeAddition(int nLevel)
{
	CItemAdditionData* pAddition = NULL;
	if (nLevel > 0)
	{
		pAddition = ItemAddition()->QueryItemAddition(this->GetInt(ITEMDATA_TYPE), nLevel);
		if (!pAddition)
			return false;
	}
	m_pAddition	= pAddition;
	this->SetInt(ITEMDATA_ADDITION, nLevel, true);
	return true;
}

int	CItem::GetGemDmgEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_DMG_LOW:
				nEffect += 5;
				break;
				
			case GEM_DMG_MID:
				nEffect += 10;
				break;
				
			case GEM_DMG_HGT:
				nEffect += 15;
				break;
			}
		}
	}
	
	return nEffect;
}

int	CItem::GetGemMgcAtkEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_MATK_LOW:
				nEffect += 5;
				break;
				
			case GEM_MATK_MID:
				nEffect += 10;
				break;
				
			case GEM_MATK_HGT:
				nEffect += 15;
				break;
			}
		}
	}
	
	return nEffect;
}

int	CItem::GetGemHitRateEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_HIT_LOW:
				nEffect += 5;
				break;
				
			case GEM_HIT_MID:
				nEffect += 10;
				break;
				
			case GEM_HIT_HGT:
				nEffect += 15;
				break;
			}
		}
	}
	
	return nEffect;
}

int	CItem::GetGemExpEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_EXP_LOW:
				nEffect += 10;
				break;
				
			case GEM_EXP_MID:
				nEffect += 15;
				break;
				
			case GEM_EXP_HGT:
				nEffect += 25;
				break;
			}
		}
	}

	return nEffect;
}

int	CItem::GetGemWpnExpEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_WPNEXP_LOW:
				nEffect += 30;
				break;
				
			case GEM_WPNEXP_MID:
				nEffect += 50;
				break;
				
			case GEM_WPNEXP_HGT:
				nEffect += 100;
				break;
			}
		}
	}

	return nEffect;
}

int	CItem::GetGemMgcExpEffect()
{
	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_MGCEXP_LOW:
				nEffect += 15;
				break;
				
			case GEM_MGCEXP_MID:
				nEffect += 30;
				break;
				
			case GEM_MGCEXP_HGT:
				nEffect += 50;
				break;
			}
		}
	}

	return nEffect;
}

int CItem::GetGemDurEffect(OBJID idGemType)
{
	int nEffect = 0;

	if (ID_NONE == idGemType)
	{
		int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

		for (int i=0; i<2; i++)
		{
			if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
			{
				OBJID idGemType = 700000 + nGem[i];
				switch(idGemType)
				{
				case GEM_DUR_LOW:
					nEffect += 50;
					break;
					
				case GEM_DUR_MID:
					nEffect += 100;
					break;
					
				case GEM_DUR_HGT:
					nEffect += 200;
					break;
				}
			}
		}
	}
	else 
	{
		switch(idGemType)
		{
		case GEM_DUR_LOW:
			nEffect += 50;
			break;
			
		case GEM_DUR_MID:
			nEffect += 100;
			break;
			
		case GEM_DUR_HGT:
			nEffect += 200;
			break;
		}
	}

	return nEffect;
}

bool CItem::IsNonsuchItem(void)
{
	DWORD dwType = this->GetInt(ITEMDATA_TYPE);
	switch(dwType)
	{
	case TYPE_DRAGONBALL:
	case TYPE_SHOOTINGSTAR:
	case TYPE_DIVOICEITEM:
		return true;
		break;

	default:
		break;
	}

	if (this->IsGem() && (dwType%10) >= 2)
		return true;

	if (this->IsGameCard())
		return true;

	if (this->IsChestItem())
		return true;

	if (CItem::GetItemSort(dwType) == ITEMSORT_OTHER || CItem::GetItemSort(dwType) >= ITEMSORT_EXPEND)
		return false;

	if (this->GetQuality() >= 8)
		return true;

	int nGem1 = this->GetInt(ITEMDATA_GEM1)%10;
	int nGem2 = this->GetInt(ITEMDATA_GEM2)%10;

	bool bIsNonsuch = false;
	if(IsWeapon())
	{
		if ((nGem1 != GEM_HOLE && nGem1 >= 2)
				|| (nGem2 != GEM_HOLE && nGem2 >= 2))
			bIsNonsuch = true;
	}
	else if(IsFinery() || IsShield())
	{
		if (nGem1 != GEM_NONE || nGem2 != GEM_NONE)
			bIsNonsuch = true;
	}

	return bIsNonsuch;
}

bool CItem::ChangeColor(int nColor)
{
	if (!(nColor >=3 && nColor <= 9))
		return false;

	if(IsHelmet() || IsArmor() || IsShield())
	{
		DWORD idType = this->GetInt(ITEMDATA_TYPE);
		DWORD idNewType = idType-((idType/100)%10)*100+nColor*100;
		return this->ChangeType(idNewType);
	}

	return false;
}

bool CItem::RecoverDur	(void)
{
	int nMaxDur = this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL);
	nMaxDur += nMaxDur*this->GetGemDurEffect()/100;

	this->SetInt(ITEMDATA_AMOUNTLIMIT, nMaxDur, true);
	return true;
}

int CItem::GetRecoverDurCost	(void)
{
	int nRealMaxDur = this->GetInt(ITEMDATA_AMOUNTLIMIT)*100/(100+this->GetGemDurEffect());
	if (nRealMaxDur >= this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL))
		return 0;

	int nRepairDur = this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL)-nRealMaxDur;
	int nCost = 0;
	CHECKF(this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
	switch(this->GetQuality())
	{
	case 9:
		nCost = ::MulDiv(5000000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 500000);
		break;

	case 8:
		nCost = ::MulDiv(3500000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 350000);
		break;

	default:
		nCost = ::MulDiv(1500000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 150000);
		break;
	}

	return __max(1, nCost);
}
int CItem::GetWeight(OBJID idType, int nAmount )
{
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	IF_NOT(pType)
		return ERROR_WEIGHT;

	if(!nAmount)
		nAmount	= pType->GetInt(ITEMTYPEDATA_AMOUNT);

	if(IsArrowSort(idType))
		return (pType->GetInt(ITEMTYPEDATA_AMOUNT)-1)*pType->GetInt(ITEMTYPEDATA_WEIGHT)/ARROW_PILE_WEIGHT + 1;

	if(CItem::IsExpend(idType))
		return pType->GetInt(ITEMTYPEDATA_WEIGHT) * nAmount;
	else
		return pType->GetInt(ITEMTYPEDATA_WEIGHT);
}

int	CItem::AwardExp(int nExp, int nLuck )
{
	if (nExp <= 0)
		return nExp;

	if (this->IsSprite())
	{
		int nLevupExp = this->GetInt(ITEMDATA_LEVEXP);
		if (nLevupExp <= 0)
			return 0;

		int nOrgProgress = ::MulDiv(this->GetExp(), 1000, nLevupExp);

		int nNewExp = nExp + this->GetExp();
		if (nNewExp >= nLevupExp)
		{
			int nTypeId = this->GetInt(ITEMDATA_TYPE);
			if (!this->ChangeType(nTypeId + 1))
				return 0;

			this->SetInt(ITEMDATA_EXP, 0);
			this->GrowUp(nLuck);
			this->SaveInfo();
		} else {
			this->SetInt(ITEMDATA_EXP, nNewExp);
			int nCurProgress = ::MulDiv(this->GetExp(), 1000, nLevupExp);
			if (nOrgProgress/200 != nCurProgress/200)
				this->SaveInfo();
		}
		return nNewExp;
	}
	return nExp;
}

void CItem::GrowUp(int nLuck )
{
	int nGrowth = __max(0, this->GetGrowth100() + nLuck);
	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
		nGrowth = __min(nGrowth, MAX_SOUL_SPRITE_GROWTH);
	else
		nGrowth = __min(nGrowth, MAX_SPRITE_GROWTH);

	int nAttrib = this->GetInt(ITEMDATA_ATTRIB);

	this->SetInt(ITEMDATA_ATTRIB, nAttrib + nGrowth);
}

int CItem::AddGrowth(int nGrowth)
{
	int nNewGrowth = __max(0, this->GetGrowth100() + nGrowth);

	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
		nNewGrowth = __min(nNewGrowth, MAX_SOUL_SPRITE_GROWTH);
	else
		nNewGrowth = __min(nNewGrowth, MAX_SPRITE_GROWTH);

	this->SetInt(ITEMDATA_GROWTH, nNewGrowth, true);

	return nNewGrowth;
}

int CItem::AdjustOriginalGrowth()
{
	int nGrowth = 0;
	int nRate = ::RandGet(100);
	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
	{
		if (nRate < 15)
			nGrowth = ::RandGet(20);
		else if (nRate < 35)
			nGrowth = ::RandGet(20) + 20;
		else if (nRate < 75)
			nGrowth = 40;
		else if (nRate < 95)
			nGrowth = ::RandGet(19) + 41;
		else
			nGrowth = ::RandGet(20) + 60;
	}
	else
	{
		if (nRate < 15)
			nGrowth = ::RandGet(50);
		else if (nRate < 35)
			nGrowth = ::RandGet(50) + 50;
		else if (nRate < 75)
			nGrowth = 100;
		else if (nRate < 95)
			nGrowth = ::RandGet(49) + 101;
		else
			nGrowth = ::RandGet(50) + 150;
	}

	this->SetInt(ITEMDATA_GROWTH, nGrowth, true);

	return nGrowth;
}

int CItem::GetAddition(ITEMADDITIONDATA idx)
{
	if (!m_pAddition)
		return 0;

	return m_pAddition->GetInt(idx);
}

bool CItem::IsEvolveEnable()
{
	return ((GetInt(ITEMDATA_TYPE)%10 == 0) 
			&& (GetEudemonLevel() >= EUDEMON_EVOLVE_LEVEL1)
			&& this->IsAliveEudemon());
}

bool CItem::IsEvolve2Enable()
{
	if (GetInt(ITEMDATA_TYPE)%10 == 0)
		return false;
	
	return (((GetInt(ITEMDATA_TYPE)/10)%10 == 0)  
			&& (GetEudemonLevel() >= EUDEMON_EVOLVE_LEVEL2)
			&& this->IsAliveEudemon());
}

UCHAR CItem::GetRelationShip(OBJID idDivine)
{
	CHECKF (idDivine>=MIN_DIVINE_ID && idDivine <= MAX_DIVINE_ID);
	CHECKF (m_pEudemonData);

	DWORD dwRelationShip = m_pEudemonData->GetInt(EUDEMONDATA_RELATIONSHIP);

	return (dwRelationShip / (DWORD)pow(10, idDivine-1) % 10);
}

bool CItem::AddRelationShip(OBJID idDivine, int nValue)
{
	CHECKF (idDivine>=MIN_DIVINE_ID && idDivine <= MAX_DIVINE_ID);
	CHECKF (m_pEudemonData);
	
	DWORD dwRelationShip = m_pEudemonData->GetInt(EUDEMONDATA_RELATIONSHIP);
	DWORD dwPow = (DWORD)pow(10, idDivine-1);

	int nRelationShip = dwRelationShip / dwPow % 10;
	nRelationShip = __min(9, __max(0, nRelationShip+nValue));
	dwRelationShip = (dwRelationShip/(dwPow*10)*dwPow*10) + nRelationShip*dwPow + dwRelationShip%dwPow;

	m_pEudemonData->SetInt(EUDEMONDATA_RELATIONSHIP, dwRelationShip);
	m_pEudemonData->Update();

	return true;
}

bool CItem::WarGhostLevelReset()
{
	if(!IsEquipment())
		return false;

	if(GetInt(ITEMDATA_WARGHOSTEXP) < WARGHOSTVALUE_LIMIT)
		return false;

	SetInt(ITEMDATA_WARGHOSTEXP, WARGHOSTVALUE_LIMIT, true);

	return true;
}

void CItem::WarGhostLevelUpgrade(CUserPtr pUser)
{
	if(!IsEquipment())
		return ;	
	if(this->GetWarGhostLevel()>=MAX_LEVEL_WARLEVEL)
		return;
	DWORD dwExp = GetInt(ITEMDATA_WARGHOSTEXP) ;			
	SetInt(ITEMDATA_WARGHOSTEXP, ++dwExp, true);
	CMsgItemInfo msg;			
	IF_OK (msg.Create(this))
		pUser->SendMsg(&msg);

}
bool CItem::IsGemActiveAtk()
{
	DWORD dwType = GetInt(ITEMDATA_TYPE)%100000/1000*1000;

	return (this->IsGhostGem() && (dwType == ITEMTYPE_GHOSTGEM_ACTIVE_ATK));
}

bool CItem::IsGemForUpLevel()
{
	return GetInt(ITEMDATA_TYPE) == ITEMTYPE_GHOSTGEM_UPGRADE_EQUIPLEVEL;
}
bool CItem::IsGemForUpQuality()
{
	return GetInt(ITEMDATA_TYPE) == ITEMTYPE_GHOSTGEM_FORQUALITY;

}
bool CItem::IsGemForUpSuperAddition()
{
	return GetInt(ITEMDATA_TYPE) == ITEMTYPE_GHOSTGEM_FORGHOSTLEVEL;

}
bool CItem::IsGemForEmbedEquip()
{
	DWORD dwType = GetInt(ITEMDATA_TYPE)%100000/1000*1000;
	return (this->IsGhostGem() && (dwType == ITEMTYPE_GHOSTGEM_EMBEDEQUIP));
}
bool CItem::UpLevel()
{	
	if (this->IsShield() || this->IsArmor() || this->IsHelmet())
	{	
		if(GetLevel()>MAX_LEVEL_EQUIP1)
			return false;

		if(!ChangeType(GetInt(ITEMDATA_TYPE)+10))
			return false;		
	}
	else
	{
		if(GetLevel()>MAX_LEVEL_EQUIP2)
			return false;
		if(!ChangeType(GetInt(ITEMDATA_TYPE)+10))
			return false;
	}
	int nAmountLimit = GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL)*(100+GetGemDurEffect())/100;
	SetInt(ITEMDATA_AMOUNT, nAmountLimit);
	SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, true);

	return true;

}
bool CItem::UpQuality()
{
	if(this->IsEquipment()||this->IsWeapon())
	{
		int nQuality = this->GetQuality() ;

		if(++nQuality>MAX_LEVEL_QUALITYANDADDITION)
			return false;

		int nType = GetInt(ITEMDATA_TYPE);
		IF_NOT( ChangeType(  ++ nType ) )
		{		
			return false ;
		}
		SaveInfo();		
		return true;
	}
	return false;
}
bool CItem::UpSuperAddition()
{
	if(this->IsEquipment()||this->IsWeapon())
	{		
		int nEquipAddition = GetInt(ITEMDATA_ADDITION) ;	
		int nEquipAdditionNew = nEquipAddition + 1 ;
		if(nEquipAdditionNew>MAX_LEVEL_QUALITYANDADDITION)
			return false;		
		IF_NOT(ChangeAddition(nEquipAdditionNew) )
			return false ;		
		SaveInfo();				
		return true;
	}
	return false;
}
bool CItem::DecSuperAddition()
{
	if(this->IsEquipment()||this->IsWeapon())
	{
		
		int nEquipAddition = GetInt(ITEMDATA_ADDITION) ;	
		int nEquipAdditionNew = nEquipAddition - 1 ;
		if(nEquipAdditionNew<0)
			return false;
		
		IF_NOT(ChangeAddition(nEquipAdditionNew) )
			return false ;
		
		SaveInfo();		
		
		return true;
	}

	return false;
}
int CItem::GetWarGhostLevel()
{
	DWORD dwExp = GetInt(ITEMDATA_WARGHOSTEXP) ;
	float fLevel =  powf((float)dwExp/(float)2,(float)1/(float)3);
	
	return (int)fLevel;
}
int CItem::GetSuperAddition()
{
	return  GetInt(ITEMDATA_ADDITION) ;
}

void CItem::WarGhostLevelDec(int nDec)
{
	if(!IsEquipment())
		return ;
	
	LONG  lExp = GetInt(ITEMDATA_WARGHOSTEXP) ;		
	
	if(lExp <= WARGHOSTVALUE_LIMIT)
		return ;

	lExp-=nDec;

	if(lExp < WARGHOSTVALUE_LIMIT)
		lExp = WARGHOSTVALUE_LIMIT;	

	SetInt(ITEMDATA_WARGHOSTEXP, lExp, true);
}
