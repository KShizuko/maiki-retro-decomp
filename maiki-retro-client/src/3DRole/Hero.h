#if !defined(AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_)
#define AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetworkDef.h" 
#include "Player.h"
#include "Pet.h"
#include "SchoolMember.h"
#include "Friend.h"
#include "Enemy.h"
#include "Item.h"
#include "AutoAllot.h"
#include "Trade.h"
#include "Package.h"
#include "Bank.h"
#include "XpCounterDown.h"
#include "WeaponSkill.h"
#include "TaskDialog.h"
#include "Team.h"
#include "Professional.h"
#include "Magic.h"
#include "MyTimer.h"
#include "ImageString.h"
#include "Booth.h"
#include "BoothManager.h"
#include "Bulletin.h"
#include "Dummy.h"
#include "DiceManager.h"
#include "Check.h"
#include "ItemPackage.h"
const int _MAGIC_DECDELAY_PER_LEVEL		= 100;		
const int _MAGIC_DELAY					= 600;

const int _MAX_FRIEND_AMOUNT	= 50;
const int _MAX_HEROITEM			= 40;
const int _MAX_HEROEGG			= 6;
const int _MAX_HEROPET			= 3;
const int _MAX_HEROSOUL         = 40;
const int _POWERCOST_JUMP		= 10;

enum{
	_ANNOUNCE_ISSUE = 0,
		_ANNOUNCE_CHECK,
			_ANNOUNCE_SLEF_CHECK,
				_ANNOUNCE_USER_INFO,
					_ANNOUNCE_CANCEL,
};

typedef struct {
	OBJID idAnnounce;
	char szTitle[32];
}ST_ANNOUNCE_TITLE;

enum{
	CHECK_BY_INDEX,
		CHECK_BY_ID,
			CHECK_BY_OWNER,
};

typedef deque<ST_ANNOUNCE_TITLE*> DEQUE_ANNOUNCE;

typedef struct {
	int				usType;
	OBJID			idAnnounce;
	OBJID			user_id;
	int				level;
	int				teacher_level;
	char			szBuf[1];
}ST_ANNOUNCE_INFO;

typedef struct {
	int				usType;
	OBJID			idAnnounce;
	OBJID			user_id;
	int				level;
	int				teacher_level;
	int				profession;
	string			szName;
	string			szTitle;
	string			szDesc;
}AnnounceInfo;

enum {
	_WANT_PK		= 0,
		_WANT_ITEM		= 1,
			_WANT_EUDEMON	= 2,
};

enum
{
	RELATION_TEACHER = 1,
		RELATION_STUDENT,
		  RELATION_STUDENTOFSTUDENT,
};

const int _MAX_PRIZE = 5;

enum {
		TASKLIST_NONE = 0,
		TASKLIST_UNACCEPTED,
		TASKLIST_ACCEPTED,
		TASKLIST_COMPLETED,
		TASKLIST_MYTASK,
};

typedef struct
{
	OBJID idTask;
	UCHAR ucReqLev;
	char szTitle[32];
}ST_TASK_TITLE;

typedef deque<ST_TASK_TITLE*> DEQUE_PLAYERTASK;

typedef struct 
{
	union {
		OBJID idItem;
		struct {
			OBJID idItemType;
			USHORT usDurability;
			UCHAR ucAddition;
			UCHAR ucDegree;
		};
	};
}ST_PLAYERTASK_ITEM;


typedef struct
{
	OBJID idTask;
	DWORD dwDurability;
	UCHAR ucAddition;
	UCHAR ucDegree;
	
	DWORD	dwMoney;
	UCHAR	ucType;
	UCHAR	ucRankReq;

	ST_PLAYERTASK_ITEM infoItem[_MAX_PRIZE];
	string strName;
	string strDesc;
	string strWant;
}TaskInfo;

enum {_NOT_AUTOALLOT = 0, _AUTOALLOT = 1};
enum {_DEL_PT = false, _DEL_OBJ = true};

enum {PKMODE_FREE=0, PKMODE_MONSTERONLY, PKMODE_TMEXCLUDE, PKMODE_ARRESTMENT, PKMODE_SYNDICATE};

enum {REJECT_FRIEND=0, REJECT_TRADE=1, REJECT_TEAM=2, REJECT_TEACHER =3 ,REJECT_STUDENT = 4};
enum {PACKAGE_BAG=0, PACKAGE_PET=1, PACKAGE_EGG=2, PACKAGE_SOUL=3};

#include <deque>
typedef deque<char*> DEQUE_STRING;

#include <string>
typedef struct 
{
	vector<string> m_setStr;
	int			   nHelpIndex;
	bool	       bActived;
}UserHelpTip;

typedef struct
{
	UCHAR   ucLevel;
	BOOL	bOnLine;
	DWORD   dwSynID;
	int		nProffer;
	UCHAR	ucRank;
	UCHAR	ucProfession;
	UCHAR	ucNobilityRank;
	SHORT	sPk;
	DWORD	dwLookFace;
	char	szName[_MAX_NAMESIZE];
	char	szRank[_MAX_NAMESIZE];
	char szMate[_MAX_NAMESIZE];
}SynMemberInfo;
typedef deque<SynMemberInfo*> DEQUE_SYNMEMBER;

typedef struct 
{
	OBJID		idSyn;						
	OBJID		idFealty;
	DWORD		dwSyndicateFund;
	DWORD		dwSyndicatePopulation;
	UCHAR		ucRank;
	UCHAR		ucSaint;
	char		szName[_MAX_NAMESIZE];
	char		szLeader[_MAX_NAMESIZE];
}SyndicateInfo;

class CHero : public CPlayer  
{
public:
	CHero();
	virtual ~CHero();

	void	Init	(void);
	void	Reset	(void);

public:
	void	Walk			(int nPosX, int nPosY);
	void	Run				(int nPosX, int nPosY);
	void	Jump			(int nPosX, int nPosY);
	void	Direction		(int nPosX, int nPosY);
	
	void	InTone			(DWORD dwMagicTYpe, CPlayer* pTarget=NULL);
	void	TeamFollow		();

	void	Emotion			(int nEmotionType, CPlayer* pTarget=NULL);
	void	Stop			(void);

	void	Poison			(CPlayer* pTarget, OBJID idItem);
	void	Dart			(CPlayer* pTarget, OBJID idItem);
	void	Steal			(CPlayer* pTarget);

	void	DeleteRole		(void);

	void	SetAlignPos(int nPosX, int nPosY);
	CMyPos	GetAlignPos(void)	{return m_posAlign;}

	DWORD	SetCommand		(CCommand* pCommand);
	BOOL	ProcessCommand	();

	OBJID	m_idAccount;

public:
	BOOL	ProcessChgMap	(void);

	void	Process(void* pInfo);
	void	Show	(void* pInfo);
	void	ShowXp	(void);

public:
	void	Talk			(CPlayer* pTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);
	void	Talk			(const char* pszTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);

private:
	DWORD	m_dwLastTalk;
	
public:
	void	Mine	(void);
	BOOL	IsMiner	(void);

public:
	void	ImproveItem(OBJID idItem, OBJID idTreasure);

	void	EmbedGem	(OBJID idItem, OBJID idGem, int nPos);
	void	TakeOutGem	(OBJID idItem, int nPos);

	BOOL	SplitItem	(OBJID idItem, int nAmount);
	BOOL	CombinItem	(OBJID idItemSource, OBJID idItemTarget);
	
public:
	void	AllotPoint(int nForce, int nSpeed, int nHealth, int nSoul);
	void	DoLevelUp();
	DWORD	GetNextLevelExp();

private:
	CMyPos	m_posAlign;
	DWORD	m_dwMoney;

	DWORD	m_dwAutoAllot;
	DWORD	m_dwKoXpAdd;

	DWORD	m_dwLifeForeCast;
	DWORD	m_dwLastLifeSync;
	OBJID	m_idTaskDialog;
	BOOL	m_bShowHpBar;
public:
	void	OpenHpBar(){m_bShowHpBar = true;}
	void	CloseHpBar(){m_bShowHpBar = false;}
	BOOL	IsShowLife(){return m_bShowHpBar;}
public:
	DWORD	GetKoXpAdd(){return m_dwKoXpAdd;}
	void	SetKoXpAdd(DWORD dwKoXpAdd){m_dwKoXpAdd = dwKoXpAdd;}
public:
	void	Attack			(CPlayer* pTarget, BOOL bForced=false);
	void	Shoot			(CPlayer* pTarget, OBJID idBullet, BOOL bForced=false);

	void	LockAttack		(CPlayer* pTarget, BOOL bForced=false, BOOL bMove = true);
	void	RushAttack		(CPlayer* pTarget, BOOL bForced=false);
	void	SkillAttack		(CPlayer* pTarget, OBJID idSkillType, BOOL bForced=false);	

	void	SetLifeForeCast	(DWORD dwLife){m_dwLifeForeCast = dwLife; m_dwLastLifeSync = ::TimeGet();}
	DWORD	GetLifeForeCast	(){return m_dwLifeForeCast;}
	void	ProcessLifeForeCast();
	void	SetData(DWORD dwDataType, DWORD dwData);

	BOOL	m_bFirstAtk;

public:
	enum {XPFULL_TIME = 60000,KILLAWARD_XPTIME = 0};

	void	BurstXp();
	void	ResetXpFullTime(DWORD dwFullTime);
	void	ProcessXp	(void);

	DWORD	m_dwXpFullTime;
	DWORD   m_dwXpStartTime;

	void	AddKoCount	();
	DWORD	m_dwKoCount;
	DWORD	m_dwKoScale;

public:
	void	ProcessReborn	(void);
	DWORD	m_timeDie, m_timeGhost;

public:
	bool    m_bCanSetHelpTips;
	bool	IsFlyHelpShow();
	void	ResetFlyHelp();
	void    ResetFlyHelpIndex(int nIndex){m_nResetIndex = nIndex;}
	int		GetHelpTipAmount(int nIndex);
	const char* GetHelpTipLineByIndex(int nIndex,int nLine);

	int		GetFlyHelpAmount();
	void	SetHelpTip(OBJID IdItemType=0,OBJID IdMagic	=0,int nMagicLevel=0,BOOL bLevelUp=false);
	void	ShowHelpTips(int posShowX, int posShowY, int nWidth = 420,DWORD dwColor = 0xffffff,DWORD dwBkColor = 0x1E000080);

	void	ActivedHelpTips(int nAmount);
	void	ClearHelpTip();

	void	SetTips();
	const char*	GetTipsByLine(int nLine);
	int		GetTipsAmount();
	
	void	ClearTips();
protected:
	int	  m_nLoopTime;
	bool  m_bShowFlyHelp;
	DWORD m_dwLoginTime;
	DWORD m_dwStayTime;
	DWORD m_dwStartTime;
	BOOL  m_bSetHelpTip;
	int	  m_nShowIndex;	
	int   m_nResetIndex;
	
	vector<UserHelpTip*> m_setHelpTip;
	vector<string> m_setTips;
	
	bool  CheckHelpTip(int nIndex);
	const char* GetFlyHelpByIndex(int nIndex);
private:
	DWORD	m_dwTimeSynWarReportLastFlash;
	vector<string> m_setSynKickDoc;
public:
	OBJID    IsSubSynLeader  ();
	OBJID    IsSubSubSynLeader();
	void	SetSynName(int naction,char* szName);
	void	MoveSynMember(char* szName,OBJID idTarget);
	void	QuerySynKickDoc();
	int		GetSynKickDocAmount();
	void	AddSynKickDoc(char* pszName);
	void	TakeInSynKickDoc(char* pszName);
	void	AgreeSynKickDoc(int nIndex,BOOL bAgree);
	const char*   GetSynKickDocByIndex(int nIndex);
	void	ClearSynKickDoc() {m_setSynKickDoc.clear();}
	void	JoinSynMember	(CPlayer* pTarget);
	void	AcceptSynMember	(CPlayer* pTarget);
	void	TitleSynMember	(CPlayer* pTarget, const char* pszTitle);
	void	KickoutSynMember(CPlayer* pTarget);
	void	KickoutSynMember(char* pszTargetName);
	void	QuitSyn			(void);
	void	SynContribute	(DWORD dwMoney);
	int		GetSynWarReportAmount ();
	char*	GetSynWarReportLine(int nIndex);
	void	ClearSynWarReport();
	void	AddSynWarReport(char* pszLine);
	void	ShowSynWarReport();
	void	SetSynLeader(int nAction,char* pszTargetName);
	void	UniteSubSyn(OBJID idSource, OBJID idTarget);
	void	UniteSyn(OBJID idSource, OBJID idTarget);
	void	QuerySynMember(char* pszName);
	void	AddAllySyn(OBJID idTarget);
	void	ClearAllySyn(char* pszName);
	void	AddAntagonizeSyn(char* pszName);
	void	ClearAntagonizeSyn(char* pszName);
private:
	DEQUE_STRING m_dequeSynWarReport;

public:
	void	Court			(CPlayer* pTarget);
	void	Marriage		(CPlayer* pTarget);
	void	Divorce			(CPlayer* pTarget);

public:
	IItemPackage*	QueryPackageBag(){return m_pPackageNormal;}
	IItemPackage*	QueryPackageEgg(){return m_pPackageEgg;}
	IItemPackage*	QueryPackageSoul(){return m_pPackageSoul;}
	IItemPackage*	QueryPackagePet(){return m_pPackagePet;}
	
	

	CItem*	GetItem			(OBJID id, BOOL bExcludeEquipment = true);
	BOOL	AddItem			(CItem* pItem);

	int     GetGhostGemAmount	(int nSoulType);
	int     GetPackageLimit (int nPackageType = PACKAGE_BAG);
	int		GetItemAmount	(int nPackageType = PACKAGE_BAG);
	CItem*	GetItemByIndex	(UINT uIndex, int nPackageType = PACKAGE_BAG);
	CItem*	SearchItem		(OBJID id);
	BOOL	IsPackageFull   (CItem* pItem);

	BOOL	DelItem			(OBJID id, BOOL bDelete=_DEL_PT);
	void	ClearItem		(void);

	BOOL	TryItem			(CItem* pItem);
	BOOL	TryItemTarget   (CItem* pItem, OBJID idTarget);
	void	UseItem			(OBJID id, OBJID idTarget=ID_NONE);
	void	RepairItem		(OBJID id);
	void	SellItem		(OBJID id);
	void	BuyItem			(OBJID idType);
	BOOL	DropItem		(OBJID id, int x, int y);
	void	PickUpItem		(OBJID id, int x, int y);

	DWORD	GetMoney(){return m_dwMoney;}
	void	SetMoney(DWORD dwMoney){m_dwMoney = dwMoney;}

	DWORD	GetCarryingCapacity();
	DWORD	GetItemTotalWeight();

private:
	IItemPackage*	m_pPackageNormal;
	IItemPackage*	m_pPackagePet;
	IItemPackage*	m_pPackageSoul;
	IItemPackage*	m_pPackageEgg;
	
public:	 
	CItem*	GetEquipment(int nPosition)	{ MYASSERT(nPosition-1>=0 && nPosition-1<_MAX_EQUIPMENT); return m_pEquipment[nPosition-1]; }
	void	SetEquipment(int nPosition, CItem* pItem);
	BOOL	CanEquip	(int nPosition, CItem* pItem) const;

	BOOL	EquipItem	(int nPosition, OBJID idItem);
	BOOL	UnequipItem	(int nPosition);

	CItem*	SearchEquipment	(OBJID idItem);

private:
	CItem*	m_pEquipment[_MAX_EQUIPMENT];

public: 
	DWORD	GetAdditionAtk();
	DWORD	GetAdditionDef();
	DWORD	GetAdditionMAtk();
	DWORD	GetAdditionMDef();
	DWORD	GetMaxAtk();
	DWORD	GetMinAtk();
	DWORD	GetMaxMagicAtk();
	DWORD	GetMinMagicAtk();

	DWORD	GetDef();
	DWORD	GetMagicDef();

	DWORD	GetDex();
	
	DWORD	GetMaxLife();
	DWORD	GetMaxMana();
	DWORD	GetMaxXP();

	void	SetAutoAllot(DWORD dwAutoAllot){m_dwAutoAllot = dwAutoAllot;}
	DWORD	GetAutoAllot(void) {return m_dwAutoAllot;}

	DWORD	m_dwNobility;
	DWORD   m_dwMetempsychosis;

	int		GetAtkRange	(void);

private:
	DEQUE_FRIEND		m_setFriend;
	OBJID				m_idFriendQuery;
	DWORD				m_dwFriendBeginQuery;
	BOOL				m_bFriendQueryBusy;
	BOOL				m_bFriendQueryReturn;
	OBJID				m_idFriendLastApply;
	char				m_szFriendLastApplyInfo[256];
	char				m_szFriendLastAcceptInfo[256];
	char				m_szNameFriendLastAccept[16];
public:
	BOOL	AddFriend		(CFriend* pFriend);
	BOOL	DelFriend		(OBJID id);
	void	QueryFriend	(OBJID id);
	void	ProcessFriend();
	void	QueryFriendReturn(){m_bFriendQueryReturn = true;}
	OBJID	GetCurrentQueryFriendID(){return m_idFriendQuery;}
	void ClearFriendList();

	BOOL MakeFriend		(OBJID id);
	BOOL BreakOffFriend	(OBJID id);

	int  GetFriendAmount();
	CFriend* GetFriend	(OBJID id);
	CFriend* GetFriendByIndex	(int nIndex);
	CFriend* GetFriendByName	(const char* pszName);
	void LeaveWords2Friend (OBJID idFriend, char* szWords);

	OBJID	GetIdFriendLastApply();
	void	SetIdFriendLastApply(OBJID id);
	const	char*	GetNameFriendLastApply(){return m_szNameFriendLastAccept;}
	void	SetNameFriendLastApply(char* pszName)
				{if(pszName && strlen(pszName) < _MAX_NAMESIZE) strcpy(m_szNameFriendLastAccept, pszName);}
	
	const   char*	GetFriendLastApplyInfo();
	void	SetFriendLastApplyInfo(const char* pszInfo);
	const	char*	GetFriendLastAcceptInfo();
	void	SetFriendLastAcceptInfo(const char* pszInfo);
	
private:
	DEQUE_ENEMY			m_setEnemy;
	OBJID				m_idEnemyQuery;
	DWORD				m_dwEnemyBeginQuery;
	BOOL				m_bEnemyQueryBusy;
	BOOL				m_bEnemyQueryReturn;
public:
	BOOL	AddEnemy		(CEnemy* pEnemy);
	BOOL	DelEnemy		(OBJID id, BOOL bSendMsg = true);
	void	QueryEnemy		(OBJID id);
	void	ProcessEnemy	();
	void	QueryEnemyReturn(){m_bEnemyQueryReturn = true;}
	OBJID	GetCurrentQueryEnemyID(){return m_idEnemyQuery;}
	void	ClearEnemyList();
	
	int			GetEnemyAmount();
	CEnemy*	GetEnemy(OBJID id);
	CEnemy*	GetEnemyByIndex	(int nIndex);
	CEnemy*	GetEnemyByName	(const char* pszName);

public:
	void	CloseTrade(BOOL	bSuc);
	void	OpenTrade(OBJID idPlayer);
	BOOL	IsTradeActive(); 

	DWORD	GetHeroTradeMoney();
	DWORD	GetPlayerTradeMoney();
	CItem*	GetHeroTradeItemByIndex(int nIndex);
	CItem*	GetPlayerTradeItemByIndex(int nIndex);
	int		GetHeroTradeItemAmount();
	int		GetPlayerTradeItemAmount();
	char*	GetPlayerTradeName();
	char*	GetApplyTradeName();

	void	SetPlayerTradeMoney(DWORD dwMoney);
	void	SetHeroTradeMoney(DWORD dwMoney);
	void	AddHeroTradeMoney(DWORD dwMoney);
	void	AddHeroTradeItem(CItem* pItem);
	void	AddPlayerTradeItem(CItem* pItem);
	void	TradePlayerAgree();
	void	AddApply(OBJID idPlayer);
	void	AddItemFalse(OBJID idItem);

	void	ApplyTrade(CPlayer* pPlayer);
	void	AcceptTrade();
	void	AgreeTrade();
	void	QuitTrade();

	void	AuctionBid(OBJID idNpc,OBJID idItem,int dwValue);
	void	AuctionAddItem(OBJID idNpc,OBJID idItem,int dwValue);
	void	AuctionItemInfo(OBJID idNpc, OBJID idItem);
	CItem*	GetAuctionItem();
	void	SetAuctionItemId(OBJID idItem) { m_AuctionItemId = idItem;}
	OBJID   GetAuctionItemId() {return m_AuctionItemId;} 
	void    SetAuctionItemMoney(int nMoney) {m_AuctionItemMoney = nMoney;}
	int     GetAuctionItemMoney() {return m_AuctionItemMoney;}
	void	SetAuctionOwnerName(char* szName) { strcpy(m_AuctionOwnerName,szName);}
	char*	GetAuctionOwnerName() {return m_AuctionOwnerName;}
	void	SetAuctionName(char* szName) { strcpy(m_AuctionName,szName);}
	char*   GetAuctionName() { return m_AuctionName;}	
	void	SetAuctionItem(CItem* pItem);
	void	DelAuctionItem();
private:
	CItem*  m_AuctionItem;
	OBJID   m_AuctionItemId;
	int		m_AuctionItemMoney;
	char    m_AuctionName[_MAX_NAMESIZE];
	char	m_AuctionOwnerName[_MAX_NAMESIZE];
public:
	void	OpenPackage(OBJID idPackage, int nType);
	void	ClosePackage();
	int		GetPackageItemAmount();
	CItem*	GetPackageItemByIndex(int nIndex);
	void	AddPackageItem(CItem* pItem);
	int		GetPackageMaxItemAmount();
	void	QueryPackage();
	void	CheckInItem(OBJID idItem);
	void	CheckOutItem(OBJID idItem);
	int		GetPackageType();
	void	ResetPackage();
	void	DelPackageItem(OBJID idItem);

public:
	void	DrawMoney		(DWORD dwMoney);
	void	SaveMoney		(DWORD dwMoney);
	DWORD	GetSavedMoney	();
	void	SetSavedMoney	(DWORD dwMoney);
	void	QueryMoney		();
	void	OpenBank		(OBJID idBank);
	void	CloseBank		();
	BOOL	DropMoney		(DWORD dwMoney, int x, int y);

public:
	void			DestroyTaskDialog();
	int				GetTaskDialogLineAmount();
	TaskDialogLine*	GetTaskDialogLineByIndex(int nIndex);
	void			AddTaskDialogLine(TaskDialogLine* pLine);
	void			AddTaskDialogLine(int nType, DWORD dwData, int nIndex, char* szStr, CMyPos posLine);
	void			AnswerTaskDialog(int nIndex, char* pszEdit);
	void			CreateTaskDialog();

	void			ActiveNpc(OBJID idNpc);
	void			ActiveAction(OBJID idAction, char* pszStr=NULL);
private:
	OBJID	m_idDialogPara;
	
public:
	void	SetLastDialogPara(OBJID idDialog){m_idDialogPara = idDialog;}
	OBJID	GetLastDialogPara(){return m_idDialogPara;}
public:
	virtual void	ReplaceStatus	(__int64 dwStatus);

private:
	CMyTimer		m_tmNameAlert;

private:		 
	int		m_nPkMode;

public:
	void	SetPkMode(int nPkMode, BOOL bSubmit = true);
	int	GetPkMode(){return m_nPkMode;}
private:
	BOOL	CanPk	(CPlayer* pTarget);

private:
	CProfessional		m_objProfessional;
	CTeam				m_objTeam;
	OBJID				m_dwFlashTeamMemberID;
	DWORD				m_dwLastQueryTeamLeader;
	DWORD				m_dwLastQueryTeam;

	CTrade				m_objTrade;
	CPackage			m_objPackage;
	CBank				m_objBank;
	CTaskDialog			m_objTaskDialog;
	DEQUE_WEAPONSKILL	m_setSingleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setDoubleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setOtherWeaponSkill;
	DWORD				m_setLevelExp[_MAX_LEVEL*2];

	VECTOR_MAGIC		m_setMagic;

	DWORD				m_dwMagicAttackBegin;
	DWORD				m_dwMagicAttackBusy;
	BOOL				m_bMagicAttackBusy;
private:
	void			DestroyWeaponSkill();
	CWeaponSkill*	GetWeaponSkillByType(DEQUE_WEAPONSKILL& setSkill, int nType);
	CWeaponSkill*	GetWeaponSkill(DEQUE_WEAPONSKILL& setSkill, int nIndex);
	void			AddNewWeaponSkill(DEQUE_WEAPONSKILL& setSkill, int nSkillType, DWORD dwLevel, DWORD dwExp);

	void			CreateLevelExp();
public:
	CWeaponSkill*	GetWeaponSkill(int nWeaponSkillClass, int nIndex);
	CWeaponSkill*	GetWeaponSkill(int nWeaponSkillType);
	int				GetWeaponSkillAmount(int nWeaponSkillClass);
	void			AddNewWeaponSkill(int nSkillType, DWORD dwLevel, DWORD dwExp);	

public:
	void			TeamCreate();
	void			TeamApplyJion(OBJID idTarget);
	void			TeamLeave();
	void			TeamAcceptInvite();
	void			SetTeamLeaderPos(CMyPos pos)	{ m_objTeam.m_posLeader = pos, m_dwLastQueryTeamLeader = ::TimeGet();}
	DWORD			GetTeamLeaderFlashTime()		{ return m_dwLastQueryTeamLeader;}
	CMyPos			GetTeamLeaderPos(void)			{ return m_objTeam.m_posLeader; }
	void			QueryTeamMemberPos(OBJID idTarget);
	OBJID			GetTeamMemberFlashID();
	void			SetTeamMoneyAccess(BOOL bAccess);
	void			SetTeamItemAccess(BOOL bAccess);
	void			SetTeamGemAccess(BOOL bAccess);
	BOOL			IsTeamClosed(){return m_objTeam.IsTeamClosed();}
		
	void			TeamInvite(OBJID idTarget);
	void			TeamKickOut(OBJID idTarget);
	void			TeamDismiss();
	void			TeamClose();
	void			TeamOpen();
	void			TeamAgreeApply();
	char*			GetTeamApplyerName();

	void			ClearTeamMember();
	void			SetTeamMemberHp(OBJID idMember, int nHp);
	void			SetTeamMemberMaxHp(OBJID idMember, int nMaxHp);
	int				GetTeamMemberAmount();
	TeamMemberInfo* GetTeamMemberInfo(int nIndex);
	TeamMemberInfo* GetTeamMemberInfoByID(OBJID idMember);
	BOOL			SetTeamLastApply(OBJID idPlayer);
	void			AddTeamMember(TeamMemberInfo* pInfo);
	void			DelTeamMember(OBJID id);
	void			CloseTeam();
	void			OpenTeam();
	BOOL			IsTeamMember(OBJID idPlayer);
	BOOL			IsTeamMember(char* pszPlayer);

	BOOL			IsTeamLeader();
	void			ShowTeam(CMyPos posShow);
	void			SetTeamMemberFace(OBJID idMember, int nFace);
	
public:
	char*			GetProfessionalName(DWORD dwIndex);

private:
	int			 m_nHeightCanJump;
	BOOL		 CanJump(CMyPos posTarGet);
	DWORD		 m_dwBeginUseTransformMagicTime;

	DWORD		 m_dwFlyBegin;
	DWORD		 m_dwFlyDuration;
	void		 ShowFly();

	DWORD		 m_dwTransformBegin;
	DWORD		 m_dwTransformDuration;
	BOOL		 m_bShowAbortTransformDialog;
	void		 ShowTransform();
		
public:
	void		 BeginFly(DWORD dwMagicType, DWORD dwLevel);
	BOOL		 IsTransform();
	void		 BeginTransForm(DWORD dwMagicType, DWORD dwLevel);
	void		 ProcessAbortTransformDialog();
	void		 AbortTransform();
public:
	void		DestroyMagicSet();
	void		AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp);
	void		StartMagicBusy(DWORD dwDuration);
	void		EndMagicBusy();
	void		ProcessMagicBusy();
	int			GetMagicAmount();
	int			GetTeamMagicAmount();
	CMagic*		GetTeamMagicByIndex(int nIndex);
	CMagic*		GetMagicByIndex(int nIndex);
	CMagic*		GetMagic(OBJID idType);

	BOOL		IsXpSkillEnable() {return m_bXpSkillEnable;}
	int			GetXpSkillAmount();
	CMagic*		GetXpSkillByIndex(int nIndex);

	int			GetKongfuAmount();
	CMagic*		GetKongfuByIndex(int nIndex);
	
	void		MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce=false);
	void		MagicAttack(OBJID idMagicType, CMyPos posTarget);
	DWORD		GetMagicDelay(){return _MAGIC_DELAY - _MAGIC_DECDELAY_PER_LEVEL*this->GetProfessionLevel();}
	void		AbortIntone();
	void		ProcessMagic();
private:
	BOOL        m_bXpSkillEnable;
	DWORD		m_dwLastBump;

private:
	OBJID		m_idLastSyndicateApply;
	OBJID		m_idLastSyndicate;
	char		m_szSyndicateAnnounce[_MAX_STRING];
	char		m_szSyndicateAnnounceTime[64];
	char		m_szActionMessageBox[_MAX_STRING];
	int			m_nSynListIndex;
	DEQUE_SYNMEMBER m_setSyndicateMember;
	SynMemberInfo m_objSynMemberInfo;
	
	SyndicateInfo m_QuerySynInfo;

	OBJID		m_idLastSynAlly;
	char		m_szLastSynAllyName[_MAX_STRING];

public:
	SynMemberInfo* GetReturnSynMemberInfo(){return &m_objSynMemberInfo;}

	void		QueryOtherSynicateInfo(char* szSynName);
	SyndicateInfo* GetReturnSyndicateInfo(){return &m_QuerySynInfo;}

	void		QuerySynicateInfo();
	void		SetSynListIndex(int nIndex){m_nSynListIndex = nIndex;}
	void		SetSyndicateRank(DWORD dwRank);
	void		SetLastSyndicateApplyID(OBJID idApply);
	void		SetLastSyndicateID(OBJID idSynDicate);
	OBJID		GetLastSyndicateID();
	OBJID		GetLastSyndicateApplyID()	{ return m_idLastSyndicateApply; }
	void		SendSyndicateAnnounce(char* pszStr);
	void		SyndicateApplyJoin(OBJID idTarget);
	void		SynDicateAcceptJoin();
	void		SyndicateApplyInvite(OBJID idTarget);
	void		SyndicateAcceptInvite();
	void		LeaveSyndicate();
	void		SetSyndicateAnnounce(char* pszWord);
	char*		GetSyndicateAnnounce();
	void		SetSyndicateAnnounceTime(DWORD dwTime);
	char*       GetSyndicateAnnounceTime();

	void		QuerySpecifSynMember(OBJID idSyn,int nIndex);
	
	void		RenameSynName(char* szNowName);
	void		QuerySynMemberList(int nIndex);
	int			GetSynMemberAmount();
	SynMemberInfo*	GetSynMemberByIndex(int nIndex);
	void		ClearSynMember();
	void		AddSynMember(char* pszMember);
	BOOL		IsAllEquipmentNonsuch();
	DWORD		GetBowShootRange();
	void		SetActionMessage(const char* pszStr);
	char*		GetActionMessage();
	
	void		SelectMedal(DWORD dwMedalSelect);
	void		SelectHonorTitle(DWORD dwSelectedTitle);

	OBJID		GetLastSynAlly(){return m_idLastSynAlly;}	
	void		SetLastSynAlly(OBJID idSyn){m_idLastSynAlly = idSyn;}

	const char*	GetLastSynAllyName(){return m_szLastSynAllyName;}
	void		SetLastSynAllyName(const char* pszName)
					{if(pszName && strlen(pszName) < _MAX_NAMESIZE) strcpy(m_szLastSynAllyName, pszName);}
public:
	void Relife();
	void Body2Ghost();
	void ReBorn();
	BOOL IsRebornEnable()	{ return (this->IsGhost() && (::TimeGet() - m_timeGhost) > 20000); }

public:
	CDummy  m_objDummy;
	CDummy  m_objPlayerDummy;

public:
	void CreateStatuty();
public:
	CBooth m_objBooth;
	CBoothManager m_objBoothManager;

public:
	CBulletin m_objBulletin;
	void LockBooth(CPlayer* pTarget);
	BOOL CanBooth(CPlayer* pTarget);

public:
	void ChangeFace(int nFace);
	
private:
	BOOL m_bMousePlayerFixed;
	BOOL n_bMousePlayerTerrain;
public:
	void ProcessMousePlayer();
	void FixMousePlayer();
	void CreateMousePlayer(int nLookType, BOOL bTerrain = false);
	void SetMousePlayerDir(int nDir);
	void PutMousePlayer();
	void DelMousePlayer();
public:
	void DelNpc(OBJID idNpc);

public:
	char m_szWanted[_MAX_NAMESIZE];
	char m_szPoliceWanted[_MAX_NAMESIZE];
public:
	DiceManager m_objDiceManager;
public:
	void ApplyLanding();

private:
	BOOL	m_bChargeUp;
	DWORD	m_dwTimeChargeUp; 
	DWORD	m_dwChargeUpTotalTime;

public:
	void BeginChangeUp(OBJID idMagicType, DWORD dwDelay);
	void StopChargeUp();
	void ShowChargeUp();
	void AbortChargeUp();

public:
	int		GetUserHelpInfoLineAmount();
	const char*	GetUserHelpInfoLineByIndex(int nIndex);

private:
	BOOL	m_bShowArrow;
public:
	CCheck  m_objCheck;
public:
	void	ShowArrow(int nOffset);
	
private:
	OBJID	m_idWhoAttackMe;
	OBJID	m_idMyTarget;
	DWORD   m_dwTimeWhoAttackMe;
	OBJID	m_idSpecialTarget;
	DWORD	m_dwTimeSpecialTarget;
	vector<OBJID>	m_setPetInfo;
public:
	void	SetIDWhoAttackMe(OBJID id){m_idWhoAttackMe = id;m_dwTimeWhoAttackMe = ::TimeGet();}
	void	SetIDMyTarget(OBJID id);
	OBJID	GetIDWhoAttackMe(){return m_idWhoAttackMe;}
	OBJID	GetIDMyTarget(){return m_idMyTarget;}
	void	SetSpecialTarget(OBJID idTarget);
	OBJID	GetSpecialTarget();
	void	ProcessSpecialTarget();
	DWORD	GetTimeWhoAttackme(){return m_dwTimeWhoAttackMe;}
	void	AddPet(OBJID idPet);
	void	DelPet(OBJID idPet);
	int		GetCallPetAmount() {return m_setPetInfo.size();}
	void	ClearPet();
	BOOL	CheckPet(OBJID idPet);
	CPet*   GetPetByID(OBJID idPet);
	CPet*	GetPetByItemID(OBJID idItem);
	CPet*   GetPetByIndex(int nIndex);
	BOOL	TryItem(OBJID idItem, int nPosition);
	DWORD	GetMonsterNameColor(int nMonsterLevel);
	void	IdentItem(OBJID idItem);
public:
	DWORD	GetSoul();
	DWORD	GetOriginalSoul();
	DWORD	GetAdditionalSoul();
	BOOL	IsMagicAttackBusy(){return m_bMagicAttackBusy || this->IsMagicLock();}
	
	void	Reject(int nType);
	
	void	SetTaskDialogID(OBJID idDialog){m_idTaskDialog = idDialog;}
	OBJID	GetTaskDialogID(){return m_idTaskDialog;}

private:
	DEQUE_ANNOUNCE m_setAnnounceList;
public:
	AnnounceInfo m_infoAnnounce;

	void	QueryMyTeacherBoard();
	void	QueryTeacherBoardList(int nIndex);
	void	QueryTeacherBoardInfo(OBJID idTBoard);

	void	UpTeacherBoard(char* pszTitle,char* pszInfo);
	void	CancelTeacherBoard(OBJID idAnnounce);
	void	RequestTeacherBoard(OBJID idUser);

	ST_ANNOUNCE_TITLE* GetAnnounceByIndex(int nIndex);
	int				   GetAnnounceAmount();
	void			   AddAnnounceList(OBJID idAnnounce,const char* szTitle);
	void			   ClearAnnounceList();
private:
	DEQUE_SCHOOLMEMBER m_setSchoolMember;
	vector<string>	m_setSecSchoolMember;
	BOOL	m_bQuerySchoolMember;
	OBJID	m_idLastTeacherApply;
	OBJID	m_idLastStudentApply;
	char	m_szLastTeacherApply[64];
	char	m_szLastStudentApply[64];
public:
	void	QuerySecSchoolMember(OBJID IdMember);
	int		GetSecSchoolMemberAmount();
	const char*	GetSecSchoolMemberByIndex(int nIndex);
	void	AddSecSchoolMember(char* strName);

	void	QuerySchoolMember();
	void    SetQuerySchoolMember(bool bFlag);
	BOOL	AddSchoolMember(CSchoolMember* pSchoolMember);	
	BOOL	DelSchoolMember(OBJID id);
	BOOL	UpdataSchoolMember(OBJID id,UCHAR ucStatus,char* pszName,UCHAR ucRelation,char* pszMate,UCHAR ucLevel,UCHAR ucProfession,USHORT usPkValue,UCHAR ucNobilityRank,DWORD dwSynID_Rank);
	BOOL	IsHaveTeacher();
	BOOL	IsHaveStudent();
	int		GetSchoolMemberAmount();
	CSchoolMember* GetSchoolMember(OBJID id);
	CSchoolMember* GetSchoolMemberByIndex	(int nIndex);
	CSchoolMember* GetSchoolMemberByName	(const char* pszName);

	void		ClearSchoolMemberList();

	BOOL	TeacherApply(OBJID idPlayer);
	BOOL	StudentApply(OBJID idPlayer);
	BOOL    DismissStudent(OBJID idPlayer);
	BOOL    LeaveTeacher();
	BOOL	AgreeTeacherApply();
	BOOL	AgreeStudentApply();

	void	SetLastTeacherApply(OBJID idPlayer);
	void	SetLastStudentApply(OBJID idPlayer);
	const	char*	GetLastTeacherApply();
	const	char*	GetLastStudentApply();
	
private:
	DEQUE_PLAYERTASK m_setPlayerTask;
public:
	TaskInfo	m_infoTask;
	int			m_PlayerTaskType;
	BOOL		m_bMagicLock;
public:
	void    ClearPlayerTaskList();
	void	SetPlayerTaskListType(USHORT usType) {m_PlayerTaskType=usType ; }
	void	AddPlayerTaskList(OBJID idTask, const char* szTitle , UCHAR ucReqLev );
	DWORD	GetPlayerTaskAmout();
	ST_TASK_TITLE*	GetPlayerTaskIndex(int nIndex);

	void	QueryPlayerTaskAcceptedList(OBJID idLast);
	void	QueryPlayerTaskUnacceptedList(OBJID idLast);
	void	QueryPlayerTaskCompletedList(OBJID idLast);
	void	QueryPlayerMyTaskList(OBJID idLast);
	void	QueryPlayerTaskDetial(OBJID idTask);
	
	void	AcceptPlayerTask(OBJID idTask);
	void	CompletePlayerTask(OBJID idTask);
	void	CompletePlayerTaskForItem(OBJID idTask,OBJID idItem);
	void	CancelPlayerTask(OBJID idTask);
	
	void	WantPk(const char* pszName, const char* pszTitle, const char* pszDesc,
					   DWORD dwMoney, UCHAR ucRankReq,OBJID idItem0, 
					   OBJID idItem1, OBJID idItem2, OBJID idItem3,
					   OBJID idItem4);
	void	WantItem(const char* pszName,  const char* pszTitle, const char* pszDesc, 
						UCHAR ucType,
						DWORD dwDurability, UCHAR ucAddition, UCHAR ucDegree,
						WORD dwMoney,UCHAR ucRankReq, OBJID idItem0, 
						OBJID idItem1, OBJID idItem2, OBJID idItem3,
						OBJID idItem4);

	void	UpLevelItem(OBJID idItem, OBJID idTreesure);
	void	ImproveQuality(OBJID idItem, OBJID idGem);
	void	ImproveSoulDegree(OBJID idItem, OBJID idGem);
	void	ImproveMagic(OBJID idItem, OBJID idGem);
	void	MagicLock(){m_bMagicLock = true;}
	void	UnMagicLock(){m_bMagicLock = false;}
	BOOL	IsMagicLock(){return m_bMagicLock;}
private:
	OBJID   m_idAttchPet;
	int		m_nMaxPetCall;
	
	DWORD   m_dwPetCallStartTime;
	DWORD   m_bPetCall;
public:
	void	SetMaxPetCall(int nMax) {m_nMaxPetCall = nMax;}
	int		GetMaxPetCall() {return m_nMaxPetCall;}
	void    SetAttachPetId( OBJID idPetItem) { m_idAttchPet = idPetItem;}	
	OBJID   GetAttachPetId( ) {return m_idAttchPet;}
	void    AttachEudemon(OBJID idPetItem);
	void    UnAttachEudemon(OBJID idPetItem);
	void	EvolveEudemon(OBJID idPetItem, int nMode);
	void	ReEvolveEudemon(OBJID idPetItem, int nMode);
	void	ReboneEudemon(OBJID idPetItem, OBJID idGem);
	void	EnhanceEudemon(OBJID idPetItem, OBJID idGem);
	void	CallEudenmon(OBJID idPetItem);
	void	KillEudenmon(OBJID idPetItem);
	void	RenameEudenmon(OBJID idPetItem,char* petName);
	
public:
	void	CollectRes(OBJID idRes);
private:
	typedef struct
	{
		int x, y, cx, cy;
		std::string strMusic;
	}RangeMusicInfo;
	typedef	struct 
	{
		std::vector<RangeMusicInfo> setRangeMusicInfo;
		std::string strBgMusic;
	}MusicInfo;
	MusicInfo m_setMusicInfo;
	std::string	m_strCurrentMusic;
	std::string	m_strCurrentMusicPlay;
	DWORD		m_dwLastChangeMusicTimer;
	int			m_nMusicVolume;
public:
	DWORD GetPetLevelExp(int nLev);
	void	LoadMusicInfo();
	void	ProcessMusic();
	void	SetMusicVolume(int nVolume);
public:
	int		m_nFastRunSetp;
public:
	int		m_nLastMagicDir;
	
public:
	char	m_szServerName[128];
	DWORD	m_dwServerPort;
	
private:
};

extern CHero	g_objHero;
const int Statuary1037[7][3] =
{
	{187, 191, 100},
	{184, 198, 100},
	{194, 188, 100},
	{185, 210, 100},
	{200, 210, 100},
	{206, 204, 100},
	{206, 189, 100}
};
const int Statuary1038[7][3] =
{
	{379, 384, 100},
	{373, 387, 100},
	{382, 378, 100},
	{380, 394, 100},
	{382, 399, 100},
	{389, 385, 100},
	{394, 387, 100}
};

#endif
