#include "Friend.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"

CFriend::CFriend()
{
	m_idFriend	=	ID_NONE;
	strcpy(m_szName, "");
	m_bFlagOnline	=	false;
	m_bFlagNewMsg = false;
	strcpy(m_szMate, "");
}

CFriend::~CFriend()
{
}
DWORD	CFriend::GetProfessional()
{
	return m_dwProfessional;
}
CFriend* CFriend::CreateNew(OBJID id, char* pszName, DWORD dwLookFace, BOOL m_bFlagOnline)
{
	CFriend* pFriend = new(CFriend);
	assert(pFriend);

	pFriend->SetID(id);
	if(pszName)
		pFriend->SetName(pszName);
	if(m_bFlagOnline)
		pFriend->Online();
	else
		pFriend->Offline();
	pFriend->SetLook(dwLookFace%1000);
	pFriend->SetFace((dwLookFace/10000)%1000);
	pFriend->SetRace((dwLookFace%1000+1)/2);
	return pFriend;
}
char* CFriend::GetProfessionalName()
{
	return g_objHero.GetProfessionalName(this->GetProfessional());
}
char* CFriend::GetSyndicateName()
{
	return g_objPlayerSet.GetSyndicateName(m_IDSyndicate);
}
char* CFriend::GetRankName()
{
	for(int i = 0; i < RANKAMOUNT; i++)
	{
		InfoSyndicateRank infoRank = SYNDICATERANKINFOSET[i];
		if(infoRank.dwRank == m_dwRank)
		{
			return (char*)g_objGameDataSet.GetStr(infoRank.idTitle);
		}
	}
	return (char*)g_objGameDataSet.GetStr(SYNDICATERANKINFOSET[RANKAMOUNT-1].idTitle);
}
DWORD	CFriend::GetRace()
{
	return m_dwRace;
}
DWORD	CFriend::GetLook()
{
	return m_dwLook;
}
