#if !defined(AFX_MERCENARYTASK_H__D03D9691_EAAD_4725_AFCD_834ED8150B01__INCLUDED_)
#define AFX_MERCENARYTASK_H__D03D9691_EAAD_4725_AFCD_834ED8150B01__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "MercenaryTaskData.h"
#include <vector>

class IDatabase;
class IRole;
class CMercenaryTask
{
public:
	CMercenaryTask();
	virtual ~CMercenaryTask();

public:
	static CMercenaryTask*	CreateNew()		{ return new CMercenaryTask; }
	ULONG	Release		()					{ delete this; return 0; }
	bool	Create		(PROCESS_ID idProcess);
	
	bool	CreateNewTask(const ST_MTASK_DATA* pInfo);
	bool	DeleteTask	(OBJID idTask);

	int		GetTaskAmount()					{ return m_setData.size(); }
	CMercenaryTaskData*	QueryTaskDataByIndex	(int nIdx);
	CMercenaryTaskData*	QueryTaskDataByID		(OBJID idTask);
	CMercenaryTaskData*	QueryTaskDataByOwner	(OBJID idUser);
	CMercenaryTaskData*	QueryTaskDataAccepted	(OBJID idAccepter);
	
	void	OnTimer(time_t tCurr);

public:
	bool	SendTaskList(IRole* pRole, UCHAR usType, OBJID idLast);
	bool	SendTaskInfo(IRole* pRole, OBJID idTask);

protected:
	typedef std::vector<CMercenaryTaskData*>	TASKDATA_SET;
	TASKDATA_SET	m_setData;

	CTimeOut		m_tCheckInterval;

	PROCESS_ID		m_idProcess;
};

#endif
