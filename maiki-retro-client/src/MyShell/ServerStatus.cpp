#include "stdafx.h"
#include <afxinet.h>
#include "ServerStatus.h"
#include "BaseFunc.h"

CServerStatus::CServerStatus()
{

}

CServerStatus::~CServerStatus()
{
	this->Destroy();
}

void CServerStatus::Destroy()
{
	int nAmount = m_setServerInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		ServerInfo* pInfo = m_setServerInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setServerInfo.clear();
}

int CServerStatus::GetServerStatus(char* pszServerName)
{
	if(!pszServerName)
		return _SERVERSATUS_NONE;
	int nAmount = m_setServerInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		ServerInfo* pInfo = m_setServerInfo[i];
		if(pInfo && strcmp(pszServerName, pInfo->szServerName) == 0)
		{
			return pInfo->nServerStatus;
		}
	}
	return _SERVERSATUS_NONE;
}

void CServerStatus::FlashStatus()
{
}