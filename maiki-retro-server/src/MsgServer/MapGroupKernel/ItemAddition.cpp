#include "ItemAddition.h"
#include "i_mydb.h"
#include "Item.h"

MYHEAP_IMPLEMENTATION(CItemAddition,s_heap)
char szItemAdditionTable[] = _TBL_ITEMADDITION;

CItemAddition::CItemAddition()
{
	m_setAddition = NULL;
}

CItemAddition::~CItemAddition()
{
	if (m_setAddition)
		m_setAddition->Release();
}

bool CItemAddition::Create(IDatabase* pDb)
{
	IF_NOT (pDb)
		return false;

	m_setAddition	= CItemAdditionSet64::CreateNew(true);
	IF_NOT (m_setAddition)
		return false;

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", _TBL_ITEMADDITION);
	IF_NOT_(m_setAddition->Create(szSQL, pDb))
		return false;

	return true;
}

CItemAdditionData* CItemAddition::QueryItemAddition(OBJID idType, int nLevel)
{
	OBJID idKey = idType;
	
	_int64	key = (idKey / 10) * 10;
	key = (key << 32) + nLevel;
	return m_setAddition->GetObj(key);
}