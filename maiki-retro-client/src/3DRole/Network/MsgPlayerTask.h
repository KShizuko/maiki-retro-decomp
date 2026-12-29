#ifndef _MSGPLAYERTASK_H
#define _MSGPLAYERTASK_H

#include "NetMsg.h"
#include "NetStringPacker.h"
#include "Hero.h"


class CMsgPlayerTask : public CNetMsg   
{
public:
	CMsgPlayerTask();
	virtual ~CMsgPlayerTask();

public:
	void			WantPk(const char* pszName, const char* pszTitle, const char* pszDesc,
							DWORD dwMoney, UCHAR ucRankReq,OBJID idItem0, 
							OBJID idItem1, OBJID idItem2, OBJID idItem3,
							OBJID idItem4);	
	void			WantItem(const char* pszName,  const char* pszTitle, const char* pszDesc,
								UCHAR ucType,DWORD dwDurability, 
								UCHAR ucAddition, 
								UCHAR ucDegree,
								WORD dwMoney, UCHAR ucRankReq,OBJID idItem0, 
								OBJID idItem1, OBJID idItem2, OBJID idItem3,
								OBJID idItem4);
public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
	
private:
	typedef struct{
		USHORT	unMsgSize;
		USHORT	unMsgType;

		DWORD	dwMoney;

		OBJID idTask;
		
		DWORD dwDurability;
		UCHAR ucAddition;
		UCHAR ucDegree;

		UCHAR ucType;
		UCHAR ucRankReq;
				
		ST_PLAYERTASK_ITEM infoItem[_MAX_PRIZE];

		char	szBuf[1];
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
private:
	CNetStringPacker	m_StrPacker;
};

#endif
