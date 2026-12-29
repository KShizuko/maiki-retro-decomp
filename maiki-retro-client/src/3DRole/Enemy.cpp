#include "Enemy.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"

CEnemy::CEnemy()
{
	m_idEnemy	=	ID_NONE;
	strcpy(m_szName, "");
	m_bFlagOnline	=	false;

}

CEnemy::~CEnemy()
{

}

CEnemy* CEnemy::CreateNew(OBJID id, char* pszName, DWORD dwLookFace,BOOL m_bFlagOnline)
{
	CEnemy* pEnemy = new(CEnemy);
	assert(pEnemy);
	
	pEnemy->SetID(id);
	if(pszName)
		pEnemy->SetName(pszName);
	if(m_bFlagOnline)
		pEnemy->Online();
	else
		pEnemy->Offline();
	pEnemy->SetLook(dwLookFace%1000);
	pEnemy->SetFace((dwLookFace/10000)%1000);
	pEnemy->SetRace((dwLookFace%1000+1)/2);
	
	return pEnemy;
}
DWORD	CEnemy::GetProfessional()
{
	return m_dwProfessional;
}
char* CEnemy::GetProfessionalName()
{
	return g_objHero.GetProfessionalName(this->GetProfessional());
}
char* CEnemy::GetSyndicateName()
{
	return g_objPlayerSet.GetSyndicateName(m_IDSyndicate);
}
char* CEnemy::GetRankName()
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
