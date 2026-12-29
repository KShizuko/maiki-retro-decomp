#include "MsgEudemonAttrib.h"
CMsgEudemonAttrib::CMsgEudemonAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgEudemonAttrib::~CMsgEudemonAttrib()
{
	
}

BOOL CMsgEudemonAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	
	if(_MSG_EUDEMONATTRIB != this->GetType())
		return false;
	
	return true;
}

void CMsgEudemonAttrib::Process(void *pInfo)
{
	return;
}