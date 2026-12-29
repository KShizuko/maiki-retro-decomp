#if !defined(AFX_MSGPLAYERTASK_H__AAB8131E_45ED_4198_A946_E8716C9CF6B1__INCLUDED_)
#define AFX_MSGPLAYERTASK_H__AAB8131E_45ED_4198_A946_E8716C9CF6B1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

enum {
	_WANT_PK		= 0,
	_WANT_ITEM		= 1,
	_WANT_EUDEMON	= 2,
};

const int _MAX_PRIZE = 5;

struct ST_PLAYERTASK_ITEM {
	union {
		OBJID	idItem;
		struct {
			OBJID	idItemType;
			USHORT	usDurability;
			UCHAR	ucAddition;
			UCHAR	ucDegree;
		};
	};
};

class CMercenaryTaskData;
class CMsgPlayerTask : public CNetMsg  
{
public:
	CMsgPlayerTask();
	virtual ~CMsgPlayerTask();

	BOOL	Create(char* pbufMsg, DWORD dwMsgSize);

	BOOL	Create	(CMercenaryTaskData* pData);
	void	Process	(void *pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE;

		DWORD dwMoney;
		
		OBJID idTask;
		DWORD dwDurability;
		UCHAR ucAddition;
		UCHAR ucDegree;

		UCHAR ucType;
		UCHAR ucRankReq;
		
		ST_PLAYERTASK_ITEM	infoItem[_MAX_PRIZE];
		
		char szBuf[1];
	}MSG_Info;
	
	MSG_Info*	m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
