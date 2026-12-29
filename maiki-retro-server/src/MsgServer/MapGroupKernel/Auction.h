#if !defined(AFX_AUCTION_H__983FD325_E569_4AC7_BB51_2C11F613DDBF__INCLUDED_)
#define AFX_AUCTION_H__983FD325_E569_4AC7_BB51_2C11F613DDBF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "AuctionStorage.h" 
#include "AuctionSystemItemData.h"
#include "TimeOut.h"

class	CUser;
class   IDatabase;
class   IAuction
{
public:
	virtual bool    JoinAuction(OBJID idUser,  OBJID idItem, DWORD dwValue,IDatabase* pDb) PURE_VIRTUAL_FUNCTION_0
	virtual bool	ShoutPrice(OBJID idItem,OBJID idUser, int nMoney)                      PURE_VIRTUAL_FUNCTION_0
	virtual bool    SendAuctionItemInfo(OBJID idUser,OBJID idItem)                         PURE_VIRTUAL_FUNCTION_0
	virtual void	OnTimer(DWORD nCurr)                                                   PURE_VIRTUAL_FUNCTION
	virtual bool    Create(PROCESS_ID idProcess, OBJID idNpc)                              PURE_VIRTUAL_FUNCTION_0
	virtual void	Release()								                               PURE_VIRTUAL_FUNCTION
	virtual CPackage* QueryPackage()                                                       PURE_VIRTUAL_FUNCTION_0
	virtual bool    SysAuctionStart(char* szInfo)                                          PURE_VIRTUAL_FUNCTION_0
	virtual bool    CheckAuctionState(int nType)                                           PURE_VIRTUAL_FUNCTION_0
};
class   CPackage;
class   CAuctionStorage;
class CAuction:public IAuction
{ 
public: 
	CAuction(PROCESS_ID idProcess);	
	virtual ~CAuction();
public:
	static IAuction*	CreateNew(PROCESS_ID idProcess)		{ return new CAuction(idProcess); }
public:
	virtual bool    JoinAuction(OBJID idUser,  OBJID idItem, DWORD dwValue,IDatabase* pDb);
	virtual bool	ShoutPrice(OBJID idItem,OBJID idUser, int nMoney);
	virtual bool    SendAuctionItemInfo(OBJID idUser,OBJID idItem);
	virtual void	OnTimer(DWORD nCurr);  
    virtual bool    Create(PROCESS_ID idProcess, OBJID idNpc);
	virtual void	Release()	{ delete this; }
	virtual bool    SysAuctionStart(char* szInfo);
	virtual bool    CheckAuctionState(int nType);
protected:
	enum	{ 	auction_none=0,auction_bating ,auction_bated, }	m_nState,m_nSysState;
	CPackage* QueryPackage() { ASSERT(m_pPackage); return m_pPackage; }

	int		m_nCountUp;
	bool    m_isSysBid;
	OBJID   m_idAuction;
	UCHAR   m_nCue;
	int     m_tDay;
	char    m_szInfo[1024];
private:
	void BroadcastListMsg(CNetMsg* pMsg, CUser* pExcludeUser = NULL);
	void BroadcastSysMsg(LPCTSTR szMsg, CUser* pSendSelf= NULL);
protected:
	CAuctionSystemItemData* m_SystemItem;
    CAuctionStorage* m_pAuctionInfo;
	CPackage*  m_pPackage;
    pAUCTION_STORAGE_INFO m_pProprietor;
    AUCTION_STORAGE_INFO m_Current;
private:
	time_t	m_tHammer;
	time_t  m_tBroadcast;
	CTimeOut	m_tClock;
protected:
	PROCESS_ID	m_idProcess;
	MYHEAP_DECLARATION(s_heap)
};

#endif
