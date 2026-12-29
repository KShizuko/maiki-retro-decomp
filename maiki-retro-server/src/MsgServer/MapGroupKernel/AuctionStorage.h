#if !defined(AFX_AUCTIONSTORAGE_H__FE6ABBEB_EFF7_4E89_9782_E1D93D9E95D8__INCLUDED_)
#define AFX_AUCTIONSTORAGE_H__FE6ABBEB_EFF7_4E89_9782_E1D93D9E95D8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "I_mydb.h"
#include "T_MyQueue.h"
#include "Package.h"
typedef struct {
	int id;
	int idAuction;
	NAMESTR szPlayer;
	int idPlayer;
	int idItem;
	DWORD dwValue;
	int iState;
}AUCTION_STORAGE_INFO,*pAUCTION_STORAGE_INFO;
enum{
	SYSTEM_ITEM,
	PLAYER_ITEM,
	COMPLETE_ITEM,
};
const int   AUCTION_PACKAGE_MAX     = 50 ;
const int   AUCTION_INTERVAL= 30 ;
const int   AUCTION_DEGREE_MAX  = 3  ;
const int   AUCTION_SYSTEM_MAX  = 10 ;
const int   AUCTION_REVENUE =  3;
const int   AUCTION_BROADCAST_BID = 3;
class CAuctionStorage  
{
public:
	CAuctionStorage();
	virtual ~CAuctionStorage();
public:
	virtual bool	Create			(IRecordset* pRes);
	virtual bool	Create			(OBJID idNpc,int iType,IDatabase* pDb);
	bool	LoadInfo		(IRecord* pRes,pAUCTION_STORAGE_INFO pInfo);
public:
	OBJID	CreateRecord(OBJID idAuction,const char* szPlayer,OBJID idItem, DWORD dwValue,UCHAR nType, IDatabase* pDb);
	bool	DeleteRecord(OBJID id,IDatabase* pDb);

public:
    pAUCTION_STORAGE_INFO m_pInfo;
    CMyQueue<pAUCTION_STORAGE_INFO> m_SetAuctionQueue;
	CMyQueue<pAUCTION_STORAGE_INFO> m_SetSysAuction;
};

#endif
