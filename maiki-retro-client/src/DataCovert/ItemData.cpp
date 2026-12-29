#include "StdAfx.h"
#include "ItemData.h"

CItemData::CItemData()
{
	m_dwRecordAmount = 0;
	m_pIDIndex = NULL;
	m_fp = NULL;
	char szFilename[]="ini/itemtype.dat";
	m_fp = fopen(szFilename, "rb");
	MYASSERT(m_fp);
	this->CreateIndexTable();
}
CItemData::~CItemData()
{
	delete[] m_pIDIndex;
	fclose(m_fp);
}
BOOL CItemData::CreateIndexTable()
{
	fread(&m_dwRecordAmount, sizeof(DWORD), 1, m_fp);
	m_pIDIndex = new OBJID[m_dwRecordAmount];
	MYASSERT(m_pIDIndex);
	fread(m_pIDIndex, sizeof(OBJID), m_dwRecordAmount, m_fp);

	return true;
}
BOOL CItemData::GetItemTypeInfo(OBJID idType, ItemTypeInfo& infoItemType)
{
	if(!m_pIDIndex)
		return false;
	int nLocate = -1;
	for(DWORD i = 0; i < m_dwRecordAmount; i++)
	{
		OBJID* pObjID = m_pIDIndex + i;
		if(*pObjID == idType)
		{
			nLocate = i;
		}
	}

	if(nLocate < 0)
		return false;
	
	DWORD dwOffset = sizeof(DWORD) + 
						sizeof(OBJID) * m_dwRecordAmount + 
						sizeof(ItemTypeInfo) * nLocate;
	fseek(m_fp, dwOffset, SEEK_SET);

	fread(&infoItemType, sizeof(ItemTypeInfo), 1, m_fp);
	return true;
}
void CItemData::Covert()
{
	char szFilename[]="ini/itemtype.dat";

}
