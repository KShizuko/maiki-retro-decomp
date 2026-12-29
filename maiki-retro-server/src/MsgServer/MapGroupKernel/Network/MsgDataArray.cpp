#include "AllMsg.h"
#include "mapgroup.h"
#include "transformation.h"
#include "Agent.h"

CMsgDataArray::CMsgDataArray()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgDataArray::~CMsgDataArray()
{

}

BOOL CMsgDataArray::Create(int nAction, int nAmount, char setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(char) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(char)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(char));

	return true;
}

BOOL CMsgDataArray::Create(int nAction, int nAmount, short setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(short) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(short)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(short));

	return true;
}

BOOL CMsgDataArray::Create(int nAction, int nAmount, long setData[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(long)*nAmount;

	m_unMsgType		= _MSG_DATAARRAY;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;

	memcpy(m_pInfo->ucChar, setData, nAmount * sizeof(long));

	return true;
}

BOOL CMsgDataArray::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_DATAARRAY != this->GetType())
		return false;

	return true;
}

void CMsgDataArray::Process(CGameSocket* pSocket)
{
	CUserPtr pUser = UserManager()->GetUser(this) ;
	CHECK(pUser) ;
	IF_NOT( pUser->IsAlive() )
	{
		pUser->SendSysMsg(STR_DIE) ;
		return ;
	}

	switch( m_pInfo->ucAction )
	{
	case _DATAARRAY_ACTION_UPGRADE_QUALITY:
		{
			this->UpEquipQuality(pUser);
		}
		break;

	case _DATAARRAY_ACTION_UPGRADE_SUPERADDITION:
		{
			this->UpEquipSuperAddition(pUser);
		}
		break;
	case _DATAARRAY_ACTION_UPGRADE_EQUIPLEVEL:
		{
			this->UpEquipLevel(pUser);
		}
		break;
	case _DATAARRAY_ACTION_EMBEDGEM:
		{
			this->EmbedGemToEquip(pUser);
		}
		break;
	case _DATAARRAY_ACTION_SETSYN_DRESS:
		{
			this->SetSynDress(pUser);
		}
		break;
	default:
		break;

	}

}

int CMsgDataArray::RateSuccForGhostLevel(CItemPtr pEquipItem)
{
	return 50;
}

int CMsgDataArray::RateSuccForQuality(CItemPtr pEquipItem)
{
	int iQuality = pEquipItem->GetQuality();
	
	if (iQuality==0)	return 30;
	else if(iQuality==1)	return 12;
	else if(iQuality==2)	return 6;
	else if(iQuality==3)	return 4;
	
	return 0;
}
bool CMsgDataArray::UpEquipLevel(CUserPtr pUser)
{
	DEBUG_TRY

	OBJID idEquipment, idGem;

	IF_NOT(m_pInfo->ucAmount==2) 
		return false;
	
	idEquipment = m_pInfo->dwLong[0] ;
	idGem = m_pInfo->dwLong[1] ;

	CItemPtr pEquipItem = pUser->GetItem(idEquipment) ;
	CItemPtr pGem = pUser->GetItem(idGem) ;

	IF_NOT(pGem && pEquipItem && pGem->IsGemForUpLevel())
		return false;
	if (pEquipItem->IsNeedIdent())
		return false;
	
	if( pEquipItem->IsEquipment() || pEquipItem->IsWeapon() )
	{
		int nLevel = pEquipItem->GetLevel();
		if (nLevel>=22) {
			return false;
		}
		
		int nRateSucc =  RateSuccForEquipLevel(pEquipItem);
		if( RandGet(100) < nRateSucc )
		{
			IF_NOT(pEquipItem->UpLevel())
			{
				pUser->SendSysMsg(STR_UPEQUIPLEVEL_FAIL_NOTYPE);			
				return false;
			}
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			CMsgItemInfo msg;			
			if (msg.Create(pEquipItem,ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);				
			pUser->SendSysMsg(STR_UPEQUIPLEVEL_SUCC);				
			return true;
		}
		else
		{
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			pUser->SendSysMsg(STR_UPEQUIPLEVEL_FAIL);
			return false;
		}
	}
	DEBUG_CATCH("bool CMsgDataArray::UpEquipLevel()")
	return false;
}
int CMsgDataArray::RateSuccForEquipLevel(CItemPtr pEquipItem)
{
	IF_NOT(pEquipItem)
		return 0;

	int nLevel = pEquipItem->GetLevel();
	if (pEquipItem->IsShield() || pEquipItem->IsArmor() || pEquipItem->IsHelmet())
	{
		if (nLevel>=0 && nLevel < 2)		 	    return 100;
		else if(nLevel>=2 && nLevel < 4)			return 35;
		else if(nLevel>=4 && nLevel < 6)			return 20;
		else if(nLevel>=6 && nLevel < 7)			return 10;
		else if(nLevel>=7 && nLevel < 8)			return 7;
		else if(nLevel>=8 && nLevel < 9)			return 4;		
	}
	else
	{
		if (nLevel>=0 && nLevel < 4)		 	    return 100;
		else if(nLevel>=4 && nLevel < 7)			return 35;
		else if(nLevel>=7 && nLevel < 10)			return 20;
		else if(nLevel>=10 && nLevel < 13)			return 10;
		else if(nLevel>=13 && nLevel < 16)			return 7;
		else if(nLevel>=16 && nLevel < 19)			return 4;
		else if(nLevel>=19&&nLevel<22) 			return 2;
	}	
	return 0;
}

bool CMsgDataArray::UpEquipQuality(CUserPtr pUser)
{
	DEBUG_TRY

	OBJID idEquipment, idGem;

	IF_NOT(m_pInfo->ucAmount==2) 
		return false;
	
	idEquipment = m_pInfo->dwLong[0] ;
	idGem = m_pInfo->dwLong[1] ;

	CItemPtr pEquipItem = pUser->GetItem(idEquipment) ;
	CItemPtr pGem = pUser->GetItem(idGem) ;

	IF_NOT(pGem && pEquipItem && pGem->IsGemForUpQuality())
		return false;
	if (pEquipItem->IsNeedIdent())
		return false;
	
	if( pEquipItem->IsEquipment() || pEquipItem->IsWeapon() )
	{
		int nQuality = pEquipItem->GetQuality();
		if (nQuality>=9) {
			return false;
		}
		
		int iRateSucc = RateSuccForQuality(pEquipItem);		
		
		if (iRateSucc==0) {
			pUser->SendSysMsg(STR_QUALITY_UPGRADE_MAXLEVEL);
			return false;
		}
		if( RandGet(100) < iRateSucc )
		{
			IF_NOT(pEquipItem->UpQuality())
			{
				pUser->SendSysMsg(STR_ITEM_CHANGETYPE_FAILED);
				return false;
			}
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			CMsgItemInfo msg;			
			if (msg.Create(pEquipItem,ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
			pUser->SendSysMsg(STR_QUALITY_UPGRADE_SUCCESS);
			return true;	
		}
		else 
		{  
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			pUser->SendSysMsg(STR_QUALITY_UPGRADE_FAILED);
			return false;
		}		
	}	
	DEBUG_CATCH("bool CMsgDataArray::UpEquipQuality()")
	return false;
	
}
bool CMsgDataArray::UpEquipSuperAddition(CUserPtr pUser)
{
	DEBUG_TRY

	OBJID idEquipment, idGem;

	IF_NOT(m_pInfo->ucAmount==2) 
		return false;
	
	idEquipment = m_pInfo->dwLong[0] ;
	idGem = m_pInfo->dwLong[1] ;

	CItemPtr pEquipItem = pUser->GetItem(idEquipment) ;
	CItemPtr pGem = pUser->GetItem(idGem) ;

	IF_NOT(pGem && pEquipItem && pGem->IsGemForUpSuperAddition())
		return false;
	if (pEquipItem->IsNeedIdent())
		return false;
	
	if( pEquipItem->IsEquipment() || pEquipItem->IsWeapon() )
	{
		int nSuperAddition = pEquipItem->GetSuperAddition();
		if (nSuperAddition>=9) {
			return false;
		}
		int iRateSucc = RateSuccForGhostLevel(pEquipItem);		
		if( RandGet(100) < iRateSucc )
		{
			IF_NOT(pEquipItem->UpSuperAddition())
			{
				pUser->SendSysMsg(STR_GHOSTLEVEL_FAILED_NOTYPE);
				return false;
			}
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			CMsgItemInfo msg;			
			if (msg.Create(pEquipItem,ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
			pUser->SendSysMsg(STR_GHOSTLEVEL_SUCCESS);			
			return true;
		}
		else 
		{
			if(pEquipItem->DecSuperAddition())
			{
				CMsgItemInfo msg;			
				if (msg.Create(pEquipItem,ITEMINFO_UPDATE))
					pUser->SendMsg(&msg);
			}
			pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
			pUser->SendSysMsg(STR_GHOSTLEVEL_FAILED);
			return false;
		}		
	}
	DEBUG_CATCH("bool CMsgDataArray::UpEquipSuperAddition()")
	return false;

}
bool CMsgDataArray::EmbedGemToEquip(CUserPtr pUser)
{
	DEBUG_TRY

	OBJID idEquipment, idGem;

	IF_NOT(m_pInfo->ucAmount==2) 
		return false;
	
	idEquipment = m_pInfo->dwLong[0] ;
	idGem = m_pInfo->dwLong[1] ;

	CItemPtr pEquipItem = pUser->GetItem(idEquipment) ;
	CItemPtr pGem = pUser->GetItem(idGem) ;

	IF_NOT(pGem && pEquipItem && pGem->IsGemForEmbedEquip())
		return false;
	if (pEquipItem->IsNeedIdent())
		return false;
	
	if( pEquipItem->IsEquipment() || pEquipItem->IsWeapon() )
	{
		int nSuperAdditionLevel = pEquipItem->GetSuperAddition();
		int nWarGhostLevel = pEquipItem->GetWarGhostLevel();

		if(nSuperAdditionLevel < MAX_LEVEL_SUPERADDITION || nWarGhostLevel < MAX_LEVEL_SUPERADDITION )
		{
			pUser->SendSysMsg(STR_EMBED_FAIL);
			return false;
		}

		DWORD dwGemType = pGem->GetInt(ITEMDATA_TYPE);		
		pUser->EraseItem(idGem,SYNCHRO_TRUE) ;
		pEquipItem->SetInt(ITEMDATA_GEMTYPE,dwGemType);
		CMsgItemInfo msg;			
		if (msg.Create(pEquipItem,ITEMINFO_UPDATE))
			pUser->SendMsg(&msg);		
		pUser->SendSysMsg(STR_EMBED_SUCC);

		return true;
	}
	DEBUG_CATCH("bool CMsgDataArray::EmbedGemToEquip(...)")
	return false;
}

bool CMsgDataArray::Create(int nAction, int nAmount, unsigned long setULong[])
{
	CHECKF(nAmount);
	CHECKF(nAmount * sizeof(long) + sizeof(MSG_Info) + 20 < MAX_PACKETSIZE);
	
	this->Init();
	
	m_unMsgSize		= sizeof(MSG_Info) - sizeof(unsigned long) + sizeof(unsigned long)*nAmount;
	
	m_unMsgType		= _MSG_DATAARRAY;
	
	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= nAmount;
	
	memcpy(m_pInfo->dwLong, setULong, nAmount * sizeof(unsigned long));
	
	return true;
}

void CMsgDataArray::SetSynDress(CUserPtr pUser)
{
	IF_NOT(m_pInfo->ucAmount==4) 
		return ;
	OBJID idNpc = m_pInfo->dwLong[0] ;
	CNpc* pNpc; 
	if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return ;
	if(!pNpc->IsTaskNpc())
		return;
	
	int nLevel1 = m_pInfo->dwLong[1]+1 ;
	int nLevel2 = m_pInfo->dwLong[2]+1 ;
	int nLevel3 = m_pInfo->dwLong[3]+1 ;
	int nLevel4 = m_pInfo->dwLong[4]+1 ;
	
	int nLevel	= nLevel1*1000 + nLevel2*100 + nLevel3*10 + nLevel4;

	pNpc->SetData(SYNDRESS_SETTING,nLevel,true);
	
	pUser->SendSysMsg(STR_SYN_SETDRESS_SUCC);		
	
}

