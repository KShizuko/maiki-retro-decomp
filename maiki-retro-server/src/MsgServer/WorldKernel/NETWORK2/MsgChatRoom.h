#if !defined(AFX_MSGCHATROOM_H__1B68DBCB_769A_43F8_9FC3_1A3E09873759__INCLUDED_)
#define AFX_MSGCHATROOM_H__1B68DBCB_769A_43F8_9FC3_1A3E09873759__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

enum
{
	ACTION_POINT	=0,
		
	ACTION_FEE_DEDUCT =1,
	ACTION_FEE_INCOME =2,
		
	ACTION_ENTERROOM_APPLY =3,
	ACTION_ENTERROOM_CHECKMONEY =4,
	ACTION_ENTERROOM	 =5,
	ACTION_LEAVEROOM	 =6,

	ACTION_APPLYMANAGER =7,
	ACTION_SETMANAGER   =8,
	ACTION_QUITMANAGER =10,

	ACTION_KICKMEMBER =11,

	ACTION_SETFEE =12,

	ACTION_SETROOMNAME =13,

	ACTION_OFFLINE =14,
		
	ACTION_TALK =15,

	ACTION_MEMBERINFO =16,
	ACTION_UPDATEPOINT =17,
};
#include "NetMsg.h"
WORLDKERNEL_BEGIN
class CMsgChatRoom  : public CNetMsg
{
public:
	CMsgChatRoom();
	virtual ~CMsgChatRoom();
public:
	void			Process		(void* pSocket);

public:
	bool Create(unsigned short usAction, ULONG ulData, const char *  pString=NULL);

private:
	typedef struct 
	{
		MSGHEAD_DEFINE		
		unsigned short	usAction;
		ULONG ulData;	
		char	szBuf[1];
	}MSG_Info;
	
	CNetStringPacker m_sString;
	
	MSG_Info*	m_pInfo;
};
WORLDKERNEL_END

#endif
