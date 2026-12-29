#if !defined(AFX_MSGAUCTION_H__1F99F42A_5E1E_4147_93DF_221F682C9E26__INCLUDED_)
#define AFX_MSGAUCTION_H__1F99F42A_5E1E_4147_93DF_221F682C9E26__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
enum{
	AUCTION_ADD = 0,
	AUCTION_BID ,
	AUCTION_NEW ,
	AUCTION_HINT_USER,
    AUCTION_HAMMER,
	AUCTION_ITEM_INFO,
};
class CMsgAuction  : public CNetMsg
{
public:
	CMsgAuction();
	virtual ~CMsgAuction();
	BOOL	Create	( char* szName ,OBJID idItem,DWORD dwValue,int nAction);
	BOOL	Create	(OBJID dwData,int dwValue,int nAction);
public:	
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

	typedef struct {
		MSGHEAD_DEFINE
		OBJID       idNpc;
		OBJID		idItem;
		int         nAuction;
		int         dwValue;
			union{
			char        szName[1];
			OBJID       dwData;
		};
	}MSG_Info;
    CNetStringPacker m_StrPacker;
	MSG_Info*	m_pInfo;
};

#endif
