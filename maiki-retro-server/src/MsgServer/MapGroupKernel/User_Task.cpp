#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "ItemType.h"
#include "MapItem.h"
#include "Package.h"
#include "ActionDefine.h"
#include "Syndicate.h"
#include "npc.h"
#include "WantedList.h"
#include "MercenaryTask.h"

const int VAL_SKIPTEST	=999;
const int	PRESENTMONEY_LIMIT		= 10000;

bool CUser::TestTask(CTaskData* pTask)
{
	CHECKF(pTask);

	try
	{
		if(!CheckItem(pTask))
			return false;

		if (this->GetMoney() < pTask->GetInt(TASKDATA_MONEY))
			return false;

		if (pTask->GetInt(TASKDATA_PROFESSION) && this->GetProfession() != pTask->GetInt(TASKDATA_PROFESSION))
			return false;

		if (this->GetPk() < pTask->GetInt(TASKDATA_MINPK) || this->GetPk() > pTask->GetInt(TASKDATA_MAXPK))
			return false;

		if (pTask->GetInt(TASKDATA_TEAM) != VAL_SKIPTEST)
		{
}

		if (pTask->GetInt(TASKDATA_SEX) != VAL_SKIPTEST)
		{
			if (this->GetSex() != pTask->GetInt(TASKDATA_SEX))
				return false;
		}
		int nMarriageChk = pTask->GetInt(TASKDATA_MARRIAGE);
		if (-1 != nMarriageChk)
		{
			if (0 == nMarriageChk && this->IsMarried())
				return false;

			if (1 == nMarriageChk && !this->IsMarried())
				return false;
		}

		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("exception catched In CGameTask::TestUser.");
		return false;
	}
}

bool CUser::CheckItem(CTaskData* pTask)
{
	if(strlen(pTask->GetStr(TASKDATA_ITEMNAME1)) > 0)
	{
		if(!this->GetTaskItem(pTask->GetStr(TASKDATA_ITEMNAME1)))
			return false;

		if(strlen(pTask->GetStr(TASKDATA_ITEMNAME2)) > 0)
		{
			if(!this->GetTaskItem(pTask->GetStr(TASKDATA_ITEMNAME2)))
				return false;
		}
	}

	return true;
}

bool CUser::ProcessClientTask(OBJID idTask, LPCTSTR pszAccept)
{
	CTaskData* pTask = TaskSet()->GetObj(idTask);
	CHECKF(pTask && pTask->GetInt(TASKDATA_CLIENTACT));

	CNpc* pNpc = NULL;
	GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, m_idTaskNpc, IPP_OF(pNpc));

	if (!this->TestTask(pTask))
	{
		OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXTFAIL);
		if (idNext != ID_NONE)
		{
			GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);
			return true;
		}

		this->SendSysMsg(STR_UNQUALIFIED);
		return false;
	}

	OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXT);
	if (idNext != ID_NONE)
		GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);

	return true;
}

int CUser::PushTaskID(OBJID idTask, OBJID idIter)
{
	if(idTask != ID_NONE && m_setTaskID.size() < MAX_MENUTASKSIZE)
	{
		m_setTaskID.push_back(idTask);
		m_setIterID.push_back(idIter);
		return m_setTaskID.size()-1;
	}
	return INDEX_NONE;
}

bool CUser::ProcessTask(int idx, LPCTSTR pszAccept)
{
	if(m_idTaskNpc == ID_NONE)
		return false;
	CNpc* pNpc = NULL;
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, m_idTaskNpc, IPP_OF(pNpc)))
	{
		return false;
	}
	CHECKF(pNpc);

	OBJID	idTask = GetTaskID(idx);
	if (idTask == ID_NONE)
		return false;
	SetIterID(idx);
	ClearTaskID();

	CTaskData* pTask = TaskSet()->GetObj(idTask);
	IF_NOT(pTask)
	{
		LOGERROR("Don't find ACTION ID in menu: %d", idTask);
		return false;
	}

	if (!this->TestTask(pTask))
	{
		OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXTFAIL);
		if (idNext != ID_NONE)
		{
			GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);
			return true;
		}

		this->SendSysMsg(STR_UNQUALIFIED);
		return false;
	}

	OBJID idNext	= pTask->GetInt(TASKDATA_IDNEXT);
	if (idNext != ID_NONE)
		GameAction()->ProcessAction(idNext, this, pNpc->QueryRole(), NULL, pszAccept);

	return true;
}

void CUser::AddTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return;

	DWORD dwMask = m_data.GetTaskMask()|(1<<idx);
	m_data.SetTaskMask(dwMask);
}

void CUser::ClrTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return;

	DWORD dwMask = m_data.GetTaskMask();
	dwMask	&= ~(1<<idx);
	m_data.SetTaskMask(dwMask);
}

bool CUser::ChkTaskMask		(int idx)
{
	IF_NOT (idx >= 0 && idx < 32)
		return false;

	return (m_data.GetTaskMask() & (1<<idx)) != 0;
}

bool CUser::CompleteMercenaryTask(OBJID idTask, OBJID idItem)
{
	CMercenaryTaskData* pTaskData = MercenaryTask()->QueryTaskDataByID(idTask);
	if (!pTaskData)
	{
		SendSysMsg(STR_INVALID_MERCENARYTASK);
		return false;
	}
	if (pTaskData->GetInt(MTASKDATA_USER_ID) == GetID())
	{
		if (pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_COMPLETED)
		{
			SendSysMsg(STR_TASK_NOT_FINISHED_YET);
			return false;
		}

		if (pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_ITEM
			|| pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_EUDEMON)
		{
			{
				CItem* pItem = pTaskData->GetResultItem();
				if (pItem && QueryPackage()->IsPackFull(1, &pItem))
				{
					SendSysMsg(STR_BAG_FULL);
					return false;
				}
			}
			CItem* pItem = pTaskData->PopResultItem();
			ASSERT(pItem);
			AddItem(pItem, true, true);
		}
		else if (pTaskData->GetInt(MTASKDATA_TYPE) ==_WANT_PK)
		{
		}
		else
		{
			::LogSave("Invalid mercenary task type [ID=%u, type=%u]", 
				pTaskData->GetID(), pTaskData->GetInt(MTASKDATA_TYPE));
			return false;
		}
		MercenaryTask()->DeleteTask(idTask);

		SendSysMsg(STR_CLOSE_TASK_OK);
	}
	else
	{
		if (pTaskData->GetInt(MTASKDATA_ACCEPT_USERID) != GetID()
			|| (pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_ACCEPTED
				&& pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_FINISHED))
		{
			SendSysMsg(STR_INVALID_MERCENARYTASK);
			return false;
		}
		if (pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_ITEM
			|| pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_EUDEMON)
		{
			CItem* pResultItem = GetItem(idItem);
			if (pResultItem && pResultItem->IsEudemon())
			{
				CallBackEudemon(pResultItem->GetID());
				DetachEudemon(pResultItem);
			}

			IF_NOT (pResultItem = PopItem(idItem, false, true))
				return false;

			if (pTaskData->AddResultItem(pResultItem))
			{
				CMsgItem msg;
				if(msg.Create(idItem, ITEMACT_DROP))
					this->SendMsg(&msg);

				pTaskData->SetInt(MTASKDATA_STATE, MTASKSTATE_FINISHED, true);
			}
			else
			{
				AddItem(pResultItem, false);
				SendSysMsg(STR_ILLEGAL_TASK_ITEM);
				return false;
			}
		}
		else if (pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_PK)
		{
		}
		else
		{
			::LogSave("Invalid mercenary task type [ID=%u, type=%u]", 
				pTaskData->GetID(), pTaskData->GetInt(MTASKDATA_TYPE));
			return false;
		}

		if (pTaskData->GetInt(MTASKDATA_STATE) == MTASKSTATE_FINISHED)
		{
			{
				CItem* setItems[_MAX_PRIZE];
				int nAmount = 0;
				for (int i=0; i<_MAX_PRIZE; i++)
				{
					OBJID idItem = pTaskData->GetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i));
					if (idItem != ID_NONE)
					{
						CItem* pItem = pTaskData->GetItem(idItem);
						IF_NOT (pItem)
							return false;
						setItems[nAmount]	= pItem;
						++nAmount;
					}
				}
				if (nAmount > 0 && QueryPackage()->IsPackFull(nAmount, setItems))
				{
					SendSysMsg(STR_BAG_FULL);
					return false;
				}
			}

			pTaskData->SetInt(MTASKDATA_STATE, MTASKSTATE_COMPLETED);
			
			for (int i=0; i<_MAX_PRIZE; i++)
			{
				OBJID idItem = pTaskData->GetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i));
				if (idItem != ID_NONE)
				{
					CItem* pItem = pTaskData->PopItem(idItem);
					if (pItem)
						AddItem(pItem, true, true);
					pTaskData->SetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i), ID_NONE);
				}
			}
			GainMoney(pTaskData->GetInt(MTASKDATA_PRIZE_MONEY), true);
			pTaskData->SetInt(MTASKDATA_PRIZE_MONEY, 0, true);

			SendSysMsg(STR_TAKE_PRIZE_OK);
		}
		else
		{
			SendSysMsg(STR_TASK_NOT_FINISHED_YET);
			return false;
		}
	}
	return true;
}

bool CUser::AcceptMercenaryTask(OBJID idTask)
{
	{
		CMercenaryTaskData* pTaskData = MercenaryTask()->QueryTaskDataAccepted(GetID());
		if (pTaskData)
		{
			SendSysMsg(STR_DUPLICATE_TASK);
			return false;
		}
	}

	CMercenaryTaskData* pTaskData = MercenaryTask()->QueryTaskDataByID(idTask);
	if (!pTaskData)
	{
		SendSysMsg(STR_INVALID_MERCENARYTASK);
		return false;
	}

	if (pTaskData->GetInt(MTASKDATA_USER_ID) == this->GetID())
	{
		SendSysMsg(STR_CANNOT_ACCEPT_MYTASK);
		return false;
	}

	if (pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_NONE)
	{
		SendSysMsg(STR_INVALID_MERCENARYTASK);
		return false;
	}

	if (GetMercenaryRank() < pTaskData->GetInt(MTASKDATA_RANK_REQ))
	{
		SendSysMsg(STR_LOW_MERCENARY_RANK);
		return false;
	}

	int nMoney = pTaskData->GetInt(MTASKDATA_PRIZE_MONEY);
	for (int i=0; i<_MAX_PRIZE; i++)
	{
		CItem* pItem = pTaskData->GetItemByIndex(i);
		if (pItem)
			nMoney += pItem->GetInt(ITEMDATA_PRICE);
	}
	nMoney = __max(500, nMoney/100);
	if (!SpendMoney(nMoney, true))
	{
		SendSysMsg(STR_NOT_ENOUGH_MONEY, nMoney);
		return false;
	}

	pTaskData->SetInt(MTASKDATA_STATE, MTASKSTATE_ACCEPTED);
	pTaskData->SetInt(MTASKDATA_ACCEPT_TIME, ::TimeGet(TIME_SECOND));
	pTaskData->SetInt(MTASKDATA_ACCEPT_USERID, GetID(), true);

	SendSysMsg(STR_ACCEPT_TASK_OK);
	return true;
}

bool CUser::CancelMercenaryTask(OBJID idTask)
{
	CMercenaryTaskData* pTaskData = MercenaryTask()->QueryTaskDataByID(idTask);
	if (!pTaskData)
	{
		SendSysMsg(STR_INVALID_MERCENARYTASK);
		return false;
	}
	if (pTaskData->GetInt(MTASKDATA_USER_ID) == GetID())
	{
		if (pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_NONE)
		{
			SendSysMsg(STR_CANNOT_CANCEL_TASK);
			return false;
		}
		{
			CItem* setItems[_MAX_PRIZE];
			int nAmount = 0;
			for (int i=0; i<_MAX_PRIZE; i++)
			{
				OBJID idItem = pTaskData->GetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i));
				if (idItem != ID_NONE)
				{
					CItem* pItem = pTaskData->GetItem(idItem);
					IF_NOT (pItem)
						return false;
					setItems[nAmount]	= pItem;
					++nAmount;
				}
			}
			if (nAmount > 0 && QueryPackage()->IsPackFull(nAmount, setItems))
			{
				SendSysMsg(STR_BAG_FULL);
				return false;
			}
		}
		DEBUG_TRY
		for (int i=0; i<_MAX_PRIZE; i++)
		{
			OBJID idItem = pTaskData->GetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i));
			if (idItem != ID_NONE)
			{
				CItem* pItem = pTaskData->PopItem(idItem);
				if (pItem)
					AddItem(pItem, true, true);
				pTaskData->SetInt((MTASKDATA)(MTASKDATA_PRIZE_ITEMID0+i), ID_NONE);
			}
		}
		DEBUG_CATCH("CUser::CancelMercenaryTask crash when return prize items")
		GainMoney(pTaskData->GetInt(MTASKDATA_PRIZE_MONEY), true);

		MercenaryTask()->DeleteTask(idTask);
	}
	else
	{
		if (pTaskData->GetInt(MTASKDATA_ACCEPT_USERID) != GetID()
			|| pTaskData->GetInt(MTASKDATA_STATE) != MTASKSTATE_ACCEPTED)
		{
			SendSysMsg(STR_INVALID_MERCENARYTASK);
			return false;
		}

		pTaskData->SetInt(MTASKDATA_ACCEPT_USERID, ID_NONE);
		pTaskData->SetInt(MTASKDATA_STATE, MTASKSTATE_NONE, true);

	}
	SendSysMsg(STR_CANCEL_TASK_OK);
	return true;
}
