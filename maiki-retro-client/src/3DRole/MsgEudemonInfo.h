#if !defined(AFX_MSGEUDEMONINFO_H__2A75E484_1289_47CF_8E73_CCAA01C9A02B__INCLUDED_)
#define AFX_MSGEUDEMONINFO_H__2A75E484_1289_47CF_8E73_CCAA01C9A02B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CMsgEudemonInfo  : public CNetMsg
{
public:
	CMsgEudemonInfo();
	virtual ~CMsgEudemonInfo();

public:		
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);
	
protected:
	typedef struct {
		USHORT	unMsgSize;
		USHORT	unMsgType;			
		OBJID   id;
		DWORD   dwLookFace;
		
		DWORD	dwStatus[2];
		OBJID	idOwner;
		
		USHORT	usMaxLife;
		USHORT	usCurLife;
		
		
		USHORT	usPosX, usPosY;
		UCHAR	ucDir;
		UCHAR	ucPose;
		OBJID	idMonsterType;
		
		char szBuf[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;
	
private:
	CNetStringPacker	m_StrPacker;
};

#endif
