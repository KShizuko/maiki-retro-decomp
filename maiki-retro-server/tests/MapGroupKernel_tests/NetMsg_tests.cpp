#define	_ALLOW_KEYWORD_MACROS
#include "CppUnitTest.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <windows.h>
#include <stddef.h>
#include "define.h"
#define	private		public
#define	protected	public
#include "AllMsg.h"
#undef	protected
#undef	private

#define	BODY(C)		C::MSG_Info

static_assert(sizeof(BODY(CMsgTalk)) == 16, "");
static_assert(sizeof(BODY(CMsgMessageBoard)) == 6, "");
static_assert(sizeof(BODY(CMsgAction)) == 24, "");
static_assert(sizeof(BODY(CMsgUserInfo)) == 72, "");
static_assert(sizeof(BODY(CMsgPlayer)) == 56, "");
static_assert(sizeof(BODY(CMsgTick)) == 12, "");
static_assert(sizeof(BODY(CMsgItemInfo)) == 40, "");
static_assert(sizeof(BODY(CMsgItem)) == 16, "");
static_assert(sizeof(BODY(CMsgFriend)) == 28, "");
static_assert(sizeof(BODY(CMsgInteract)) == 24, "");
static_assert(sizeof(BODY(CMsgUserAttrib)) == 16, "");
static_assert(sizeof(BODY(CMsgName)) == 8, "");
static_assert(sizeof(BODY(CMsgMonsterInfo)) == 32, "");
static_assert(sizeof(BODY(CMsgWalk)) == 8, "");
static_assert(sizeof(BODY(CMsgWalkEx)) == 12, "");
static_assert(sizeof(BODY(CMsgMapItem)) == 16, "");
static_assert(sizeof(BODY(CMsgTrade)) == 8, "");
static_assert(sizeof(BODY(CMsgBattleSystem)) == 24, "");
static_assert(sizeof(BODY(CMsgNpc)) == 12, "");
static_assert(sizeof(BODY(CMsgNpcInfo)) == 20, "");
static_assert(sizeof(BODY(CMsgPackage)) == 64, "");
static_assert(sizeof(BODY(CMsgDialog)) == 12, "");
static_assert(sizeof(BODY(CMsgAllot)) == 4, "");
static_assert(sizeof(BODY(CMsgTeam)) == 8, "");
static_assert(sizeof(BODY(CMsgTeamMember)) == 144, "");
static_assert(sizeof(BODY(CMsgMagicInfo)) == 12, "");
static_assert(sizeof(BODY(CMsgFlushExp)) == 8, "");
static_assert(sizeof(BODY(CMsgWeaponSkill)) == 12, "");
static_assert(sizeof(BODY(CMsgMagicEffect)) == 24, "");
static_assert(sizeof(BODY(CMsgSynAttrInfo)) == 44, "");
static_assert(sizeof(BODY(CMsgSyndicate)) == 16, "");
static_assert(sizeof(BODY(CMsgFriendInfo)) == 36, "");
static_assert(sizeof(BODY(CMsgWeather)) == 16, "");
static_assert(sizeof(BODY(CMsgGemEmbed)) == 16, "");
static_assert(sizeof(BODY(CMsgItemInfoEx)) == 48, "");
static_assert(sizeof(BODY(CMsgNpcInfoEx)) == 28, "");
static_assert(sizeof(BODY(CMsgMapInfo)) == 12, "");
static_assert(sizeof(BODY(CMsgSynMemberInfo)) == 48, "");
static_assert(sizeof(BODY(CMsgBODice)) == 16, "");
static_assert(sizeof(BODY(CMsgCallPetInfo)) == 20, "");
static_assert(sizeof(BODY(CMsgDataArray)) == 8, "");
static_assert(sizeof(BODY(CMsgSynInfo)) == 52, "");
static_assert(sizeof(BODY(CMsgEudemonAttrib)) == 20, "");
static_assert(sizeof(BODY(CMsgSchoolMember)) == 52, "");
static_assert(sizeof(BODY(CMsgPlayerTask)) == 60, "");
static_assert(sizeof(BODY(CMsgTaskList)) == 44, "");
static_assert(sizeof(BODY(CMsgAnnounceList)) == 44, "");
static_assert(sizeof(BODY(CMsgAnnounceInfo)) == 28, "");
static_assert(sizeof(BODY(CMsgAuction)) == 20, "");
static_assert(sizeof(BODY(CMsgItemAttrib)) == 16, "");

static_assert(sizeof(EffectRoleStruct) == 8, "");
static_assert(sizeof(MsgPackageItemInfo) == 52, "");
static_assert(sizeof(ST_EUDEMON_ATTRIB) == 8, "");
static_assert(sizeof(TeamMemberInfo) == 28, "");

static_assert(offsetof(BODY(CMsgTalk), dwTime) == 8 && offsetof(BODY(CMsgTalk), szBuf) == 12, "");
static_assert(offsetof(BODY(CMsgMessageBoard), ucAction) == 4 && offsetof(BODY(CMsgMessageBoard), szBuf) == 5, "");
static_assert(offsetof(BODY(CMsgAction), usAction) == 20, "");
static_assert(offsetof(BODY(CMsgUserInfo), ucMercenaryRank) == 60 && offsetof(BODY(CMsgUserInfo), usMaxEudemon) == 62 && offsetof(BODY(CMsgUserInfo), dwExploit) == 64 && offsetof(BODY(CMsgUserInfo), szBuf) == 68, "");
static_assert(offsetof(BODY(CMsgPlayer), dwSynID_Rank) == 16 && offsetof(BODY(CMsgPlayer), dwMountType) == 32 && offsetof(BODY(CMsgPlayer), ucMercenaryRank) == 50 && offsetof(BODY(CMsgPlayer), szBuf) == 52, "");
static_assert(offsetof(BODY(CMsgItemInfo), szBuf) == 36, "");
static_assert(offsetof(BODY(CMsgItem), usAction) == 8 && offsetof(BODY(CMsgItem), idTarget) == 12, "");
static_assert(offsetof(BODY(CMsgFriend), szName) == 12, "");
static_assert(offsetof(BODY(CMsgInteract), unType) == 16 && offsetof(BODY(CMsgInteract), dwData) == 20, "");
static_assert(offsetof(BODY(CMsgUserAttrib), setUserAttrib) == 8, "");
static_assert(offsetof(BODY(CMsgName), ucType) == 4 && offsetof(BODY(CMsgName), szBuf) == 5, "");
static_assert(offsetof(BODY(CMsgMapItem), nAction) == 12 && offsetof(BODY(CMsgMapItem), szBuf) == 13, "");
static_assert(offsetof(BODY(CMsgNpc), dwData) == 4 && offsetof(BODY(CMsgNpc), usAction) == 8, "");
static_assert(offsetof(BODY(CMsgPackage), usSize) == 8 && offsetof(BODY(CMsgPackage), idItem) == 8 && offsetof(BODY(CMsgPackage), setItemInfo) == 12, "");
static_assert(offsetof(BODY(CMsgDialog), idxTask) == 6 && offsetof(BODY(CMsgDialog), ucAction) == 7 && offsetof(BODY(CMsgDialog), szBuf) == 8, "");
static_assert(offsetof(BODY(CMsgTeamMember), setMember) == 4, "");
static_assert(offsetof(BODY(CMsgMagicEffect), ucDir) == 12 && offsetof(BODY(CMsgMagicEffect), ucEffectNum) == 13 && offsetof(BODY(CMsgMagicEffect), setEffectRole) == 16, "");
static_assert(offsetof(BODY(CMsgSynAttrInfo), szLeader) == 25, "");
static_assert(offsetof(BODY(CMsgSynMemberInfo), szName) == 16 && offsetof(BODY(CMsgSynMemberInfo), szMate) == 32, "");
static_assert(offsetof(BODY(CMsgEudemonAttrib), usAction) == 0 && offsetof(BODY(CMsgEudemonAttrib), idEudemon) == 4 && offsetof(BODY(CMsgEudemonAttrib), setEudemonAttrib) == 12, "");
static_assert(offsetof(BODY(CMsgPlayerTask), infoItem) == 16 && offsetof(BODY(CMsgPlayerTask), szBuf) == 56, "");
static_assert(offsetof(BODY(CMsgWeather), dwColor) == 12, "");
static_assert(offsetof(TeamMemberInfo, usHp) == 26, "");
