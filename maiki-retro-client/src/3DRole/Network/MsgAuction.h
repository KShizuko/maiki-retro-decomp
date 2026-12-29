#if !defined(AFX_MSGAUCTION_H__5FC288AD_505C_4132_A530_06AFD4FF7C1F__INCLUDED_)
#define AFX_MSGAUCTION_H__5FC288AD_505C_4132_A530_06AFD4FF7C1F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "Hero.h"

enum{
		AUCTION_ADD = 0,
		AUCTION_BID ,
		AUCTION_NEW ,
		AUCTION_HINT_USER,
		AUCTION_HAMMER,
		AUCTION_ITEM_INFO,
};

class CMsgAuction : public CNetMsg  
{
public:
	CMsgAuction();
	virtual ~CMsgAuction();

	BOOL Create (OBJID idUser , OBJID idItem, int dwValue,int nAction);
	BOOL Create (OBJID idUser , OBJID idItem, int nAction);
	
	BOOL Create (char* pbufMsg, DWORD dwMsgSize);
	void Process (void* pInfo);
protected:
	typedef struct {
		USHORT			unMsgSize;
		USHORT			unMsgType;

		OBJID id;
		OBJID idItem;
		int nAuction;
		int dwValue;
		union{
			char name[1];
			OBJID dwData;
		};			
	}MSG_Info;
	
	MSG_Info* m_pInfo;
private:
	CNetStringPacker	m_StrPacker;
};

#endif
