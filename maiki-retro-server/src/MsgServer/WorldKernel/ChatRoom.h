#if !defined(AFX_CHATROOM_H__BB957C1F_A8DF_4BEB_9859_89E17BECD25F__INCLUDED_)
#define AFX_CHATROOM_H__BB957C1F_A8DF_4BEB_9859_89E17BECD25F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "UserList.h"
#include <string>
#define MAX_FEE	200

class CChatRoom  
{
private:
	struct stPlayerInfo
	{
		int nOrder ;
		CPlayer *pPlayer;
		int      nPoint;
		CTimeOut m_tmPoint;
	};

	struct stApplyManagerEntity
	{
		CPlayer * pPlayer;
		int nOrder;
		int nPoint;
	};

private:

	CTimeOut m_tmFee;
	CTimeOut m_tmSetFee;
	CTimeOut m_tmCancelManager;
	CTimeOut m_tmManagerOffline;
	CTimeOut m_tmApplyManagerTimeLimit;
	bool m_bIsApplyManager;
	std::string m_sRoomName;
	DWORD  m_dwManagerID;
	std::string m_sManagerName;
	
	int m_nMaxContain;
	int m_nFee;

	int m_nRoomID;

	std::vector<stPlayerInfo *> m_vtPlayerInfoSet;
	typedef std::vector<stPlayerInfo*>::iterator ITPLAYERINFO;
	
	std::vector<stApplyManagerEntity *> m_vtApplyManagerSet;
	typedef std::vector<stApplyManagerEntity*>::iterator ITAPPLYMANAGERSET;
	
private:	
	void CheckFee();
	void CheckPoint();

public:
	CChatRoom();
	virtual ~CChatRoom();

public:
	static CChatRoom* CreateNew();

public:
	MYHEAP_DECLARATION(s_heap)		

public:
	bool Release();
	bool DrawinFee(CPlayer * pPlayer);
	void SendMemberList(CPlayer * pPlayer);
	bool SendMsgToAllExcSelf(CNetMsg*pMsg,CPlayer * pPlayer);
	const char * GetRoomName();
	void ResetManager();
	void SetFee(int nFee);
	void StartupManagerOfflineTimer();
	bool IsManager(CPlayer* pPlayer);
	CPlayer* GetManager();
	bool IsCanApplyManager();
	bool ApplyManager(CPlayer* pPlayer);
	bool IsExist(CPlayer* pPlayer);
	bool SendMsgToAllPlayer(CNetMsg*pMsg);
	bool IsFull();
	bool SendSysMsg(CPlayer *pPlayer,char * szBuffer);
	int GetFee();
	int GetRoomID();
	void Init();
	void Clear();
	void OnTimer(time_t tCurr);
	void LeaveRoom(CPlayer * pPlayer);
	void EnterRoom(CPlayer* pPlayer);
	void SetName(const char * szName);
	void SetID(int nID);
};

#endif
