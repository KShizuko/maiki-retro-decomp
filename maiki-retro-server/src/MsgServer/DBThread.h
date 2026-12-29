#if !defined(AFX_DBTHREAD_H__C4AB0D1D_1DF4_465E_AE6B_66FA03A0A160__INCLUDED_)
#define AFX_DBTHREAD_H__C4AB0D1D_1DF4_465E_AE6B_66FA03A0A160__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "ThreadBase.h"

class IMessagePort;
class IDBService;
class CDBThread : public CThreadBase  
{
public:
	CDBThread(IMessagePort* pPort);
	virtual ~CDBThread();

public:
	virtual	bool	CreateThread(bool bRun = true);

protected:
	virtual	void	OnInit();
	virtual bool	OnProcess();
	virtual void	OnDestroy();

protected:
	clock_t m_tNextClock;
	IMessagePort*	m_pMsgPort;

	IDBService*		m_pDBService;
};

#endif
