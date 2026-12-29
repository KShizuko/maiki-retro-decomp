#include "AllMsg.h"
#include "Item.h"
#include "Hero.h"

CMsgItemAttrib::CMsgItemAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgItemAttrib::~CMsgItemAttrib()
{

}

BOOL CMsgItemAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	
	if(_MSG_ITEMATTRIB != this->GetType())
		return false;
	
	return true;
}

void CMsgItemAttrib::Process(void *pInfo)
{
	CItem* pItem = g_objHero.GetItem(m_pInfo->idItem);
	if ( pItem == NULL)
		return;

	int nAmount = (int)m_pInfo->dwAttributeNum;
	for(int i=0;i<nAmount;i++)
	{
		switch(m_pInfo->setItemAttrib[i].ucAttributeType)
		{
		case _ITEMATTRIB_GEMTYPE:
			pItem->SetGemAtkType(m_pInfo->setItemAttrib[i].dwAttributeData);
			break;
		case _ITEMATTRIB_AMOUNT_LIMIT:
			pItem->SetAmountLimit(m_pInfo->setItemAttrib[i].dwAttributeData);
			break;
		case _ITEMATTRIB_AMOUNT:
			pItem->SetAmount(m_pInfo->setItemAttrib[i].dwAttributeData);
			break;
		case _ITEMATTRIB_WARGHOSTEXP:
			pItem->SetWarGhostExp(m_pInfo->setItemAttrib[i].dwAttributeData);
			break;
		default:
			break;
		}
	}
	if (pItem->GetPackageType() == PACKAGE_PET)
		::PostCmd(CMD_FLASH_MYPETINFO);
}