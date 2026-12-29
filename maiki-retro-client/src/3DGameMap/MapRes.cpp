#include "3dGameMap.h"

CellRes* CGameMap::GetCellRes (DWORD x, DWORD y)
{
	__int64 i64Data = x;
	i64Data = (i64Data << 32) + y;
	
	MAP_CELLRES::iterator iter = m_setCellRes.find (i64Data);
	if (iter == m_setCellRes.end ())
		return NULL;
	else
		return iter->second;
}

void CGameMap::LoadMapRes(char* szFileName)
{
	if(!szFileName)
		return;
	char pszFileRes[MAX_PATH] = "";
	strncat(pszFileRes,szFileName,strlen(szFileName)-5);
	strcat(pszFileRes,".Mres");
	FILE* fp = fopen(pszFileRes, "r");
	if(!fp)
	{	
		return;
	}
	else
	{
		int nAmount =0;
		fscanf (fp,"ResAmount=%d",&nAmount);
		if (nAmount <=0)
			return;

		for(int i=0;i<nAmount;i++)
		{
			int nX, nY;
			DWORD idTmp;
			fscanf (fp,"Cell[%d,%d]=%d\n", &nX, &nY, &idTmp);
			this->PutCellRes (nX, nY,idTmp);
		}
		fclose(fp);
	}
}

void CGameMap::SaveMapRes(char* szFileName)
{
	if (!szFileName)
		return;
	char pszFileRes[MAX_PATH] ="";
	strncat (pszFileRes,szFileName,strlen(szFileName)-5);
	strcat (pszFileRes, ".Mres");

	FILE* fp = fopen(pszFileRes, "w");
	if(!fp)
		return;
	
	int nAmount = this->m_setCellRes.size ();
	if (nAmount <=0)
		return;
	fprintf(fp,"ResAmount=%d",nAmount);	
	MAP_CELLRES::iterator iter = m_setCellRes.begin ();
	while (iter != m_setCellRes.end ())
	{
		CellRes* pCellRes = iter->second;
		if (pCellRes) 
		{
			fprintf(fp,"Cell[%d,%d]=%d\n",pCellRes->X, pCellRes->Y,pCellRes->pResTmpID);
		}
		iter++;
	}

	fclose(fp);
}

void CGameMap::PutCellRes (DWORD x, DWORD y , DWORD idTmp)
{
	CellRes* pCellRes = this->GetCellRes (x, y);
	if (pCellRes) 
	{
		pCellRes->pResTmpID = idTmp;
	}
	else 
	{
		pCellRes = new CellRes;
		pCellRes->X = x;
		pCellRes->Y = y;
		pCellRes->pResTmpID = idTmp;		
		
		__int64 i64Data = x;
		i64Data = (i64Data << 32) + y;
		m_setCellRes.insert (MAP_CELLRES::value_type(i64Data,pCellRes));
	}
}

void CGameMap::ClearRes()
{
	MAP_CELLRES::iterator iter = m_setCellRes.begin ();
	while(iter != m_setCellRes.end ())
	{
		CellRes* pCellRes = iter->second;
		SAFE_DELETE(pCellRes);
		iter++;
	}
	m_setCellRes.clear ();
}

void CGameMap::DelCellRes (DWORD x, DWORD y)
{
	
	__int64 i64Data = x;
	i64Data = (i64Data << 32) + y;
	MAP_CELLRES::iterator iter = m_setCellRes.find (i64Data);
	
	if (iter != m_setCellRes.end ())
	{		
		CellRes* pCellRes = iter->second;
		SAFE_DELETE(pCellRes);
		m_setCellRes.erase(iter);
	}
}

void CGameMap::BuildMapResSql(const char* pszFileName, const char* pszTemplate)
{
	if(!pszFileName || !pszTemplate)
		return;
	int nAmount = m_setCellRes.size ();
	if (nAmount < 1 )
		return;
	FILE* fp = fopen(pszFileName, "w");	
	if(!fp)
		return;

	MAP_CELLRES::iterator iter = m_setCellRes.begin ();
	while(iter != m_setCellRes.end ())
	{
		CellRes* pCellRes = iter->second;
		if(pCellRes)
		{
			fprintf(fp, pszTemplate, pCellRes->X, pCellRes->Y, pCellRes->pResTmpID);
		}
		iter++;
	}
	fclose(fp);
}
