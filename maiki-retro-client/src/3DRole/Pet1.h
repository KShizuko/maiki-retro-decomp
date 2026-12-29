#ifndef _PET_H
#define _PET_H

#include "Player.h"
#include "Magic.h"
#include "3DRoleData.h"

class CPet	: public CPlayer
{
public:
	enum {_PET_IDLE, _PET_BEHAVIOR_READY, _PET_BEHAVIOR_FIND_HOST, _PET_ATTACK};
	enum 
	{	
			_PET_SE_STATUS_ASSISTANT	=	1,
			_PET_SE_ATTACK_ASSISTANT	=	2,
			_PET_SE_REVENGE				=	3,
			_PET_SE_GUARD				=	4,
			_PET_SE_WARLIKE				=	5,
			_PET_SE_JUSTICAL_A			=	6,
			_PET_SE_JUSTICAL_B			=	7,
			_PET_SE_JUSTICAL_C			=	8,
	};
	enum
	{
			_PET_ENV_ELUDE				=	1,
			_PET_ENV_FEARLESS			=	2,
	};
public:
	CPet();
	virtual ~CPet();

	void	Init	(void);
	void	Reset	(void);
	int		GetAtkRange	(void);
public:
	void	LockAttack		(CPlayer* pTarget);
	void	Walk			(int nPosX, int nPosY);
	void	Run				(int nPosX, int nPosY);
	void	Transfer		(int nPosX, int nPosY);
	void	Jump			(int nPosX, int nPosY);
	
	DWORD	SetCommand		(CCommand* pCommand);
	BOOL	ProcessCommand	();
	
	void	Process		(void* pInfo);
	void	ProcessAI	();
	
	BOOL	CanJump(CMyPos posTarGet);
	void	SetAIType(int nType);
public:
	static CPet*	CreateNewPet	(OBJID idPet, int nType,OBJID idItem);
	void	SetItemID (OBJID idItem) {m_idItem = idItem;}
	OBJID   GetItemID ( ) { return m_idItem;}
public:
	void   AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp);
	int	   GetMagicAmount();
	CMagic*   GetMagicByIndex(int nIndex);
	CMagic*   GetMagic(OBJID idMagicType);
private:
	OBJID   m_idItem;
	
	VECTOR_MAGIC		m_setMagic;	
	void   DestroyMagicSet();
private:
	int		m_nBehaviorType;
	BOOL	m_bFirstAtk;
	DWORD	m_dwIdleEnd;
	OBJID	m_idTarget;
	PetInfo m_AIInfo;
	
	OBJID	m_idHeroTarget;
	BOOL	m_bRevengeID;
public:
	void	SetHeroTarget(OBJID idTarger){m_idHeroTarget = idTarger;}
private:
	BOOL	SearchEnemy();
	void	SearchEnemy(int nMethod);

	void	SearchStatusAsistant();
	void	SearchAttackAsistant();
	void	SearchEnemyRevenge();
	void	SearchEnemyGuard();
	void	SearchEnemyWarlike();
	void	SearchEnemyJusticalA();
	void	SearchEnemyJusticalB();
	void	SearchEnemyJusticalC();

	void	AttackAI_1();
	void	AttackAI_2();
	void	AttackAI_3();
	void	AttackAI_4();
	void	AttackAI_5();

	BOOL	CheckEnemy(CPlayer* pPlayer,int nRange=12 , BOOL bHero = true);
	
	void	CheckTarget();
	BOOL	CheckTargetDie();
	BOOL	CheckTargetNotFound();
	BOOL	CheckTargetTooFar();
	BOOL	CheckTargetSpecialCommand();
	BOOL	CheckTargetElude();
	
	

	void	Idle(DWORD dwDelay);
private:
	void	ProcessAI_Idle();
	void	ProcessAI_Ready();
	void	ProcessAI_GenerateNewBehavior();
	void	ProcessAI_FindHost();
	void	ProcessAI_Attack();

};

#endif
