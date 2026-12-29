#if !defined(AFX_MSGANNOUNCEINFO_H__A8C4D920_B8F1_4651_A8F2_7E915AFC7F9F__INCLUDED_)
#define AFX_MSGANNOUNCEINFO_H__A8C4D920_B8F1_4651_A8F2_7E915AFC7F9F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "NetMsg.h"
#include "AnnounceData.h"

enum{_ANNOUNCE_ISSUE = 0,
     _ANNOUNCE_CHECK,
	 _ANNOUNCE_SLEF_CHECK,
	 _ANNOUNCE_USER_INFO,
	 _ANNOUNCE_CANCEL,
};
  
class CMsgAnnounceInfo :public CNetMsg 
{
public:
	CMsgAnnounceInfo();
	virtual ~CMsgAnnounceInfo();
	BOOL            Create      (CAnnounceData *pData,int type);
	BOOL            Create      (int level,int teacher_level,const char* name,int profession,int type);
public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
protected:
	typedef struct {
		MSGHEAD_DEFINE
        int usType;
		OBJID	idAnnounce;
		OBJID   user_id;
		int     level;
		int     teacher_level;
		int     profession;
	    char	szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
private:
	CNetStringPacker	m_StrPacker;
};

#endif
