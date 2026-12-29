#include "AllMsg.h"
#include "GameMap.h"
#include "AINpc.h"
#include "MapGroup.h"
#include "MapItem.h"
#include "basefunc.h"
#include "ActionDefine.h"
#include "MapTrap.h"
#include "UserTable.h"
#include "Item.h"
#include "DeadLoop.h"

#include "DropRuleMap.h"

const int	RECRUITMAGIC_SECS					= 10;
const int	DEFAULT_MONSTER_MAGIC_LEVEL			= 0;
const int	UNIDENT_PERCENT						= 20;

const int	AUTO_INC_LIFE_SECS					= 10;
const int	AUTO_INC_LIFE_PERCENT				= 10;

const int	SORB_REFLECT_SECS					= 6;

#define EXPLODEMONEY_RATE	4
#define EXPLODEMONEY_DOUBLE	15
MYHEAP_IMPLEMENTATION(CMonster,s_heap)
char	szPetTable[] = _TBL_PET;

CMonster::CMonster()
{
	SetObjType(OBJ_MONSTER);
	m_pType			= NULL;
	m_idNpc			= ID_NONE;
	m_pBattleSystem	= NULL;
	m_pData			= NULL;

	m_tFootPrint	= 0;
	m_posFootPrint.x	= 0;
	m_posFootPrint.y	= 0;

	m_link.Init(this);
	m_pMagicType	= NULL;
	m_pMagic		= NULL;

	m_pEudemonItem	= NULL;
	m_nPotential	= DEFAULT_EUDEMON_POTENTIAL;
	m_dwMaskData	= 0;

	m_bDecRole		= false;

	m_nKillNum		= 0;
	m_nKillNum4Potential	= 0;
	m_nKillNum4RelationShip	= 0;
	
	m_nAtkMode		= EATK_MODE_NONE;
}

CMonster::~CMonster()
{
	if(m_pData)
	{
		if(IsSynPet())
			MapManager()->RecyclePetID(GetID());
		else if(IsCallPet())
			MapManager()->RecycleCallPetID(GetID());

		if(m_pData->GetInt(PETDATA_LIFE) > 0)
			SaveInfo();
		else
			m_pData->DeleteRecord();
		m_pData->Release();
	}
	if(m_idNpc != ID_NONE)
	{
		LeaveMapGroup();
		m_idNpc = ID_NONE;
	}
	if (m_pBattleSystem)
	{
		delete m_pBattleSystem;
		m_pBattleSystem	= NULL;
	}
	
	if (m_pMagic)
		m_pMagic->SaveInfo();
	if (m_pMagic)
		m_pMagic->ReleaseByOwner();
	
	SAFE_RELEASE (m_setStatus);
}

bool CMonster::Create(PROCESS_ID idProcess, IRecordset* pRes)
{
	m_idProcess		= idProcess;

	ASSERT(!m_pData);

	m_pData = CPetData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pRes))
		return false;

	OBJID idType = m_pData->GetInt(PETDATA_TYPE);
	m_pType			= MonsterType()->GetObj(idType);
	CHECKF(m_pType);

	m_nDir			= ::RandGet(8);
	m_pMap			= MapManager()->GetGameMap(m_pData->GetInt(PETDATA_MAPID), false);
	if(!m_pMap)
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}

	m_idNpc			= MapManager()->SpawnNewPetID();
	m_nPosX			= m_pData->GetInt(PETDATA_RECORD_X);
	m_nPosY			= m_pData->GetInt(PETDATA_RECORD_Y);
	m_i64Effect		= KEEPEFFECT_NORMAL;
	m_nPose			= POSE_STAND;
	m_idGen			= m_pData->GetInt(PETDATA_GENID);

	m_nCurrLife		= m_pData->GetInt(PETDATA_LIFE);
	m_nCurrMana		= m_pData->GetInt(PETDATA_MANA);
	m_tFight.SetInterval(m_pType->GetInt(NPCTYPEDATA_ATKSPEED));
	m_tFight.Update();

	m_tSorbReflect.Clear();
	m_nTotalDamage	= 0;
	
	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, this);
	CHECKF(m_pBattleSystem);
	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	ST_CREATENEWNPC	info;
	memset(&info, 0, sizeof(ST_CREATENEWNPC));
	info.id				= GetID();
	info.usAction		= MSGAINPCINFO_CREATENEW;
	info.usType			= GetType();
	info.ucOwnerType	= m_pData->GetInt(PETDATA_OWNERTYPE);
	info.idOwner		= m_pData->GetInt(PETDATA_OWNERID);
	info.idMap			= GetMap()->GetID();
	info.usPosX			= GetPosX();
	info.usPosY			= GetPosY();
	info.idData			= m_pData->GetInt(PETDATA_GENID);
	info.nData			= GetData();
	CMsgMonsterInfo	msg;
	IF_OK(msg.Create(&info))
		this->SendMsg(&msg);

	return true;
}

bool CMonster::Create(PROCESS_ID idProcess, CNpcType* pType, const ST_CREATENEWNPC* pInfo, CUser* pUser, OBJID idItem)
{
	CHECKF(pType && pInfo && pUser);

	IF_OK(Create(idProcess, pType, pInfo, pUser->GetName()))
	{
		CHECKF(IsCallPet() || IsEudemon());

		if(IsMagicAtk())
		{
			m_pMagicType	= CMagic::FindMagicType(GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL);
			IF_NOT(m_pMagicType)
			{
				LOGERROR("Can't find magic type [%d] in monster type [%d]", GetMagicType(), pType->GetID());
				return false;
			}
		}

		m_pMagic = CMagic::CreateNew(idProcess, this->QueryRole());
		if (!m_pMagic || !m_pMagic->CreateAll())
			return false;

		CMsgCallPetInfo	msg;
		IF_OK(msg.Create(GetID(), GetLookFace(), pType->GetInt(NPCTYPEDATA_AITYPE), GetPosX(), GetPosY(), idItem))
			pUser->SendMsg(&msg);

		m_pOwner		= pUser->QueryLink();

		if (IsEudemon())
		{
			CMsgUserAttrib msg;
			if (msg.Create(this->GetID(), _USERATTRIB_POTENTIAL, this->GetPotential()))
				this->SendMsg(&msg);
		}
		return true;
	}
	return false;
}

bool CMonster::Create(PROCESS_ID idProcess, CNpcType* pType, const ST_CREATENEWNPC* pInfo, LPCTSTR pszName )
{
	m_idProcess		= idProcess;

	CHECKF(pType);

	m_idNpc			= pInfo->id;
	m_nDir			= ::RandGet(8);
	m_pMap			= MapManager()->GetGameMap(pInfo->idMap);
	m_nPosX			= pInfo->usPosX;
	m_nPosY			= pInfo->usPosY;
	m_i64Effect		= KEEPEFFECT_NORMAL;
	m_nPose			= POSE_STAND;
	m_idGen			= pInfo->idData;

	m_pType			= pType;

	m_nCurrLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
	m_nCurrMana		= m_pType->GetInt(NPCTYPEDATA_MANA);
	m_tFight.SetInterval(m_pType->GetInt(NPCTYPEDATA_ATKSPEED));
	m_tFight.Update();

	if(!m_pMap)
		return false;

	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, this);
	CHECKF(m_pBattleSystem);
	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	if(!IsCallPet() && !IsEudemon())
	{
		CMsgMonsterInfo	msg;
		IF_OK(msg.Create(pInfo))
			this->SendMsg(&msg);
	}

	if(!IsSynPet() || pInfo->idOwner == ID_NONE)
		return true;

	m_pData = CPetData::CreateNew();
	IF_OK(m_pData)
	{
		IF_OK(m_pData->Create(GameDataDefault()->GetPetData(), ID_NONE))
		{
			m_pData->SetInt(PETDATA_OWNERID, pInfo->idOwner);
			m_pData->SetInt(PETDATA_OWNERTYPE, pInfo->ucOwnerType);
			m_pData->SetInt(PETDATA_GENID, pInfo->idData);
			m_pData->SetInt(PETDATA_TYPE, pInfo->usType);
			if(pszName)
				m_pData->SetStr(PETDATA_NAME, pszName, _MAX_NAMESIZE);
			else
				m_pData->SetStr(PETDATA_NAME, pType->GetStr(NPCTYPEDATA_NAME), _MAX_NAMESIZE);
			m_pData->SetInt(PETDATA_LIFE, m_nCurrLife);
			m_pData->SetInt(PETDATA_MANA, m_nCurrMana);
			m_pData->SetInt(PETDATA_MAPID, pInfo->idMap);
			m_pData->SetInt(PETDATA_RECORD_X, pInfo->usPosX);
			m_pData->SetInt(PETDATA_RECORD_Y, pInfo->usPosY);
			m_pData->SetInt(PETDATA_DATA, pInfo->nData);
			OBJID idPet = m_pData->InsertRecord();

			return idPet != ID_NONE;
		}
		else
		{
			SAFE_RELEASE(m_pData);
		}
	}
	return false;
}

void CMonster::OnTimer(time_t tCurr)
{
	if(!this->IsAlive() && !m_bLeaveMap)
	{
		if ((m_tDie.IsActive() && m_tDie.GetRemain() < NPCDIEDELAY_SECS/2)
			&& !(m_i64Effect & KEEPEFFECT_DISAPPEARING)
			&& !this->QueryStatus(STATUS_LOCK))
		{
			this->SetStatus(STATUS_DISAPPEARING);
		}
	}
	if(IsDeleted())
		return ;

	DEBUG_TRY
	if (IsAlive() && m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) == SIMPLEMAGIC_RECRUIT && m_tAddLife.IsActive() && m_tAddLife.ToNextTime(RECRUITMAGIC_SECS))
	{
		if(GetLife() < GetMaxLife())
		{
			int nAddLife = GetMaxLife() * GetRecruitMagicPercent() / 100;
			int nLoseLife = ::CutRange((int)GetMaxLife() - (int)GetLife(), (int)0, (int)GetMaxLife());
			nAddLife = ::CutOverflow(nAddLife, nLoseLife);
			AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);

			CMsgMagicEffect	msg;
			IF_OK(msg.Create(GetID(), SIMPLEMAGIC_RECRUIT, 0, GetID(), nAddLife, GetDir()))
				BroadcastRoomMsg(&msg, EXCLUDE_SELF);

			m_nFightPause	+= 1000;
		}
		else
		{
			m_tAddLife.Clear();
		}
	}
	DEBUG_CATCH("CMonster add life");
	
	DEBUG_TRY
	if (IsAlive() && IsEudemon() && m_pEudemonItem)
	{
		if (!m_tIncLife.IsActive())
			m_tIncLife.Startup(AUTO_INC_LIFE_SECS);
		else
		{
			 if (m_tIncLife.ToNextTime() && GetLife() < GetMaxLife())
			 {
				 int nAddLife = GetMaxLife()*AUTO_INC_LIFE_PERCENT/100;
				 AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
			 }
		}
	}
	DEBUG_CATCH("CMonster increase life");

	DEBUG_TRY
	if (m_tSorbReflect.IsActive() && m_tSorbReflect.ToNextTime())
	{
		if (m_pBattleSystem && m_pBattleSystem->IsActived() && m_nTotalDamage>0)
		{
			IRole* pTarget = this->FindAroundRole(m_pBattleSystem->GetTargetID());
			if (pTarget)
			{
				int nLifeLost = __min(m_nTotalDamage, pTarget->GetLife());
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
				pTarget->BeAttack(BY_WEAPON, this, nLifeLost);
				if (!pTarget->IsAlive())
					this->Kill(pTarget, DIE_NORMAL);
			}
		}

		m_nTotalDamage = 0;
	}
	DEBUG_CATCH("CMonster sorb reflect timer crash.")

	DEBUG_TRY
	if (m_pBattleSystem && m_pBattleSystem->IsActived() 
		&& m_tFight.ToNextTick(GetInterAtkRate() + m_nFightPause)
		&& (!QueryMagic() || !QueryMagic()->IsActive()))
	{
		m_pBattleSystem->ProcAttack_Hand2Hand();
		m_nFightPause	= 0;
	}
	DEBUG_CATCH("CMonster ProcAttack_Hand2Hand");

	if (m_pMagic)
	{
		DEBUG_TRY
		DEADLOOP_CHECK(PID, "QueryMagic()->OnTimer")
		m_pMagic->OnTimer(tCurr);
		DEBUG_CATCH("CMonster magic timer crash.")
	}

	DEBUG_TRY
	bool	bDetachTeamStatus = true;
	bool	bDetachAddExpStatus = true;
	if (IsAlive())
	{
		if (m_pOwner)
		{
			CTeam* pTeam = m_pOwner->GetTeam();
			if (pTeam)
			{
				CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
				if (pLeader && pLeader->IsAlive()
					&& this->GetMap()->GetID() == pLeader->GetMap()->GetID()
					&& this->GetDistance(pLeader->QueryMapThing()) <= _RANGE_TEAM_STATUS)
				{
					bDetachTeamStatus = false;
				}
				if (pLeader && pLeader->QueryStatus(STATUS_ADD_EXP))
					bDetachAddExpStatus = false;
			}
		}
	}

	for(int i = QueryStatusSet()->GetAmount()-1; i >= 0; i--)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
		{
			pStatus->OnTimer(tCurr);
			if(!pStatus->IsValid()
				|| (bDetachTeamStatus && pStatus->GetID() >= STATUS_TEAM_BEGIN && pStatus->GetID() <= STATUS_TEAM_END)
				|| (bDetachAddExpStatus && pStatus->GetID() == STATUS_ADD_EXP))
			{
				QueryStatusSet()->DelObj(pStatus->GetID());
			}
		}
	}
	DEBUG_CATCH("monster magic poison")

	DEBUG_TRY
	if((IsCallPet() || IsEudemon()) && m_pOwner == NULL)
	{
		if(!IsDeleted())
		{
			LOGERROR("Call pet don't find owner! del self.");
			DelMonster(DEL_NOW);
		}
	}
	DEBUG_CATCH("RoleManager()->QuerySet()->DelObj")
}

void CMonster::ClearAllStatus()
{
	for(int i = QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
			QueryStatusSet()->DelObj(pStatus->GetID());
	}
}

bool CMonster::SendMsg(CNetMsg* pMsg)
{
	if ((this->IsEudemon() || this->IsCallPet()) && m_pOwner)
		return m_pOwner->SendMsg(pMsg);
	else
		return MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(m_idNpc, pMsg);
}

void CMonster::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CRole::BroadcastRoomMsg(pMsg, bSendSelf);
}

void CMonster::BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(GetName(), ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastRoomMsg(&msg, bSendSelf);
}

void CMonster::BroadcastMapMsg(CNetMsg* pMsg, bool bSendSelf )
{ 
	CMapPtr pMap = this->GetMap();
	if(pMap)
		UserManager()->BroadcastMapMsg(pMap->GetID(), pMsg);
	if(bSendSelf)
	{
		if ((IsCallPet() || IsEudemon()) && m_pOwner)
			m_pOwner->SendMsg(pMsg);
		else
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(ID_NONE, pMsg);
	}
}

void CMonster::BroadcastMapMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastMapMsg(&msg, bSendSelf);
}

bool CMonster::SendSelfToBlock()
{
	CMsgPlayer msg;
	if (msg.Create((IRole*)this))
		this->BroadcastRoomMsg(&msg);

	return true;
}

bool CMonster::SendLeaveFromBlock()
{
	if(!m_bLeaveMap)
	{
		m_bLeaveMap = true;

		CMsgAction	msg;
		if(msg.Create(GetID(), 0, 0, 0, actionLeaveMap))
			this->BroadcastRoomMsg(&msg, INCLUDE_SELF);

		if (this->IsEudemon() && m_pOwner)
			m_pOwner->SendMsg(&msg);
	}

	return true;
}

void CMonster::SendShow(IRole* pRole)
{
	CHECK(pRole);

	CMsgPlayer	msg;
	if(msg.Create((IRole*)this))
		pRole->SendMsg(&msg);
}

bool CMonster::SendSysMsg(const char* fmt, ...)
{ 
	MSGBUF	szMsg;
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	CMsgTalk msg;
	if (msg.Create(SYSTEM_NAME, GetName(), szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		return this->SendMsg(&msg);

	return false;
}

bool CMonster::CheckCrime(IRole* pRole)
{
	return IsEudemon() && m_pOwner && m_pOwner->CheckCrime(pRole);
}

bool CMonster::AddAttrib(int idxAttr, __int64 i64Data, int nSynchro)
{
	CMsgUserAttrib	msg;
	if(!msg.Create(GetID(), _USERATTRIB_NONE, _USERATTRIB_NONE))
		return false;

	if(i64Data)
	{
		switch(idxAttr)
		{
		case	_USERATTRIB_LIFE:
			{
				if (this->IsEudemon())
				{
					IF_OK (m_pEudemonItem)
					{
						int nCurrLife = ::CutTrail(0, m_pEudemonItem->GetInt(ITEMDATA_EUDEMON_LIFE)+(int)i64Data);
						int nMaxLife = GetMaxLife();
						nCurrLife = ::CutOverflow(nCurrLife, nMaxLife);
						m_pEudemonItem->SetInt(ITEMDATA_EUDEMON_LIFE, nCurrLife);

						CMsgItemAttrib	msgItemAttrib;
						if (msgItemAttrib.Create(m_pEudemonItem->GetID(), _ITEMATTRIB_EUDEMON_LIFE, m_pEudemonItem->GetInt(ITEMDATA_EUDEMON_LIFE)))
							m_pOwner->SendMsg(&msgItemAttrib);
					}
				}
				else
				{
					if ((int)this->GetLife() + i64Data <= 0)
					{
						m_nCurrLife	= 0;
					}
					else
						m_nCurrLife	= this->GetLife() + i64Data;
				}
				if (GetLife()*100/GetMaxLife() > MAX_FRENZY_LIFE_PERCENT)
				{
					CRole::DetachStatus(this->QueryRole(), STATUS_FRENZY);
				}

				IF_NOT (msg.Append(_USERATTRIB_LIFE, GetLife()))
					return false;
			}
			break;
		case	_USERATTRIB_POTENTIAL:
			{
				if (this->IsEudemon())
				{
					m_nPotential = __max(0, __min(m_nPotential + (int)i64Data, MAX_EUDEMON_POTENTIAL));
					IF_NOT (msg.Append(_USERATTRIB_POTENTIAL, m_nPotential))
						return false;
				}
			}
			break;
		case	_USERATTRIB_MANA:
			{
					return false;
			}
			break;
		case	_USERATTRIB_EXP:
			{
					return false;
			}
			break;
		case	_USERATTRIB_MONEY:
			{
					return false;
			}
			break;
		default:
			return false;
		}
	}

	if(nSynchro != SYNCHRO_FALSE)
	{
		switch(nSynchro)
		{
		case SYNCHRO_TRUE:
			this->SendMsg(&msg);
			break;

		case SYNCHRO_BROADCAST:
			this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			break;

		default:
			break;
		}
	}

	return true;
}

void CMonster::ProcessAfterMove()
{
	IThingSet* pSet = GetMap()->QueryBlock(GetPosX(), GetPosY()).QuerySet();
	for(int i = 0; i < pSet->GetAmount(); i++)
	{
		IMapThing* pTarget = pSet->GetObjByIndex(i);
		CMapTrap* pTrap;
		if(pTarget && pTarget->QueryObj(OBJ_TRAP, IPP_OF(pTrap))
				&& pTrap->IsTrapSort() && pTarget->GetPosX() == GetPosX() && pTarget->GetPosY() == GetPosY())
		{
			pTrap->TrapAttack(QueryRole());
		}
	}
}

void CMonster::ProcessOnMove(int nMoveMode)
{
	SetPose(_ACTION_STANDBY);
	if(nMoveMode != MOVEMODE_JUMPMAGICATTCK && nMoveMode != MOVEMODE_COLLIDE && nMoveMode != MOVEMODE_SYNCHRO)
		ClrAttackTarget();

	m_tFootPrint = ::TimeGet();
	m_posFootPrint.x = this->GetPosX();
	m_posFootPrint.y = this->GetPosY();
}

void CMonster::GetFootPrint	(int& nPosX, int& nPosY)
{
	if (::TimeGet()-m_tFootPrint >= TIME_FOOTPRINT)
	{
		nPosX = this->GetPosX();
		nPosY = this->GetPosY();
	}
	else
	{
		nPosX = m_posFootPrint.x;
		nPosY = m_posFootPrint.y;
	}
}

bool CMonster::Freeze(int nPower)
{
	if(IsAlive())
	{
		if(nPower > 0)
		{
			return false;
		}
		else
		{
			return true;
		}
	}

	return false;
}

bool CMonster::SetAttackTarget(IRole* pTarget )
{
	if(pTarget == NULL)
	{
		m_pBattleSystem->ResetBattle();
		return true;
	}

	if(pTarget->QueryOwnerUser() && GetMap()->IsInRegionType(REGION_PK_PROTECTED, GetPosX(), GetPosY()))
		return false;
	
	if(this->GetDistance(pTarget->QueryMapThing()) > GetAttackRange(pTarget->GetSizeAdd()))
		return false;

	m_pBattleSystem->CreateBattle(pTarget->GetID());
	return true;
}

bool CMonster::AutoSkillAttack(IRole* pTarget)
{
	CHECKF(pTarget);

	if (m_pMagic && m_pMagic->AutoAttackTarget(pTarget))
		return true;

	if(!IsMagicAtk())
		return false;

	CHECKF(m_pMagicType);
	switch(m_pMagicType->GetInt(MAGICTYPEDATA_SORT))
	{
	case	MAGICSORT_RECRUIT:
		{
			if(m_pOwner && m_tMagic.ToNextTime(m_pMagicType->GetInt(MAGICTYPEDATA_STEP)))
			{
				if(m_pOwner->GetLife() < m_pOwner->GetMaxLife())
				{
					int nAdd = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAdd, SYNCHRO_TRUE);

					CMsgMagicEffect	msg;
					IF_OK(msg.Create(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, m_pOwner->GetID(), nAdd, GetDir()))
						BroadcastRoomMsg(&msg, INCLUDE_SELF);
				}
			}
		}
		break;
	case	MAGICSORT_ADDMANA:
		{
			if(m_pOwner && m_tMagic.ToNextTime(m_pMagicType->GetInt(MAGICTYPEDATA_STEP)))
			{
				if(m_pOwner->GetMana() < m_pOwner->GetMaxMana())
				{
					int nAdd = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
					m_pOwner->AddAttrib(_USERATTRIB_MANA, nAdd, SYNCHRO_TRUE);

					CMsgMagicEffect	msg;
					IF_OK(msg.Create(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, m_pOwner->GetID(), nAdd, GetDir()))
						BroadcastRoomMsg(&msg, INCLUDE_SELF);
				}
			}
		}
		break;
	case	MAGICSORT_BOMB:
		{
			DEBUG_TRY
			{
				if(!IsCallPet() && !IsEudemon())
					ProcessBomb();
				else
					return false;
			}
			DEBUG_CATCH("CMonster::ProcessBomb()")
		}
		break;
	case	MAGICSORT_VAMPIRE:
	case	MAGICSORT_INSTEAD:
		{
			return false;
		}
		break;
	default:
		ASSERT(!"Nonsupport monster magic sort!!!");
		return false;
	}

	return true;
}

bool CMonster::AdditionMagic(int nLifeLost, int nDamage)
{
	if(!IsMagicAtk())
		return false;

	CHECKF(m_pMagicType);
	switch(m_pMagicType->GetInt(MAGICTYPEDATA_SORT))
	{
	case	MAGICSORT_RECRUIT:
	case	MAGICSORT_ADDMANA:
	case	MAGICSORT_BOMB:
	case	MAGICSORT_INSTEAD:
		{
			return false;
		}
		break;
	case	MAGICSORT_VAMPIRE:
		{
			if(m_pOwner && nLifeLost)
			{
				if(m_pOwner->GetLife() < m_pOwner->GetMaxLife())
				{
					int nAdd = ::CutTrail(0, CRole::AdjustDataEx(nLifeLost, m_pMagicType->GetInt(MAGICTYPEDATA_POWER)));
					if(nAdd)
						m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAdd, SYNCHRO_TRUE);
				}
			}
		}
		break;
	default:
		ASSERT(!"Nonsupport monster magic sort !!!");
		return false;
	}

	return true;
}

int CMonster::GetDieMode()
{
	CHECKF(m_pMagicType);

	if (m_pMagicType->GetInt(MAGICTYPEDATA_WEAPON_HIT) == CMagic::HIT_BY_MAGIC)
		return DIE_MAGIC;
	else if (IsBowman())
		return DIE_ARROWSHOOT;
	else
		return DIE_NORMAL;
}

void CMonster::ProcessBomb()
{
	CHECK(IsMagicAtk());
	CHECK(m_pMagicType);
	CHECK(m_pOwner);

	int	nPower = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
	int	nRange = m_pMagicType->GetInt(MAGICTYPEDATA_RANGE);

	POINT	pos;
	pos.x			= GetPosX();
	pos.y			= GetPosY();
	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;
	MAPTHING_SET	setTarget;
	GetMap()->CollectMapThing(setTarget, pos, nRange, OBJ_USER|OBJ_MONSTER|OBJ_NPC);
	vector<IRole*>	setRole;
	vector<int>		setPower;

	for(int i = ::CutTrail<int>(pos.x-nRange, 0); i <= pos.x+nRange && i < GetMap()->GetWidth(); i++)
	{
		for(int j = ::CutTrail<int>(pos.y-nRange, 0); j <= pos.y+nRange && j < GetMap()->GetHeight(); j++)
		{
			POINT posThis;
			posThis.x	= i;
			posThis.y	= j;
			if(!CUser::IsInCircle(posThis, pos, nRange))
				continue;

			int idx = POS2INDEX(posThis.x - pos.x + nRange, posThis.y - pos.y + nRange, nSize, nSize);
			ASSERT(idx>=0 && idx<setTarget.size());
			if(setTarget[idx])
			{
				IRole* pRole = NULL;
				if(setTarget[idx]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole))
				{
					bool bByMagic = m_pMagicType->GetInt(MAGICTYPEDATA_WEAPON_HIT) == CMagic::HIT_BY_MAGIC;
					int	nPower	= CBattleSystem::CalcPower(bByMagic, QueryRole(), pRole, m_pMagicType->GetInt(MAGICTYPEDATA_POWER));

					{
						setRole.push_back(pRole);
						setPower.push_back(nPower);
					}
				}
			}
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, pos.x, pos.y, GetDir()))
	{
		for(int i = 0; i < setRole.size(); i++)
			msg.AppendRole(setRole[i]->GetID(), setPower[i]);
		BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	for( i = 0; i < setRole.size(); i++)
	{
		if(m_pOwner->CheckCrime(setRole.at(i)))
			break;
	}

	int	nExp = 0;
	for (i = 0; i < setRole.size(); i++)
	{
		int nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
		setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
		CNpc* pNpc;
		if(setRole[i]->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsAwardScore())
			m_pOwner->AwardSynWarScore(pNpc, nLifeLost);

		if (setRole[i]->IsMonster())
		{
			nExp += m_pOwner->AdjustExp(setRole[i], nLifeLost);
		}

		setRole[i]->BeAttack(BY_MAGIC, QueryRole(), setPower[i]);
		if(!setRole[i]->IsAlive())
			Kill(setRole[i], GetDieMode());
	}

	AwardBattleExp(nExp);
}

int CMonster::Attack(IRole* pTarget)
{
	CHECKF(pTarget);

	int nTempAdjust = 0;
	int nDamage = CBattleSystem::CalcPower(IsSimpleMagicAtk(), QueryRole(), pTarget, nTempAdjust, true);

	if (pTarget->TransferShield(BY_WEAPON, QueryRole(), nDamage))
	{
	}
	else
	{
		int nLoseLife = ::CutOverflow(nDamage, (int)pTarget->GetLife());
		if (nLoseLife > 0)
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);

		pTarget->BeAttack(BY_WEAPON, QueryRole(), nDamage);
	}

	CGameMap* pMap = this->GetMap();
	if (pMap && m_pOwner)
	{
		if (!pTarget->IsEvil()
			&& !pMap->IsDeadIsland())
		{
			if (!m_pOwner->QueryStatus(STATUS_CRIME))
				m_pOwner->SetCrimeStatus();
		}
	}

	IStatus* pStatus = QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = ::CutTrail(0, MulDiv(nDamage, pStatus->GetPower(), 100));
		if (nLifeGot > 0)
			this->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return nDamage;
}

bool CMonster::BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable )
{
	if (m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) == SIMPLEMAGIC_RECRUIT && !m_tAddLife.IsActive())
		m_tAddLife.Startup(RECRUITMAGIC_SECS);
	
	CRole::DetachStatus(this->QueryRole(), STATUS_FREEZE);
	
	if (QueryStatus(STATUS_SORB_REFLECT))
		m_nTotalDamage += nPower;

	return true;
}

void CMonster::Kill(IRole* pTarget, DWORD dwDieWay)
{
	CHECK(pTarget);

	CMsgInteract msg;
	if(msg.Create(INTERACT_KILL, this->GetID(), pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), dwDieWay))
		pTarget->BroadcastRoomMsg(&msg, true);

#ifdef	LOCAL_DEBUG
	CMonster* pMonster;
	if(pTarget->QueryObj(OBJ_NPC, IPP_OF(pMonster)))
		LOGERROR("怪物[%s][%d]在[%d,%d]杀死了[%s][%d]", GetName(), GetType(), 
						GetPosX(), GetPosY(), pMonster->GetName(), pMonster->GetType());
#endif

	if(m_pOwner)
	{
		CUser*	pTargetUser=NULL;
		if(pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
			m_pOwner->ProcessPk(pTargetUser);
	}

	if (QueryStatus(STATUS_FRENZY2))
		++m_nKillNum;

	if (this->IsEudemon())
	{
		++m_nKillNum4Potential;
		if (m_nKillNum4Potential >= ADD_POTENTIAL_KILLNUM)
		{
			m_nKillNum4Potential = 0;
			AddAttrib(_USERATTRIB_POTENTIAL, ADD_POTENTIAL_PER_KILLNUM, SYNCHRO_TRUE);
		}

		++m_nKillNum4RelationShip;
		if (m_nKillNum4RelationShip >= ADD_RELATIONSHIP_KILLNUM)
		{
			if (QueryOwnerUser())
			{
				UCHAR setDivine[10];
				memset(setDivine, 0, sizeof(setDivine));
				for (int i=0; i<m_pOwner->GetEudemonAmount(); i++)
				{
					CMonster* pEudemon = m_pOwner->QueryEudemonByIndex(i);
					if (pEudemon && pEudemon->GetID() != this->GetID())
					{
						OBJID idDivine = pEudemon->GetDivineID();
						++setDivine[idDivine];
					}
				}
				for (i=1; i<=8; i++)
				{
					if (setDivine[i] > 0)
					{
						if (::RandGet(1000) < 10)
							this->AddRelationShip(i, ADD_RELATIONSHIP_PER_TIME);
					}
					else
					{
						if (::RandGet(1000) < 5)
							this->AddRelationShip(i, -1*ADD_RELATIONSHIP_PER_TIME);
					}
				}
			}
		}
	}

	pTarget->BeKill((IRole*)this);
}

void CMonster::BeKill(IRole* pRole )
{
	if(IsDeleted())
		return ;

	if(m_pData)
	{
		m_pData->SetInt(PETDATA_LIFE, 0);
	}

	if (this->IsEudemon() && m_pEudemonItem && m_pOwner)
	{
		int nFidelity = __max(0, m_pEudemonItem->GetInt(ITEMDATA_FIDELITY) - EUDEMON_DEC_FIDELITY_WHEN_DIE);
		m_pEudemonItem->SetInt(ITEMDATA_FIDELITY, nFidelity, true);

		CMsgItemAttrib msg;
		if (msg.Create(m_pEudemonItem->GetID(), _ITEMATTRIB_FIDELITY, m_pEudemonItem->GetInt(ITEMDATA_FIDELITY)))
			m_pOwner->SendMsg(&msg);

		CUser* pAtkUser = NULL;
		CMonster* pMonster = NULL;
		if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsEudemon())
			pAtkUser = pMonster->QueryOwnerUser();
		else
			pRole->QueryObj(OBJ_USER, IPP_OF(pAtkUser));

		if (pAtkUser && pAtkUser->GetID() != m_pOwner->GetID())
		{
			m_pOwner->QueryEnemy()->Add(pAtkUser->GetID(), pAtkUser->GetName(), SYNCHRO_TRUE, UPDATE_TRUE);
		}
	}

	CUser* pActionUser = NULL;
	if(pRole)
		pActionUser = pRole->QueryOwnerUser();
	OBJID idMapItemOwner = NULL;
	if(pActionUser)
		idMapItemOwner = pActionUser->GetID();

	if((IsCallPet() ) && IsMagicAtk() && m_pMagicType && m_pMagicType->GetInt(MAGICTYPEDATA_SORT) == MAGICSORT_BOMB)
	{
		DEBUG_TRY
		ProcessBomb();
		DEBUG_CATCH("CMonster::ProcessBomb()")
	}

	IStatus * pStatus = pRole->QueryStatus(STATUS_ADJUST_DROPMONEY);

	int nChanceAdjust = 100;
	CUser* pUser = NULL;
	if (pRole->QueryObj(OBJ_USER, IPP_OF(pUser)) && (NAME_GREEN == CMonster::GetNameType(pRole->GetLev(), this->GetLev())))
		nChanceAdjust = 20;

	if (::RandGet(100) < (m_pType->GetInt(NPCTYPEDATA_DROP_MONEY_CHANCE)*nChanceAdjust/100))
	{
		DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
		DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
		DWORD dwMoney = dwMoneyMin + ::RandGet(dwMoneyMax - dwMoneyMin + 1);
		if (pStatus)
			dwMoney = ::CutTrail(0, AdjustData(dwMoney, pStatus->GetPower()));						

		this->DropMoney(dwMoney, idMapItemOwner);
	}
	if (::RandGet(100) < (EXPLODEMONEY_RATE*nChanceAdjust/100))
	{
		DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
		DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
		DWORD dwMoney = (dwMoneyMin + ::RandGet(dwMoneyMax - dwMoneyMin + 1)) * EXPLODEMONEY_DOUBLE;
		
		if (pStatus)
			dwMoney = ::CutTrail(0, AdjustData(dwMoney, pStatus->GetPower()));						

		int nHeapNum = 5 + ::RandGet(4);
		DWORD dwMoneyAve = dwMoney / nHeapNum;
		for(int i=0; i<nHeapNum; i++)
		{
			DWORD dwMoneyTmp = MulDiv(dwMoneyAve, 90 + RandGet(21), 100);
			this->DropMoney(dwMoneyTmp, idMapItemOwner);
		}
	}

	if (m_pType->GetInt(NPCTYPEDATA_ACTION))
	{
		GameAction()->ProcessAction(m_pType->GetInt(NPCTYPEDATA_ACTION), pActionUser, this);
	}
	{
		OBJID	idRuleGroup = m_pType->GetInt(NPCTYPEDATA_DROP_ITEM_RULE);
		CDropRuleGroup*	pDropRuleGroup = NULL;
		if ((ID_NONE != idRuleGroup) && (pDropRuleGroup	= DropRuleMap()->GetObjByIndex(idRuleGroup)))
		{
			int nDropNum = 0;
			int nAtkLev = this->GetLev();
			if(pRole)
				nAtkLev = pRole->GetLev();

			int nRate = ::RandGet(10000);

			int nChance = CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE3), nAtkLev, this->GetLev());
			if (nRate < __min(10000, nChance))
			{
				nDropNum = 10 + ::RandGet(6);
			} else {
				nChance += CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE2), nAtkLev, this->GetLev());
				if (nRate < __min(10000, nChance))
				{
					nDropNum = 6 + ::RandGet(4);
				} else {
					nChance += CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE1), nAtkLev, this->GetLev());
					if (nRate < __min(10000, nChance))
					{
						nDropNum = 2 + ::RandGet(4);
					} else {
						nChance += CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_DROP_ITEM_CHANCE), nAtkLev, this->GetLev());
						if (nRate < __min(10000, nChance))
							nDropNum = 1;
					}
				}
			}

			for (int i=0; i<nDropNum; i++)
			{
				OBJID	idItemType = pDropRuleGroup->GetDropItem();
				if (idItemType != ID_NONE)
				{
					int nAddLuck = 0;
					int nAddAtk = 0;

					int	nUserLuck = 0;
					if(pRole)
						nUserLuck = pRole->GetLuck();
					if (!this->DropItem(idItemType, idMapItemOwner, nAddLuck, nAddAtk, nUserLuck,true))
						break;
				}
			}
		}
	}

	if (this->IsMonster())
	{
		CMonster* pGhost = QueryGhostEudemon(pActionUser);
		if (pGhost)
			pGhost->AbsorbSoul(this->QueryRole());
	}

	this->SetStatus(STATUS_DIE);
	if (this->IsEudemon() && m_pEudemonItem)
		m_pOwner->CallBackEudemon(m_pEudemonItem->GetID(), false);
	else
		DelMonster();

	DEBUG_TRY
	if(IsInsteadMagic() && m_pOwner)
	{
		m_pOwner->BeKill();
	}
	DEBUG_CATCH("instead kill!")
}

CMonster* CMonster::QueryGhostEudemon(CUser* pUser)
{
	if (!pUser)
		return NULL;

	for (int i=0; i<pUser->GetEudemonAmount(); i++)
	{
		CMonster* pEudemon = pUser->QueryEudemonByIndex(i);
		if (pEudemon && pEudemon->IsGhostEudemon())
			return pEudemon;
	}

	CTeam* pTeam = pUser->GetTeam();
	for (int i=0; pTeam && i<pTeam->GetMemberAmount(); i++)
	{
		CUser* pMember = UserManager()->GetUser(pTeam->GetMemberByIndex(i));
		if (!pMember || pMember->GetMapID() != this->GetMap()->GetID())
			continue;
		for (int j=0; j<pMember->GetEudemonAmount(); j++)
		{
			CMonster* pEudemon = pMember->QueryEudemonByIndex(j);
			if (pEudemon && pEudemon->IsGhostEudemon()
				&& abs(pEudemon->GetPosX()-this->GetPosX()) <= _RANGE_EXPSHARE
				&& abs(pEudemon->GetPosY()-this->GetPosY()) <= _RANGE_EXPSHARE)
				return pEudemon;
		}
	}
	return NULL;
}

void CMonster::AbsorbSoul(IRole* pDead)
{
	CHECK(pDead);
	if (!IsGhostEudemon() || !m_pEudemonItem || !m_pOwner)
		return;

	const int	FULL_SOUL	= 10000;
	int nLev	= GetLev();
	int nAdd	= nLev <= 20 ? FULL_SOUL : nLev <= 50 ? 1000 : nLev <= 70 ? 500 : nLev <= 90 ? 334 : 250;
	int nOld	= m_pEudemonItem->m_nSoul;
	m_pEudemonItem->m_nSoul	= nOld + nAdd;
	if (m_pEudemonItem->m_nSoul >= FULL_SOUL)
	{
		RebornEudemon();
		return;
	}

	CMsgInteract	msg;
	IF_OK(msg.Create(INTERACT_SOUL, GetID(), pDead->GetID(), GetPosX(), GetPosY(), (DWORD)(m_pEudemonItem->m_nSoul/100 - nOld/100)))
		BroadcastRoomMsg(&msg, INCLUDE_SELF);
}

void CMonster::RebornEudemon()
{
	if (!IsGhostEudemon() || !m_pEudemonItem || !m_pOwner)
		return;

	m_pEudemonItem->m_nSoul	= 0;
	m_i64Effect	&= ~(KEEPEFFECT_DIE|KEEPEFFECT_GHOST);
	if (m_bDecRole)
	{
		m_bDecRole	= false;
		GetMap()->IncRole(GetPosX(), GetPosY());
	}
	m_pEudemonItem->SetInt(ITEMDATA_EUDEMON_LIFE, m_pEudemonItem->GetEudemonMaxLife(), true);
	AddAttrib(_USERATTRIB_LIFE, GetMaxLife(), SYNCHRO_BROADCAST);

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(GetID(), _USERATTRIB_KEEPEFFECT, m_i64Effect))
		BroadcastRoomMsg(&msg, INCLUDE_SELF);
	CMsgPlayer	msgPlayer;
	IF_OK(msgPlayer.Create(QueryRole()))
		BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);
}

void CMonster::DelMonster(bool bNow )
{
	CHECK(!IsDeleted());

	if (m_pEudemonItem)
		m_pEudemonItem = NULL;

	if (!m_bDecRole)
	{
		m_bDecRole	= true;
		GetMap()->DecRole(this->GetPosX(), this->GetPosY());
	}

	if(m_pData)
	{
		m_pData->SetInt(PETDATA_LIFE, 0);
	}

	if(bNow)
	{
		m_tDie.Startup(0);
		SendLeaveFromBlock();

		ClrBroadcastSet();
	}
	else
		m_tDie.Startup(NPCDIEDELAY_SECS);
}

void CMonster::SendDamageMsg(OBJID idTarget, int nDamage)
{
	if(IsSimpleMagicAtk())
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(GetID(), m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE), 0, idTarget, nDamage, GetDir()))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else if(IsBowman())
	{
		CMsgInteract msg;
		IF_OK(msg.Create(INTERACT_SHOOT, GetID(), idTarget, GetPosX(), GetPosY(), nDamage))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else
	{
		CMsgInteract msg;
		IF_OK(msg.Create(INTERACT_ATTACK, GetID(), idTarget, GetPosX(), GetPosY(), nDamage))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
}

DWORD CMonster::GetDropMoneyAvg()
{
	DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
	DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
	return (dwMoneyMin+dwMoneyMax)/2;
}

bool CMonster::DropMoney(DWORD dwMoney, OBJID idOwner)
{
	if (dwMoney <= 0)
		return true;

	if (this->GetLev() >= 80 && dwMoney <= 10)
		return true;

#ifdef _DEBUG
	FILE* fp = fopen("money.ini", "a+");
	if (fp)
	{
		fprintf(fp, "monster:%03u money ,%06u\n", 
			this->GetID(), dwMoney);
	}
	fclose(fp);
#endif

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			if(pMapItem->CreateMoney(MapManager()->SpawnMapItemID(), GetMap(), pos, dwMoney, idOwner))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
				return true;
			}
			else
				pMapItem->ReleaseByOwner();
		}
	}

	return false;
}

bool CMonster::DropItem(OBJID idItemType, OBJID idOwner, int nMagic2, int nMagic3, int nUserLuck,bool bIsAllowDropUnident)
{
	if (idItemType == ID_NONE)
		return true;

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			bool bUnIdent = false,bSetIdentFlag=false;
			if(bIsAllowDropUnident)
			{
				int nSort = CItem::GetItemSort(idItemType);
				int nType = CItem::GetItemType(idItemType);
				if(nSort==IETMSORT_FINERY)
				{
					if(nType==ITEMTYPE_HELMET || nType ==ITEMTYPE_NECKLACE || nType ==ITEMTYPE_ARMOR 
						||nType ==ITEMTYPE_BANGLE || nType == ITEMTYPE_SHOES)
					{
						bSetIdentFlag=true;
					}		
				}
				else if(nSort == ITEMSORT_WEAPON1 )
				{
					bSetIdentFlag=true;
				}

				if (bSetIdentFlag)
				{
					int  nQuality = CItem::GetQuality(idItemType);
					int  nRate=0;
					
					if(nQuality==QUALITY_ZERO)
						nRate = 5;
					else if(nQuality==QUALITY_ONE)
						nRate = 30;
					else if(nQuality==QUALITY_TWO)
						nRate = 50;
					else if(nQuality==QUALITY_THREE)
						nRate = 70;
					else if(nQuality==QUALITY_FOUR)
						nRate = 80;

					if(::RandGet(100) < nRate)
					{
						bUnIdent = true;
					}				
				}

			}
			
			if(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, idItemType, idOwner, nMagic2, nMagic3, bUnIdent, nUserLuck))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
				return true;
			}
			else
				pMapItem->ReleaseByOwner();
		}
	}

#ifdef _DEBUG
		FILE* fp = fopen("item.ini", "a+");
		if (fp)
		{
			fprintf(fp, "monster: %u drop item: %u\n", 
					this->GetID(), idItemType);
		}
		fclose(fp);
#endif

	return false;
}

bool CMonster::DropEquipment (DWORD dwValue, OBJID idOwner, DWORD dwQuality )
{
	if (dwValue < 100)
		return this->DropMoney(dwValue, idOwner);
		
	ItemInfoStruct info;
	if (CItem::CreateItemInfo(info, dwValue, m_pType, dwQuality))
	{
#ifdef _DEBUG
		FILE* fp = fopen("equipment.ini", "a+");
		if (fp)
		{
			fprintf(fp, "monster:%03u type:%06u amount:%05u amount_limit:%05u Gem1:%03u Gem2:%03u, Value:%06u\n", 
					this->GetID(), info.idType, info.nAmount, info.nAmountLimit, info.nGem1, info.nGem2, dwValue);
		}
		fclose(fp);
#endif

		POINT	pos;
		pos.x	= GetPosX();
		pos.y	= GetPosY();
		if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
		{
			CMapItem* pMapItem = CMapItem::CreateNew();
			if(pMapItem)
			{
				info.id = ID_NONE;
				if(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, &info, idOwner))
				{
					MapManager()->QueryMapItemSet()->AddObj(pMapItem);
					return true;
				}
				else
				{
					pMapItem->ReleaseByOwner();
					return false;
				}
			}
		}

		return false;
	}

	return this->DropMoney(dwValue, idOwner);
}

bool CMonster::DropMedicine(OBJID idOwner)
{
	return true;
}

bool CMonster::ProcessAction(CUser* pUser, OBJID idAction, LPCTSTR pszAccept)
{
	if (idAction == ID_NONE)
		return false;

	try {
		const int _MAX_ACTIONPRC	=32;
		DWORD dwActionCount	=0;
		while (idAction != ID_NONE)
		{
			CActionData* pAction	= ActionSet()->GetObj(idAction);
			if (!pAction)
			{
				::LogSave("Error: game action %u not found.", idAction);
				break;
			}

			idAction = pAction->GetInt(ACTIONDATA_IDNEXTFAIL);

			int nActionType = pAction->GetInt(ACTIONDATA_TYPE);
			switch(nActionType)
			{
			case ACTION_RAND:
				{
					DWORD dwChance = 0, dwMax = 0;
					if (2 == sscanf(pAction->GetStr(ACTIONDATA_PARAM), "%u %u", &dwChance, &dwMax))
					{
						if (::RandGet(dwMax) < dwChance)
							idAction	= pAction->GetInt(ACTIONDATA_IDNEXT);
					}
					else
						LOGERROR("ACTION %u: 错误的参数数量", pAction->GetID());
				}
				break;

			case ACTION_RANDACTION:
				{
					OBJID idRndAction[8];
					if (8 == sscanf(pAction->GetStr(ACTIONDATA_PARAM), "%u %u %u %u %u %u %u %u", 
						&idRndAction[0], &idRndAction[1], &idRndAction[2], &idRndAction[3],
						&idRndAction[4], &idRndAction[5], &idRndAction[6], &idRndAction[7]))
					{
						idAction	= idRndAction[::RandGet(8)];
					}
					else
						LOGERROR("ACTION %u: 错误的参数数量", pAction->GetID());
				}
				break;

			case ACTION_MST_DROPITEM:
				{
					char szCmd[MAX_PARAMSIZE] = "";					
					if (1 != sscanf(pAction->GetStr(ACTIONDATA_PARAM), "%s", szCmd))
					{
						LOGERROR("ACTION %u: 错误的参数数量", pAction->GetID());
						break;
					}

					if (0 == stricmp(szCmd, "dropitem"))
					{
						DWORD dwData = 0;
						if (2 == sscanf(pAction->GetStr(ACTIONDATA_PARAM), "%s %u", szCmd, &dwData))
						{
							if (0 == stricmp(szCmd, "dropitem"))
							{
								OBJID idUser = ID_NONE;
								if (pUser)
									idUser = pUser->GetID();

								if (this->DropItem(dwData, idUser))
									idAction = pAction->GetInt(ACTIONDATA_IDNEXT);
							}
						}
						else
						{
							LOGERROR("ACTION %u: 错误的参数数量", pAction->GetID());
							break;
						}
					}
					else if (0 == stricmp(szCmd, "dropmoney"))
					{
						DWORD dwData=0, dwLowPercent=0;
						int rval = sscanf(pAction->GetStr(ACTIONDATA_PARAM), "%s %u %u", szCmd, &dwData, &dwLowPercent);
						if (rval == 2)
							dwLowPercent = 100;
						else if (rval == 3)
							dwLowPercent %= 100;
						else
						{
							LOGERROR("ACTION %u: 错误的参数数量", pAction->GetID());
							break;
						}
						
						DWORD dwMoneyDrop = dwData*(dwLowPercent+::RandGet(100-dwLowPercent))/100;
						if (dwMoneyDrop <= 0)
							return true;

						OBJID idUser = ID_NONE;
						if (pUser)
							idUser = pUser->GetID();

						if (this->DropMoney(dwMoneyDrop, idUser))
							idAction	= pAction->GetInt(ACTIONDATA_IDNEXT);
					}
				}
				break;

			default:
				break;
			}

			if (dwActionCount++ >= _MAX_ACTIONPRC)
			{
				::LogSave("Error: too many game action, last action:%u.", idAction);
				break;
			}
		}
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CUser::ProcessAction(%u)", idAction);
	}

	return true;
}

bool CMonster::IsAtkable(IRole* pTarget, bool bSendHint)
{
	if (!pTarget)
		return false;

	if (!this->IsAlive())
	{
		if (bSendHint)
			this->SendSysMsg(STR_DIE_FORGIVE);
		return false;
	}

	if (!pTarget->IsAlive())
	{
		return false;
	}

	if(GetID() == pTarget->GetID())
		return false;

	if(!pTarget->IsBeAtkable())
		return false;

	if (this->QueryOwnerUser() && this->QueryOwnerUser()->GetID() == pTarget->GetID())
		return false;

	if (!(this->GetMap() && pTarget->GetMap() && this->GetMap() == pTarget->GetMap()))
		return false;

	return true;
}

bool CMonster::IsBeAtkable()
{
	return !(QueryStatus(STATUS_LOCK));
}

bool CMonster::EnterMapGroup()
{
	CMapPtr pMap = this->GetMap();
	CHECKF(pMap);

	UpdateBroadcastSet();
	
	MapGroup(PID)->QueryIntraMsg()->SetNpcProcessID(GetID(), true);

	m_bDecRole	= IsGhostEudemon();
	pMap->EnterRoom(this->QueryMapThing(), !m_bDecRole);

	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionSoundEffect, GetType()))
			_UserManager(PID)->BroadcastMapMsg(pMap->GetID(), &msg);
	}

	return true;
}

bool CMonster::LeaveMapGroup()
{
	CMapPtr pMap = this->GetMap();
	CHECKF(pMap);

	MapGroup(PID)->QueryIntraMsg()->SetNpcProcessID(GetID(), false);

	bool bWithBlock = !m_bDecRole;
	
	SendLeaveFromBlock();
	ClrBroadcastSet();
	
	pMap->LeaveRoom(this->QueryMapThing(), bWithBlock);
	m_bDecRole	= true;
	return true;
}

LPCTSTR	CMonster::GetName()
{
	if (this->IsEudemon() && m_pEudemonItem)
		return m_pEudemonItem->GetStr(ITEMDATA_NAME);

	return m_pType->GetStr(NPCTYPEDATA_NAME);
}

DWORD CMonster::GetLife()
{
	int nMaxLife = this->GetMaxLife();
	if (this->IsEudemon() && m_pEudemonItem)
	{
		m_nCurrLife = m_pEudemonItem->GetInt(ITEMDATA_EUDEMON_LIFE);
		if (m_nCurrLife > nMaxLife)
		{
			m_nCurrLife = nMaxLife;
			m_pEudemonItem->SetInt(ITEMDATA_EUDEMON_LIFE, nMaxLife, true);
		}
		return m_nCurrLife;
	}
	if (m_nCurrLife > nMaxLife)
		m_nCurrLife = nMaxLife;

	return m_nCurrLife;
}

DWORD CMonster::GetMaxLife()
{
	int nLife = m_pType->GetInt(NPCTYPEDATA_LIFE);

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMaxLife = __max(1, m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_LIFE) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_LIFE)*100) / 10000);
		nLife = nMaxLife;
	}

	IStatus* pStatus = QueryStatus(STATUS_MAXLIFE);
	if (pStatus)
	{
		nLife	= ::CutTrail(0, AdjustData(nLife, pStatus->GetPower(), 100));
	}
	return nLife;
}

DWORD CMonster::GetMinAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMIN);

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMinAtk = m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_ATTACK_MIN_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_ATTACK_MIN)*100) / 10000;
		dwAtk	= nMinAtk;
	}

	return dwAtk;
}

DWORD CMonster::GetMaxAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMAX);

	dwAtk	= dwAtk;

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMaxAtk	= m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_ATTACK_MAX_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_ATTACK_MAX)*100) / 10000;
		dwAtk	= nMaxAtk;
	}

	return dwAtk;
}

DWORD CMonster::GetMgcMinAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMIN);

	dwAtk	= dwAtk;

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMinMgcAtk	= m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_MAGICATK_MIN_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_MGCATK_MIN)*100) / 10000;
		dwAtk	= nMinMgcAtk;
	}

	return dwAtk;
}

DWORD CMonster::GetMgcMaxAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMAX);

	dwAtk	= dwAtk;

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMaxMgcAtk	= m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_MAGICATK_MAX_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_MGCATK_MAX)*100) / 10000;
		dwAtk	= nMaxMgcAtk;
	}

	return dwAtk;
}

DWORD CMonster::GetDdg()
{
	DWORD dwDodge	= this->GetDodge();

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nDodge	= m_pEudemonItem->GetInt(ITEMDATA_DODGE) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) / 10000 + m_pEudemonItem->GetEudemonLevel() * m_pEudemonItem->GetAddition(ITEMADDITIONDATA_DODGE)/100;
		dwDodge	= nDodge;
	}

	return __max(0, dwDodge);
}

DWORD CMonster::GetDef()
{
	DWORD dwDef	= 0;

	dwDef	= dwDef + this->GetDefence();

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nDef = m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_DEFENSE_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_DEFENSE)*100) / 10000;
		dwDef	= nDef;
	}

	return dwDef; 
}

DWORD CMonster::GetDex()
{
	float fDex = 0.0f;

	fDex = fDex + this->GetDexterity();

	return __max(0, fDex*100.0f); 
}

DWORD CMonster::GetMagicDef()
{
	int nDef	= m_pType->GetInt(NPCTYPEDATA_MAGIC_DEF);

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nMgcDef = m_pEudemonItem->GetEudemonLevel() * (m_pEudemonItem->GetInt(ITEMDATA_MAGICDEF_) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) + m_pEudemonItem->GetAddition(ITEMADDITIONDATA_MAGICDEF)*100) / 10000;
		nDef	= nMgcDef;
	}

	nDef = __min(90, nDef);
	nDef = __max(0, nDef);

	return nDef;
}

DWORD CMonster::GetInterAtkRate()
{
	int nRate = GetIntervalAtkRate();

	if (this->IsEudemon() && m_pEudemonItem)
	{
		int nAtkSpeed = m_pEudemonItem->GetInt(ITEMDATA_ATKSPEED) * m_pEudemonItem->GetInt(ITEMDATA_GROWTH) / 10000;
		nRate	= ::CutTrail(0, AdjustData(nRate, nAtkSpeed));
	}

	IStatus* pStatus = QueryStatus(STATUS_ATKSPEED);
	if (pStatus)
		nRate	= ::CutTrail(0, AdjustData(nRate, pStatus->GetPower()));

	return nRate;
}

void CMonster::SetStatus(int nStatus, bool bSynchro)
{
	I64 i64OldEffect = m_i64Effect;
	switch (nStatus)
	{
	case	STATUS_ADJUST_DODGE:
		{
			m_i64Effect	|= STATUS_ADJUST_DODGE;
		}
		break;
	case	STATUS_ADJUST_XP:
		{
			m_i64Effect	|= STATUS_ADJUST_XP;
		}
		break;
	case	STATUS_ADJUST_DROPMONEY:
		{
			m_i64Effect	|= STATUS_ADJUST_DROPMONEY;
		}
		break;
	case	STATUS_NORMAL:
		{
			m_dwStatus	= nStatus;
			m_i64Effect	= KEEPEFFECT_NORMAL;
		}
		break;
	case	STATUS_DIE:
		{
			m_dwStatus	= nStatus;
			m_i64Effect	= KEEPEFFECT_DIE;
			ClearAllStatus();
		}
		break;
	case	STATUS_CRIME:
		{
			m_i64Effect	|= KEEPEFFECT_CRIME;
		}
		break;
	case	STATUS_SYNCRIME:
		{
			m_i64Effect	|= KEEPEFFECT_SYNCRIME;
		}
		break;
	case	STATUS_POISON:
		{
			m_i64Effect	|= KEEPEFFECT_POISON;
		}
		break;
	case	STATUS_DISAPPEARING:
		{
			m_i64Effect	|= KEEPEFFECT_DISAPPEARING;
		}
		break;
	case	STATUS_DEFENCE1:
		{
			m_i64Effect	&= ~(KEEPEFFECT_DEFENCE2 | KEEPEFFECT_DEFENCE3);
			m_i64Effect	|= KEEPEFFECT_DEFENCE1;
		}
		break;
	case	STATUS_DEFENCE2:
		{
			m_i64Effect	&= ~(KEEPEFFECT_DEFENCE1 | KEEPEFFECT_DEFENCE3);
			m_i64Effect	|= KEEPEFFECT_DEFENCE2;
		}
		break;
	case	STATUS_DEFENCE3:
		{
			m_i64Effect	&= ~(KEEPEFFECT_DEFENCE1 | KEEPEFFECT_DEFENCE2);
			m_i64Effect	|= KEEPEFFECT_DEFENCE3;
		}
		break;
	case	STATUS_FREEZE:
		{
			m_i64Effect |= KEEPEFFECT_FREEZE;
		}
		break;
	case	STATUS_SMOKE:
		{
			m_i64Effect |= KEEPEFFECT_SMOKE;
		}
		break;
	case	STATUS_DARKNESS:
		{
			m_i64Effect |= KEEPEFFECT_DARKNESS;
		}
		break;
	case	STATUS_PALSY:
		{
			m_i64Effect |= KEEPEFFECT_PALSY;
		}
		break;
	case	STATUS_ATTACK:
		{
			m_i64Effect	|= KEEPEFFECT_ATTACK;
		}
		break;
	case	STATUS_MAGICDEFENCE:
		{
			m_i64Effect	|= KEEPEFFECT_MAGICDEFENCE;
		}
		break;
	case	STATUS_REFLECT:
		{
			m_i64Effect	|= KEEPEFFECT_REFLECT;
		}
		break;
	case	STATUS_REFLECTMAGIC:
		{
			m_i64Effect	|= KEEPEFFECT_REFLECTMAGIC;
		}
		break;
	case	STATUS_MAGICDAMAGE:
		{
			m_i64Effect	|= KEEPEFFECT_MAGICDAMAGE;
		}
		break;
	case	STATUS_ATKSPEED:
		{
			m_i64Effect	|= KEEPEFFECT_ATKSPEED;
		}
		break;
	case	STATUS_SLOWDOWN1:
		{
			m_i64Effect |= KEEPEFFECT_SLOWDOWN1;
		}
		break;
	case	STATUS_SLOWDOWN2:
		{
			m_i64Effect |= KEEPEFFECT_SLOWDOWN2;
		}
		break;
	case	STATUS_MAXLIFE:
		{
			m_i64Effect |= KEEPEFFECT_MAXLIFE;
		}
		break;
	case	STATUS_HIDDEN:
		{
			m_i64Effect |= KEEPEFFECT_HIDDEN;
		}
		break;
	case	STATUS_ADD_EXP:
		{
			m_i64Effect	|= KEEPEFFECT_ADD_EXP;
		}
		break;
	case	STATUS_ADJUST_EXP:
		{
			m_i64Effect |= KEEPEFFECT_ADJUST_EXP;
		}
		break;
	case	STATUS_TEAMHEALTH:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_HEALTH;
		}
		break;
	case	STATUS_TEAMATTACK:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_ATTACK;
		}
		break;
	case	STATUS_TEAMDEFENCE:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_DEFENCE;
		}
		break;
	case	STATUS_TEAMSPEED:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_SPEED;
		}
		break;
	case	STATUS_TEAMEXP:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_EXP;
		}
		break;
	case	STATUS_TEAMSPIRIT:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_SPIRIT;
		}
		break;
	case	STATUS_TEAMCLEAN:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ALL;
			m_i64Effect	|= KEEPEFFECT_TEAM_CLEAN;
		}
		break;
	case	STATUS_HEAL:
		{
			m_i64Effect |= KEEPEFFECT_HEAL;
		}
		break;
	case	STATUS_FAINT:
		{
			m_i64Effect |= KEEPEFFECT_FAINT;
		}
		break;
	case	STATUS_TRUCULENCE:
		{
			m_i64Effect |= KEEPEFFECT_TRUCULENCE;
		}
		break;
	case	STATUS_DAMAGE:
		{
			m_i64Effect |= KEEPEFFECT_DAMAGE;
		}
		break;
	case	STATUS_ATKER_DAMAGE:
		{
			m_i64Effect |= KEEPEFFECT_ATKER_DAMAGE;
		}
		break;
	case	STATUS_CONFUSION:
		{
			m_i64Effect |= KEEPEFFECT_CONFUSION;
		}
		break;
	case	STATUS_FRENZY:
		{
			m_i64Effect |= KEEPEFFECT_FRENZY;
		}
		break;
	case	STATUS_EXTRA_POWER:
		{
			m_i64Effect |= KEEPEFFECT_EXTRA_POWER;
		}
		break;
	case	STATUS_SORB_REFLECT:
		{
			m_i64Effect |= KEEPEFFECT_SORB_REFLECT;

			m_tSorbReflect.Startup(SORB_REFLECT_SECS);
			m_nTotalDamage	= 0;
		}
		break;
	case	STATUS_FRENZY2:
		{
			m_i64Effect |= KEEPEFFECT_FRENZY2;
			m_nKillNum	= 0;
		}
		break;
	case	STATUS_LOCK:
		break;
	case	STATUS_SUPER_MATK:
		break;
	default:
		::LogSave("Invalid status: [%u]", nStatus);
	}

	if (STATUS_FREEZE == nStatus || STATUS_FAINT == nStatus)
	{
		this->ClrAttackTarget();
	}

	if(bSynchro && i64OldEffect != m_i64Effect)
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), _USERATTRIB_KEEPEFFECT, m_i64Effect))
		{
			if (STATUS_MAXLIFE == nStatus)
			{
				msg.Append(_USERATTRIB_MAXLIFE, this->GetMaxLife());
				msg.Append(_USERATTRIB_LIFE, this->GetLife());
			}
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
}

void CMonster::ClsStatus(int nStatus, bool bSynchro)
{
	I64 i64OldEffect = m_i64Effect;
	switch (nStatus)
	{
	case	STATUS_ADJUST_DODGE:
		{
			m_i64Effect	&= ~ STATUS_ADJUST_DODGE;
		}
		break;
	case	STATUS_ADJUST_XP:
		{
			m_i64Effect	&= ~ STATUS_ADJUST_XP;
		}
		break;
	case	STATUS_ADJUST_DROPMONEY:
		{
			m_i64Effect	&= ~ STATUS_ADJUST_DROPMONEY;
		}
		break;

	case	STATUS_NORMAL:
		{
			ASSERT(!"STATUS_NORMAL");
		}
		break;
	case	STATUS_DIE:
		{
			m_dwStatus	= nStatus;
			m_i64Effect	&= ~KEEPEFFECT_DIE;
		}
		break;
	case	STATUS_CRIME:
		{
			m_i64Effect	&= ~KEEPEFFECT_CRIME;
		}
		break;
	case	STATUS_SYNCRIME:
		{
			m_i64Effect	&= ~KEEPEFFECT_SYNCRIME;
		}
		break;
	case	STATUS_POISON:
		{
			m_i64Effect	&= ~KEEPEFFECT_POISON;
		}
		break;
	case	STATUS_DEFENCE1:
		{
			m_i64Effect	&= ~KEEPEFFECT_DEFENCE1;
		}
		break;
	case	STATUS_DEFENCE2:
		{
			m_i64Effect	&= ~KEEPEFFECT_DEFENCE2;
		}
		break;
	case	STATUS_DEFENCE3:
		{
			m_i64Effect	&= ~KEEPEFFECT_DEFENCE3;
		}
		break;
	case	STATUS_FREEZE:
		{
			m_i64Effect &= ~KEEPEFFECT_FREEZE;
		}
		break;
	case	STATUS_SMOKE:
		{
			m_i64Effect &= ~KEEPEFFECT_SMOKE;
		}
		break;
	case	STATUS_DARKNESS:
		{
			m_i64Effect &= ~KEEPEFFECT_DARKNESS;
		}
		break;
	case	STATUS_PALSY:
		{
			m_i64Effect &= ~KEEPEFFECT_PALSY;
		}
		break;
	case	STATUS_ATTACK:
		{
			m_i64Effect	&= ~KEEPEFFECT_ATTACK;
		}
		break;
	case	STATUS_MAGICDEFENCE:
		{
			m_i64Effect	&= ~KEEPEFFECT_MAGICDEFENCE;
		}
		break;
	case	STATUS_REFLECT:
		{
			m_i64Effect	&= ~KEEPEFFECT_REFLECT;
		}
		break;
	case	STATUS_REFLECTMAGIC:
		{
			m_i64Effect	&= ~KEEPEFFECT_REFLECTMAGIC;
		}
		break;
	case	STATUS_MAGICDAMAGE:
		{
			m_i64Effect	&= ~KEEPEFFECT_MAGICDAMAGE;
		}
		break;
	case	STATUS_ATKSPEED:
		{
			m_i64Effect	&= ~KEEPEFFECT_ATKSPEED;
		}
		break;
	case	STATUS_SLOWDOWN1:
		{
			m_i64Effect &= ~KEEPEFFECT_SLOWDOWN1;
		}
		break;
	case	STATUS_SLOWDOWN2:
		{
			m_i64Effect &= ~KEEPEFFECT_SLOWDOWN2;
		}
		break;
	case	STATUS_MAXLIFE:
		{
			m_i64Effect &= ~KEEPEFFECT_MAXLIFE;
		}
		break;
	case	STATUS_HIDDEN:
		{
			m_i64Effect &= ~KEEPEFFECT_HIDDEN;
		}
		break;
	case	STATUS_ADD_EXP:
		{
			m_i64Effect	&= ~KEEPEFFECT_ADD_EXP;
		}
		break;
	case	STATUS_ADJUST_EXP:
		{
			m_i64Effect &= ~KEEPEFFECT_ADJUST_EXP;
		}
		break;
	case	STATUS_TEAMHEALTH:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_HEALTH;
		}
		break;
	case	STATUS_TEAMATTACK:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_ATTACK;
		}
		break;
	case	STATUS_TEAMDEFENCE:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_DEFENCE;
		}
		break;
	case	STATUS_TEAMSPEED:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_SPEED;
		}
		break;
	case	STATUS_TEAMEXP:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_EXP;
		}
		break;
	case	STATUS_TEAMSPIRIT:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_SPIRIT;
		}
		break;
	case	STATUS_TEAMCLEAN:
		{
			m_i64Effect	&= ~KEEPEFFECT_TEAM_CLEAN;
		}
		break;
	case	STATUS_HEAL:
		{
			m_i64Effect &= ~KEEPEFFECT_HEAL;
		}
		break;
	case	STATUS_FAINT:
		{
			m_i64Effect &= ~KEEPEFFECT_FAINT;
		}
		break;
	case	STATUS_TRUCULENCE:
		{
			m_i64Effect &= ~KEEPEFFECT_TRUCULENCE;
		}
		break;
	case	STATUS_DAMAGE:
		{
			m_i64Effect &= ~KEEPEFFECT_DAMAGE;
		}
		break;
	case	STATUS_ATKER_DAMAGE:
		{
			m_i64Effect &= ~KEEPEFFECT_ATKER_DAMAGE;
		}
		break;
	case	STATUS_CONFUSION:
		{
			m_i64Effect &= ~KEEPEFFECT_CONFUSION;
		}
		break;
	case	STATUS_FRENZY:
		{
			m_i64Effect &= ~KEEPEFFECT_FRENZY;
		}
		break;
	case	STATUS_EXTRA_POWER:
		{
			m_i64Effect &= ~KEEPEFFECT_EXTRA_POWER;
		}
		break;
	case	STATUS_SORB_REFLECT:
		{
			m_i64Effect &= ~KEEPEFFECT_SORB_REFLECT;

			m_tSorbReflect.Clear();
			m_nTotalDamage	= 0;
		}
		break;
	case	STATUS_FRENZY2:
		{
			m_i64Effect &= ~KEEPEFFECT_FRENZY2;
			m_nKillNum	= 0;
		}
		break;
	case	STATUS_LOCK:
		break;
	case	STATUS_SUPER_MATK:
		break;
	default:
		::LogSave("Invalid status: [%u]", nStatus);
	}

	if(bSynchro && i64OldEffect != m_i64Effect)
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), _USERATTRIB_KEEPEFFECT, m_i64Effect))
		{
			if (STATUS_MAXLIFE == nStatus)
			{
				msg.Append(_USERATTRIB_MAXLIFE, this->GetMaxLife());
				msg.Append(_USERATTRIB_LIFE, this->GetLife());
			}
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
}

void CMonster::SaveInfo()
{
	if(m_pData)
	{
		m_pData->SetInt(PETDATA_LIFE, GetLife());
		m_pData->SetInt(PETDATA_RECORD_X, GetPosX());
		m_pData->SetInt(PETDATA_RECORD_Y, GetPosY());
		m_pData->Update();
	}
}

bool CMonster::IsAlive()
{
	if ((m_i64Effect & KEEPEFFECT_DIE) == KEEPEFFECT_DIE || this->GetLife() <= 0 || m_bLeaveMap)
		return false;

	return true;
}

int CMonster::AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg )
{
	CHECKF (pTarget);
	int nExp = nRawExp;

	IStatus* pMark = (!bNewbieBonusMsg && IsEudemon() && pTarget->IsMonster()) ? pTarget->QueryStatus(STATUS_AUREOLA) : NULL;
	if (pMark)
		nExp = ::CutTrail(0, AdjustDataEx(nExp, pMark->GetPower()));

	nExp = CBattleSystem::AdjustExp(nExp, this->GetLev(), pTarget->GetLev());

	IStatus* pStatus = this->QueryStatus(STATUS_TEAMEXP);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	pStatus = this->QueryStatus(STATUS_ADD_EXP);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	pStatus = this->QueryStatus(STATUS_ADJUST_EXP);
	if (pStatus)
		nExp = ::CutTrail(0, AdjustData(nExp, pStatus->GetPower()));

	return nExp;	
}

void CMonster::AwardBattleExp		(int nExp, bool bGemEffect , bool bIncludeOwner )
{
	if (IsEudemon() && m_pEudemonItem && m_pOwner)
	{
		if (GetLev() < m_pOwner->GetLev())
			m_pOwner->AwardEudemonExp(m_pEudemonItem->GetID(), nExp, bGemEffect);
		if (bIncludeOwner)
			m_pOwner->AwardBattleExp(nExp, bGemEffect);
	}
	else if(IsCallPet() && m_pOwner)
	{
		m_pOwner->AwardBattleExp(nExp, bGemEffect);
	}
}

bool CMonster::IsInsteadMagic()
{
	return m_pMagicType && m_pMagicType->GetInt(MAGICTYPEDATA_SORT) == MAGICSORT_INSTEAD;
}

OBJID CMonster::GetMasterID()
{
	if((IsCallPet() || IsEudemon()) && m_pOwner)
		return m_pOwner->GetID();
	return ID_NONE;
}

bool CMonster::IsImmunity(IRole* pRole)
{
	CHECKF(pRole);

	if((IsCallPet() || IsEudemon()) && m_pOwner)
		return m_pOwner->IsImmunity(pRole);

	const bool	ATK_IT = false;
	const bool	IMMUNITY = true;
	OBJID idRole = pRole->GetID();
	if(IsSceneID(idRole))
	{
		if(pRole->IsBeAtkable())
			return ATK_IT;
		else
			return IMMUNITY;
	}
	else if(IsNpcID(idRole))
	{
		if(IsEvil() && pRole->IsVirtuous() || IsVirtuous() && pRole->IsEvil())
			return ATK_IT;
		else
			return IMMUNITY;
	}
	else
	{
		if(IsEvil())
			return ATK_IT;
		else
			return IMMUNITY;
	}
}

int  CMonster::AdjustAttack		(int nAtk)
{
	int	nAddAtk = 0;

	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
		nAddAtk += ::CutTrail(0, MulDiv(this->GetDef(), pStatus->GetPower(), 100));

	pStatus = QueryStatus(STATUS_ATTACK);
	if(pStatus)
		nAddAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;

	 pStatus = QueryStatus(STATUS_SUPER_ATK);
	if(pStatus)
		nAddAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;
	return nAtk + nAddAtk;
}

int  CMonster::AdjustDefence		(int nDef)
{
	int	nAddDef = 0;

	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
		nAddDef += ::CutTrail(0, MulDiv(nDef, 100-__max(100, pStatus->GetPower()), 100)) - nDef;

	pStatus = QueryStatus(STATUS_DEFENCE3);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE2);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE1);
	if(pStatus)
		nAddDef = ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;

	pStatus = QueryStatus(STATUS_SUPER_DEF);
	if(pStatus)
		nAddDef = ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;

	return nDef + nAddDef;
}

int CMonster::AdjustMagicDef(int nDef)
{
	int nAddDef = 0;

	IStatus* pStatus = QueryStatus(STATUS_SUPER_MDEF);
	if(pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	pStatus = QueryStatus(STATUS_MAGICDEFENCE);
	if(pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	return nDef;
}
void CMonster::SetEudemonAddi(CItem*	pEudemon)
{
	ASSERT(pEudemon);

	if (IsEudemon())
	{
		m_pEudemonItem	= pEudemon;

		m_nCurrLife				= 0;
		if (!pEudemon->IsAliveEudemon())
			m_i64Effect	= KEEPEFFECT_DIE|KEEPEFFECT_GHOST;
	}
}

bool CMonster::DropTrap(TRAP_INFO &trapInfo, UINT ulLifePeriod)
{

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();

	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		trapInfo.idOwner = 0;
		trapInfo.usPosX = pos.x;
		trapInfo.usPosY = pos.y;
		trapInfo.idMap = this->GetMap()->GetID();
		
		CMapTrap*	pTarp = CMapTrap::CreateNew(m_idProcess, &trapInfo);		
		if(pTarp)
		{			
			RoleManager()->QuerySet()->AddObj(pTarp->QueryRole());
			pTarp->SetLifePeriod(ulLifePeriod);
			return true;
		}
	}

	return false;
}

int CMonster::GetNameType(int nAtkerLev, int nMonsterLev)
{
	int nDeltaLev = nAtkerLev - nMonsterLev;

	if (nDeltaLev >= 3)
		return NAME_GREEN;
	else if (nDeltaLev >= 0)
		return NAME_WHITE;
	else if (nDeltaLev >= -5)
		return NAME_RED;
	else
		return NAME_BLACK;
}

bool CMonster::KickBack()
{
	CMsgAction	msg;
	IF_OK (msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionKickBack, GetPosX(), GetPosY()))
		SendMsg(&msg);

	return true;
}

int CMonster::AdjustWeaponDamage(int nDamage)
{
	return MulDiv(nDamage, GetDefence2(), DEFAULT_DEFENCE2);
}

int CMonster::AdjustMagicDamage(int nDamage)
{
	IStatus* pStatus = QueryStatus(STATUS_MAGICDAMAGE);
	if(pStatus)
		nDamage = ::CutTrail(0, AdjustData(nDamage, pStatus->GetPower()));

	return nDamage;
}

int CMonster::AdjustFrenzy2Dmg(int nDamage)
{
	IStatus* pStatus = QueryStatus(STATUS_FRENZY2);
	if (pStatus)
	{
		const int	KILLNUM_PER_DMGPERCENT	= 10;
		int nAddPercent = m_nKillNum / KILLNUM_PER_DMGPERCENT;
		nDamage = ::MulDiv(nDamage, __min(200, 100+nAddPercent), 100);
	}

	return nDamage;
}

int	setAtkModePotential[EATK_MODE_LIMIT][MAX_DIVINE_ID] =
{
	{0,			0,			0,			0,			0,			0,			0,			0},
	{-5,		5,			2,			-5,			-5,			5,			-3,			-2},
	{-2,		-2,			5,			5,			5,			-2,			5,			5},
	{5,			-5,			-5,			-2,			2,			-5,			-3,			-2},
};

bool CMonster::ChgAtkMode(int nAtkMode)
{
	CHECKF (nAtkMode < EATK_MODE_LIMIT);
	CHECKF (IsEudemon());
	if (nAtkMode == m_nAtkMode)
		return true;

	OBJID idDivine = this->GetDivineID();
	CHECKF (idDivine>=MIN_DIVINE_ID && idDivine <=MAX_DIVINE_ID);
	--idDivine;

	int nAddPotential = -1*setAtkModePotential[m_nAtkMode][idDivine];
	nAddPotential += setAtkModePotential[nAtkMode][idDivine];

	m_nAtkMode = nAtkMode;
	AddAttrib(_USERATTRIB_POTENTIAL, nAddPotential, SYNCHRO_TRUE);

	return true;	
}