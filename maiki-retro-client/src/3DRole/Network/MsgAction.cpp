#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Pet.h"
#include "NDsound.h"

CMsgAction::CMsgAction()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAction::~CMsgAction()
{

}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp	=::TimeGet();

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;

	return true;
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY, DWORD dwTimeStamp )
{
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_ACTION;
	if (0 == dwTimeStamp)
		m_pInfo->dwTimeStamp	=::TimeGet();
	else
		m_pInfo->dwTimeStamp	=dwTimeStamp;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction;

	m_pInfo->usTargetPosX	=usTargetPosX;
	m_pInfo->usTargetPosY	=usTargetPosY;

	return true;
}

BOOL CMsgAction::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ACTION != this->GetType())
		return false;

	return true;
}

void CMsgAction::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgAction, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif

	if(m_pInfo->usAction == actionDisappear)
	{
		if(m_pInfo->dwData == 0)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
			if(pPlayer && !pPlayer->IsMyPet())
			{
				g_objGameMap.DelInteractiveObj(pPlayer);
				g_objPlayerSet.DelPlayer(pPlayer->GetID());
			}
			g_objGameMap.EndMapMagicItem(m_pInfo->idUser);
		}
		else
		{
			g_objGameMap.DelMapItem(m_pInfo->idUser);
		}
		return;
	}
	if (m_pInfo->usAction == actionChangeFace)
		g_objHero.SetTeamMemberFace(m_pInfo->idUser, m_pInfo->dwData);

	if (m_pInfo->usAction == actionTeamMemeberPos)
	{
		if (!g_objHero.IsTeamLeader())
		{
			CMyPos pos = { m_pInfo->unPosX, m_pInfo->unPosY };
			g_objHero.SetTeamLeaderPos(pos);
		}
	}
	if(m_pInfo->usAction == actionQueryTeamMember)
	{
		CMyPos posTeamMember;
		posTeamMember.x = m_pInfo->unPosX;
		posTeamMember.y = m_pInfo->unPosY;
		
		g_objGameMap.SetFriendPos(posTeamMember);
	}
	if(m_pInfo->usAction == actionEnterMap)
	{
		m_pInfo->idUser = g_objHero.GetID();
	}
	CPlayer* pPlayer	=g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if (!pPlayer)
	{
		switch(m_pInfo->usAction)
		{
		case actionJump:
		case actionMine:
		case actionChgDir:
		case actionEmotion:
			{
				CMyPos posHero = g_objHero.GetAlignPos();
				{
					CMsgAction msg;
					if (msg.Create(g_objHero.GetID(), posHero.x, posHero.y, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idUser))
						msg.Send();
				}

				if (strstr(g_objHero.GetName(), "PM"))
					g_objGameMsg.AddMsg("QueryPlayer: %u", m_pInfo->idUser);
			}
			break;

		case actionMapARGB:
			{
				g_objGameMap.SetARGB(m_pInfo->dwData);
			}
			break;

		default:
			break;
		}

		return;
	}

	switch(m_pInfo->usAction)
	{
	case actionPostCmd:
		::PostCmd(m_pInfo->dwData);
		break;

	case actionSynchro:
		{
			if (pPlayer->GetID() != g_objHero.GetID() && !pPlayer->IsMyPet())
			{
				pPlayer->ResetStepDir();

				CMyPos posPlayer;
				pPlayer->GetPos(posPlayer);

				if (posPlayer.x != m_pInfo->usTargetPosX
						|| posPlayer.y != m_pInfo->usTargetPosY)
				{					
					pPlayer->SetActionCmd(_ACTION_STANDBY);
					pPlayer->SetPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
			}
			else if(pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.ResetActionData();

				CMyPos posHero;
				g_objHero.GetPos(posHero);

				if (posHero.x != m_pInfo->usTargetPosX
						|| posHero.y != m_pInfo->usTargetPosY)
				{
					m_pInfo->usTargetPosX = posHero.x;
					m_pInfo->usTargetPosY = posHero.y;

					this->Send();
				}
			}
			else
			{
				CPet* pPet = (CPet*)pPlayer;
				if(pPet && pPet->IsMyPet())
				{				
#ifdef LW_DEBUG
					g_objGameMsg.AddMsg("PET POS TICK BACK!");
#endif
					return;
				}
				pPet->ResetActionData();
				
				CMyPos posHero;
				pPet->GetPos(posHero);
				
				if (posHero.x != m_pInfo->usTargetPosX
					|| posHero.y != m_pInfo->usTargetPosY)
				{
					m_pInfo->usTargetPosX = posHero.x;
					m_pInfo->usTargetPosY = posHero.y;
					
					this->Send();
				}
			}
		}
		break;

	case actionMine:
		{
			pPlayer->ResetStepDir();
			pPlayer->SetActionCmd(_ACTION_MINE);

			int nChance = m_pInfo->dwData/30;
			if (::RandGet(5) < nChance)
			{
				int nPosX, nPosY;
				pPlayer->GetPos(nPosX, nPosY);

				const int _DELTA_X[8]={0,-1,-1,-1,0,1,1,1};
				const int _DELTA_Y[8]={1,1,0,-1,-1,-1,0,1};

				nPosX += _DELTA_X[pPlayer->GetDir()];
				nPosY += _DELTA_Y[pPlayer->GetDir()];

				CMyPos posWorld;
				g_objGameMap.Cell2World(nPosX, nPosY, posWorld.x, posWorld.y);
				g_objGameMap.Add3DMapEffect(posWorld, "Mine");
			}
		}
		break;

	case actionChgDir:
		{
			pPlayer->SetDir(m_pInfo->unDir);
		}
		break;

	case actionEmotion:
		{
			if(m_pInfo->dwData == 180)
				return;
			struct {
				WORD	wEmotion;
				BYTE	btProf;
				BYTE	btFlagAllNosuch;
			} infoEmotion;

			memcpy(&infoEmotion, &m_pInfo->dwData, sizeof(DWORD));

			if (g_objHero.GetID() != m_pInfo->idUser)
			{
				CCommand cmdDemo;
				cmdDemo.iType		=_COMMAND_EMOTION;
				cmdDemo.iStatus		=_CMDSTATUS_BEGIN;
				cmdDemo.nData		=infoEmotion.wEmotion;
				cmdDemo.idTarget	=ID_NONE;
				cmdDemo.nDir		=m_pInfo->unDir;
				pPlayer->SetCommand(&cmdDemo);
			}
			
			if (infoEmotion.btProf)
				pPlayer->AddProfessionalCoolposEffect(infoEmotion.btProf/10, infoEmotion.btFlagAllNosuch);
		}
		break;

	case actionPosition:
		{
		}
		break;
		
	case actionRun:
	case actionWalk:
		{
		}
		break;

	case actionJump:
		{
			if (g_objHero.GetID() == m_pInfo->idUser)
			{
				g_objHero.SetAlignPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
			else if(pPlayer->IsMyPet())
			{
				CPet* pPet = (CPet*)pPlayer;
			}
			else
			{
				pPlayer->ResetStepDir();
				pPlayer->SetPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
		}
		break;

	case actionEnterMap:
		{
			extern unsigned int	g_uStatus;
			g_uStatus	=_STATUS_NORMAL;

			{
				MYASSERT (g_objGameMap.Create(m_pInfo->dwData));

				int nPosX	=m_pInfo->unPosX;
				int nPosY	=m_pInfo->unPosY;

				g_objHero.SetPos(nPosX, nPosY);
				g_objHero.SetAlignPos(nPosX, nPosY);

				g_objHero.SetDir(m_pInfo->unDir);

				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;
				
				g_objHero.SetCommand(&cmd);
				CMsgAction msg;
				MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetItemSet));
				msg.Send();
			}
		}
		break;

	case actionFlyMap:
		{
			MYASSERT (m_pInfo->idUser == g_objHero.GetID());

			{
				extern UINT	g_uStatus;
				g_uStatus = _STATUS_WAITING;

				MYASSERT (g_objGameMap.Create(m_pInfo->dwData));

				g_objHero.SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
				g_objHero.SetDir(m_pInfo->unDir);
				int nAmount = g_objPlayerSet.GetPlayerAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
					if(pPlayer && pPlayer->IsMyPet() && !pPlayer->IsDead())
					{
						pPlayer->ResetActionData();
						pPlayer->ResetStepDir();
						pPlayer->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
						CPet* pPet = (CPet*)pPlayer;
					}
				}
				g_objHero.ResetActionData();

				CMyPos posWorld;
				g_objHero.GetWorldPos(posWorld);

				posWorld.x	-=_SCR_WIDTH/2;
				posWorld.y	-=_SCR_HEIGHT/2;

				g_objGameMap.SetViewPos(posWorld);

				CCommand cmd;
				cmd.iType	=_COMMAND_STANDBY;
				cmd.iStatus	=_CMDSTATUS_BEGIN;
				
				g_objHero.SetCommand(&cmd);

				g_uStatus = _STATUS_NORMAL;
			}
		}
		break;

	case actionLeaveMap:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
			if (pPlayer)
			{
				if (pPlayer->IsNpc() && pPlayer->IsDead())
				{
					CMyPos posWorld;
					pPlayer->GetWorldPos(posWorld);

					g_objGameMap.Add3DMapEffect(posWorld, "BodyDisapear");
				}

				BOOL bDelObj	=true;
				g_objPlayerSet.DelPlayer(m_pInfo->idUser, bDelObj);
			}
		}
		break;

	case actionGetItemSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetGoodFriend));
			msg.Send();
			PostCmd(CMD_SETPKMODE);
		}
		break;

	case actionGetGoodFriend:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetWeaponSkillSet));
			msg.Send();

		}
		break;
	
	case actionGetWeaponSkillSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetMagicSet));
			msg.Send();
		}
		break;

	case actionGetMagicSet:
		{
			CMsgAction msg;
			MYASSERT (msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetSynAttr));
			msg.Send();

			g_objHero.SetPhysicalForce(100);
			::PostCmd(CMD_PPCHANGE);
		}
		break;
	case actionGetSynAttr:
		{
			g_objHero.SetQuerySchoolMember(false);
			g_objHero.QuerySchoolMember();
		}
		break;
	case actionQuerySchoolMember:
		{
			g_objHero.SetQuerySchoolMember(true);
		}
		break;
	case actionChgMap:
		{
		}
		break;

	case actionChgWeather:
		break;

	case actionEquip:
		{
			pPlayer->SetRWeapon(m_pInfo->dwData);
		}
		break;

	case actionUnequip:
		{
			pPlayer->SetRWeapon(ID_NONE);
		}
		break;
	case actionUplev:
		{
			if (pPlayer->IsMyPet()) 
			{
				char szMsg[128] = "";
				sprintf(szMsg, g_objGameDataSet.GetStr(100178), pPlayer->GetName() );
				g_objGameMsg.AddMsg(szMsg);
			}
			pPlayer->DoLevelUp();
		}
		break;
	case actionSetPkMode:
		{
			g_objHero.SetPkMode(m_pInfo->iData, false);
		}
		break;
	case actionChangeFace:
		{
			pPlayer->SetFace(m_pInfo->dwData);
			if (g_objHero.GetID() == m_pInfo->idUser)
				::PostCmd(CMD_FLASH_HERO_FACE);
		}
		break;
	case actionAbortMagic:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				g_objHero.EndMagicBusy();
				g_objHero.StopChargeUp();
			}
		}
		break;
	case actionCreateBooth:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_objBoothManager.Open(m_pInfo->idTarget);
		}
		break;
	case actionResumeBooth:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
				g_objHero.m_objBoothManager.Open(m_pInfo->idTarget);
		}
		break;
	case actionCombineSubSyn:
		{
			g_objHero.UniteSyn(m_pInfo->idUser, m_pInfo->idTarget);
		}
		break;
	case actionGetMoney:
		{
			if(pPlayer)
				pPlayer->AddMoneyEffect(m_pInfo->dwData);
		}
		break;
	case actionKickBack:
		{
			if(pPlayer->GetID() == g_objHero.GetID())
			{
				CMyPos posCell;
				g_objHero.GetPos(posCell);
				posCell.x = m_pInfo->unPosX;
				posCell.y = m_pInfo->unPosY;
				g_objHero.ResetActionData();
				g_objHero.ResetStepDir();
				g_objHero.SetPos(posCell);
				g_objHero.SetAlignPos(posCell.x, posCell.y);
				CMsgAction msg;
				if(msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, posCell.x, posCell.y))
					msg.Send();
			}
			if(pPlayer->IsMyPet())
			{
				CMyPos posCell;
				pPlayer->GetPos(posCell);
				posCell.x = m_pInfo->unPosX;
				posCell.y = m_pInfo->unPosY;
				pPlayer->ResetActionData();
				pPlayer->ResetStepDir();
				pPlayer->SetPos(posCell);
				CPet* pPet = (CPet*)pPlayer;
				CMsgAction msg;
				if(msg.Create(pPlayer->GetID(), 0, 0, pPlayer->GetDir(), actionSynchro, posCell.x, posCell.y))
					msg.Send();
			}
		}
		break;
	case actionOpenDialog:
		{
			switch(m_pInfo->dwData)
			{
				case 1:
					{
						::PostCmd(CMD_ACTION_OPENSHOP);
					}
					break;
				case 3:
					{
						::PostCmd(CMD_ACTION_OPENDEPOT);
					}
					break;
				case 4:
					{
						::PostCmd(CMD_ACTION_OPENEMBED);
					}
					break;
				case 5:	
					{
						::PostCmd(CMD_ACTION_PLAYERTASKUP);
					}
					break;
				case 6:	
					{
						::PostCmd(CMD_ACTION_UNACCEPTEDTASKLIST);
					}
					break;
				case 7:
					{
						::PostCmd(CMD_ACTION_ACCEPTEDTASKLIST);
					}
					break;
				case 8:
					{
						::PostCmd(CMD_ACTION_MYTASKLIST);
					}
					break;
				case 10:
					{
						::PostCmd(CMD_ACTION_OPENUPANNOUNCE);
					}
					break;
				case 11:
					{
						::PostCmd(CMD_ACTION_OPENANNOUNCELIST);
					}
					break;
				case 12:
					{
						::PostCmd(CMD_ACTION_OPENMYANNOUNCE);
					}
					break;
				case 13:
					{
						::PostCmd(CMD_ACTION_OPENMONSTERHATCH);						
					}
					break;
				case 14:
					{
						::PostCmd(CMD_ACTION_OPENMONSTERALIVE);						
					}
					break;
				case 15:
					{
						::PostCmd(CMD_ACTION_OPENMONSTERIMPROVE);						
					}
					break;
				case 16:
					{
						::PostCmd(CMD_ACTION_OPENMONSTERDEPOT);						
					}
					break;
				case 17:
					{
						::PostCmd(CMD_ACTION_OPENNPCFACE);
					}
					break;
				case 18:
					{
						::PostCmd(CMD_ACTION_OPENBOOTH);
					}
					break;
				case 19:
					{
						::PostCmd(CMD_ACTION_OPENBOOTHFLAG);
					}
					break;
				case 20:
					{
						::PostCmd(CMD_ACTION_OPENDICECFM);
					}
					break;
				case 21:
					{
						::PostCmd(CMD_ACTION_OPENADDAUCTION);
					}
					break;
				case 22:
					{
						::PostCmd(CMD_ACTION_OPENAUCTIONBID);
					}
					break;
				case 23:
					{
						::PostCmd(CMD_ACTION_OPENIMPROVE);
					}
					break;
				case 24:
					{
						::PostCmd(CMD_ACTION_OPENIMPROVESOUL);						
					}
					break;
				case 25:
					{
						::PostCmd(CMD_ACTION_OPENIMPROVELEVEL);												
					}
					break;
				case 26:
					{
						::PostCmd(CMD_ACTION_OPENIMPROVEGEM);												
					}
					break;
				case 27:
					{
						::PostCmd(CMD_ACTION_OPENAUCPACKAGE);
					}
					break;
				case 28:
					{
						::PostCmd(CMD_ACTION_IDENTBOX);												
					}
					break;
				case 29:
					{
						::PostCmd(CMD_ACTION_EVOMONSTERG);
					}
					break;
				case 30:
					{
						::PostCmd(CMD_ACTION_EVOMONSTERS);
					}
					break;
				case 31:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER1);
					}
					break;
				case 32:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER2);
					}
					break;
				case 33:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER3);
					}
					break;
				case 34:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER4);
					}
					break;
				case 35:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER5);
					}
					break;
				case 36:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER6);
					}
					break;
				case 37:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER7);
					}
					break;
				case 38:
					{
						::PostCmd(CMD_ACTION_EVOMONSTER8);
					}
					break;
			}
		}
		break;
	case actionAgreeStudentApply:
		break;
	case actionAgreeTeacherApply:
		break;
	case actionStudentApply:
		{
			g_objHero.SetLastStudentApply(m_pInfo->idUser);
		}
		break;
	case actionTeacherApply:
		{
			g_objHero.SetLastTeacherApply(m_pInfo->idUser);
		}
		break;
	case actionDismissStudent:
		break;
	case actionLeaveTeacher:
		break;
	case actionLockUser:
		{
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.MagicLock();
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
			pPlayer->ResetStepDir();
			pPlayer->ResetActionData();
			CMyPos posCell = {m_pInfo->unPosX, m_pInfo->unPosY};
			CMyPos posWorld;
			g_objGameMap.Cell2World(posCell.x, posCell.y,posWorld.x, posWorld.y);
			pPlayer->SetDir(m_pInfo->unDir);
			pPlayer->SetPos(posCell);
			pPlayer->SetWorldPos(posWorld);
		}
		break;
	case actionUnLockUser:
		{
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.UnMagicLock();
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
		}
		break;
	case actionSoundEffect:
		{
			EffectIndex* pIndex = g_obj3DRoleData.GetEffectIndexInfo(m_pInfo->dwData);
			if(pIndex)
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
				if(pPlayer)
				{
					pPlayer->m_objEffect.Add((char*)pIndex->strEffect.c_str(),false,0,pPlayer->GetLook());
					pPlayer->Disappear(pIndex->dwData);
				}
				CMyPos posWorld;
				g_objGameMap.Cell2World(m_pInfo->unPosX, m_pInfo->unPosY, posWorld.x, posWorld.y);
				::DXPlaySound((char*)pIndex->strWave.c_str(), posWorld.x, posWorld.y, 1000);
				
			}
		}
		break;
	case actionMagicTrack:
		{
			if(m_pInfo->idUser == g_objHero.GetID())
			{
				g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			}
			pPlayer->ResetStepDir();
			
			CMyPos posWorld, posCell;
			pPlayer->GetActionEndPos(posWorld.x, posWorld.y);
			pPlayer->SetWorldPos(posWorld);
			g_objGameMap.World2Cell(posWorld.x, posWorld.y, posCell.x, posCell.y);
			pPlayer->SetPos(posCell);

			pPlayer->ResetActionData();
			pPlayer->SetDir(m_pInfo->unDir);
			CCommand cmd;
			cmd.iType	= _COMMAND_INTONE;
			cmd.iStatus	= _CMDSTATUS_BEGIN;
			cmd.nDir	= m_pInfo->unDir;
			cmd.bData	= false;
			cmd.bAddUp  = true;
			cmd.dwData  = 2;
			cmd.posTarget.x = m_pInfo->unPosX;
			cmd.posTarget.y = m_pInfo->unPosY;
			TrackInfo* pInfo = g_obj3DRoleData.GetTrackInfo(m_pInfo->dwData);
			if(pInfo)
			{
				cmd.nTargetZ = pInfo->nHeight;
				cmd.nData = pInfo->nAction;
				strcpy(cmd.szString0, pInfo->strEffect.c_str());
				strcpy(cmd.szString1, pInfo->strWave.c_str());
				cmd.nFrameInterval = pInfo->nFrameInterval;
				cmd.nFrameStart = pInfo->nStartFrame;
				cmd.nFrameEnd = pInfo->nEndFrame;
			}
			else
			{
				cmd.nData = _ACTION_STANDBY;
			}
			CCommand* pCmd = new CCommand;
			memcpy(pCmd, &cmd, sizeof(CCommand));
			pPlayer->m_setCmd.push_back(pCmd);
		}
		break;
	case actionBurstXp:
		g_objHero.ReplaceStatus(USERSTATUS_XPFULL);
		break;
	case actionChangeToRandomPos:
		if (m_pInfo->idUser == g_objHero.GetID())
		{
			g_objHero.SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
			g_objHero.SetAlignPos(m_pInfo->unPosX, m_pInfo->unPosY);
			int nAmount = g_objPlayerSet.GetPlayerAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
				if(pPlayer && pPlayer->IsMyPet())
				{
					pPlayer->ResetActionData();
					pPlayer->ResetStepDir();
					pPlayer->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
				}
			}
			g_objHero.ResetActionData();
		}
		else
		{
			int nAmount = g_objPlayerSet.GetPlayerAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
				if(pPlayer && pPlayer->GetID() == m_pInfo->idUser)
				{
					pPlayer->ResetActionData();
					pPlayer->ResetStepDir();
					pPlayer->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
				}
			}
		}				
		break;
		case actionDisappear:
		{

		}
		break;
	}
}