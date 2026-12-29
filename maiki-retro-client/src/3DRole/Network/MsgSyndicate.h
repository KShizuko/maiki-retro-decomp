#if !defined(AFX_MSGSYNDICATE_H__6D5AF55F_20CC_4A86_931B_878B4A787FEC__INCLUDED_)
#define AFX_MSGSYNDICATE_H__6D5AF55F_20CC_4A86_931B_878B4A787FEC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "NetMsg.h"
#include "NetStringPacker.h"

enum
{
		ACTION_NONE			= 0,
		APPLY_JOIN			= 1,
		INVITE_JOIN			= 2,
		LEAVE_SYN			= 3,
		KICKOUT_MEMBER		= 4,
		QUERY_SYN_NAME		= 6,
		ALLY_APPLY			= 7,
		CLEAR_ALLY			= 8,
		ANTAGONIZE			= 9,
		CLEAR_ANTAGONIZE	= 10,
		DONATE_MONEY		= 11,
		QUERY_SYNATTR		= 12,
		SET_SYN				= 14,
		SET_WHITE_SYN		= 17,
		SET_BLACK_SYN		= 18,
		DESTROY_SYN			= 19,
		SET_MANTLE			= 20,

		APPLY_ALLY			= 21,
		_CLEAR_ALLY			= 22,
		
		_SET_ANTAGONIZE		= 23,
		_CLEAR_ANTAGONIZE   = 24,

		_CREATE_SYN			= 101,
		_DESTROY_SYN		= 102,

		SYN_SET_PUBLISHTIME =119,

		KICKOUT_MEMBER_INFO_QUERY = 110,
		KICKOUT_MEMBER_AGREE = 111,
		KICKOUT_MEMBER_NOTAGREE = 112,
		
		SYNMEMBER_ASSIGN	= 113,
		
		SYN_CHANGE_SUBNAME =114,
		SYN_CHANGE_SUBSUBNAME =115,
		SYN_DEMISE =116,
		SYN_SET_ASSISTANT =117,
		SYN_SET_TEAMLEADER =118,
};

class CMsgSyndicate  : public CNetMsg    
{
public:
	CMsgSyndicate();
	virtual ~CMsgSyndicate();

public:	
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);
	BOOL			Create		(unsigned short usAction, OBJID idTarget);
	BOOL			Create		(unsigned short usAction, char* pMsgBuf);
	BOOL			Create      (unsigned short usAction, char* szName, OBJID idTarget);
protected:
	typedef struct {
		unsigned short	unMsgSize;
		unsigned short	unMsgType;
		
		unsigned short	usAction;
		union
		{
			OBJID idTarget;
			DWORD dwData;
		};
		union 
		{
			OBJID idFealty;
			OBJID idUser;
		};
		
		char	szBuf[1];
	}MSG_Info;

	CNetStringPacker m_sName;

	MSG_Info*	m_pInfo;
};

#endif
