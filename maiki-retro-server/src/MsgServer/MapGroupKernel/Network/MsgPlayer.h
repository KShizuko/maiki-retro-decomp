#if !defined(AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_)
#define AFX_MSGPLAYER_H__298DE32A_21B9_41E0_8728_CD895F36A959__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"
#include "AiNpc.h"

const DWORD	MASK_SYNID			= 0x00FFFFFF;
const DWORD	MASK_RANK_SHIFT		= 24;

class CUser;
class CMsgPlayer : public CNetMsg  
{
public:
	CMsgPlayer();
	virtual ~CMsgPlayer();

public:	
	BOOL			Create		(IRole* pRole);

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID id;
		DWORD dwLookFace;
		union
		{
			DWORD	dwStatus[2];
			struct
			{
				USHORT usStatuaryLife;
				USHORT usStatuaryFrame;
			};
		};

		union
		{
			DWORD	dwSynID_Rank;
			OBJID	idOwner;
		};
		
		DWORD dwArmorType;
		DWORD dwWeaponRType;
		
		union
		{
			DWORD	dwMantleType;
			struct {
				USHORT	usMaxLife;
				USHORT	usMonsterLife;
			};
		};

		union
		{
			DWORD dwMountType;
			struct
			{
				USHORT usLife;
				USHORT usLevel;
			};
		};

		USHORT usPosX, usPosY;
		USHORT usHair;

		char cLength;
		char cFat;
		
		UCHAR ucDir;
		UCHAR ucPose;

		union {
			struct {
				UCHAR ucActionSpeed;
				UCHAR ucTutorLevel;
				UCHAR ucMercenaryRank;
				UCHAR ucNobilityRank;
			};
			OBJID	idMonsterType;
		};
		char szBuf[1];
	}MSG_Info;
	MSG_Info*	m_pInfo;

private:
	CNetStringPacker	m_StrPacker;

};

#endif
