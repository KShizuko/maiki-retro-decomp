#include "AllHeads.h"
#include "MsgBarAccount.h"

CMsgBarAccount::CMsgBarAccount()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgBarAccount::~CMsgBarAccount()
{

}

BOOL CMsgBarAccount::Create(LPCTSTR pszAccount, LPCTSTR pszPsw, LPCTSTR pszServer, LPCTSTR pszFeeAccount, LPCTSTR pszFeePsw)
{
	ASSERT(!"CMsgBarAccount::Create()");
	return false;
}

BOOL CMsgBarAccount::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_BARACCOUNT != this->GetType())
		return false;

	return true;
}