#if !defined(AFX_MERCENARYTASKDATA_H__10522F05_A91D_4979_9240_BE2EDE9DFEBB__INCLUDED_)
#define AFX_MERCENARYTASKDATA_H__10522F05_A91D_4979_9240_BE2EDE9DFEBB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "MyHeap.h"
#include "MsgPlayerTask.h"
#include <vector>

enum MTASKDATA {
	MTASKDATA_ID_	= 0,
	MTASKDATA_TYPE,
	MTASKDATA_USER_ID,
	MTASKDATA_USER_NAME,
	MTASKDATA_TITLE,
	MTASKDATA_DETAIL,
	MTASKDATA_TARGET_NAME,
	MTASKDATA_DURA,
	MTASKDATA_ADDITION,
	MTASKDATA_DEGREE,
	MTASKDATA_PRIZE_MONEY,
	MTASKDATA_PRIZE_ITEMID0,
	MTASKDATA_PRIZE_ITEMID1,
	MTASKDATA_PRIZE_ITEMID2,
	MTASKDATA_PRIZE_ITEMID3,
	MTASKDATA_PRIZE_ITEMID4,
	MTASKDATA_RANK_REQ,
	MTASKDATA_ACCEPT_USERID,
	MTASKDATA_ACCEPT_TIME,
	MTASKDATA_RESULT_ITEMID,
	MTASKDATA_STATE,
};

enum MTASKSTATE {
	MTASKSTATE_NONE	= 0,
	MTASKSTATE_ACCEPTED,
	MTASKSTATE_FINISHED,
	MTASKSTATE_COMPLETED,
	MTASKSTATE_CANCELED,
	MTASKSTATE_CLOSED,
};

struct ST_MTASK_DATA {
	OBJID		idTask;
	OBJID		idUser;
	NAMESTR		szUserName;
	char		szTitle[32];
	char		szDetail[128];
	NAMESTR		szTargetName;

	UCHAR		ucType;

	UCHAR		ucAddition;
	UCHAR		ucDegree;
	UCHAR		ucRankReq;
	DWORD		dwDura;

	OBJID		idAcceptUser;
	DWORD		dwAcceptTime;
	OBJID		idResultItem;
	UCHAR		ucTaskState;
	
	DWORD		dwPrizeMoney;
	OBJID		idPrizeItems[_MAX_PRIZE];
};
char	szMercenaryTaskTable[];
typedef CGameData<MTASKDATA, szMercenaryTaskTable, szID>		CGameMTaskData;

class IDatabase;
class CItem;
class CMercenaryTaskData  : public CGameObj
{
public:
	CMercenaryTaskData();
	virtual ~CMercenaryTaskData();

	static CMercenaryTaskData* CreateNew()		{ return new CMercenaryTaskData; }
	ULONG	Release()				{ delete this; return 0; }
	ULONG	ReleaseByOwner()		{ delete this; return 0; }

public:
	bool	Create		(OBJID idTask, IDatabase* pDb);
	bool	Create		(IRecordset* pRes, IDatabase* pDb);

	bool	CreateRecord(const ST_MTASK_DATA* pInfo, IDatabase* pDb);
	bool	DeleteRecord();
	
public:

public:
	OBJID	GetID()			{ return m_pData->GetKey(); }

	int		GetInt(MTASKDATA idx)		{ return m_pData->GetInt(idx); }
	LPCTSTR	GetStr(MTASKDATA idx)		{ return m_pData->GetStr(idx); }
	void	SetInt(MTASKDATA idx, int nData, bool bUpdate = false)					{ m_pData->SetInt(idx, nData); if (bUpdate) m_pData->Update(); }
	void	SetStr(MTASKDATA idx, LPCTSTR szData, int nSize, bool bUpdate = false)	{ m_pData->SetStr(idx, szData, nSize); if (bUpdate) m_pData->Update(); }
	
	CItem*	GetItem(OBJID idItem);
	CItem*	PopItem(OBJID idItem);
	CItem*	GetItemByIndex(int nIndex);

	bool	AddResultItem(CItem* pItem, bool bUpdate = true);
	CItem*	GetResultItem()		{ return m_pResultItem; }
	CItem*	PopResultItem()		{ CItem* pItem = m_pResultItem; m_pResultItem = NULL; return pItem; }

protected:
	bool	LoadItems(IDatabase* pDb);

protected:
	CGameMTaskData*	m_pData;

	CItem*		m_pResultItem;
	typedef std::vector<CItem*>		ITEM_SET;
	ITEM_SET	m_setPrizeItem;

	MYHEAP_DECLARATION(s_heap)
};

#endif
