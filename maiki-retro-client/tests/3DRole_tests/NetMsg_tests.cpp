#define	_ALLOW_KEYWORD_MACROS
#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <deque>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#define	private		public
#define	protected	public
#include "AllMsg.h"
#include "MsgDataArray.h"
#include "MsgEudemonInfo.h"
#include "MsgItemInfoEx.h"
#include "MsgMagicIntone.h"
#include "MsgPetInfo.h"
#include "MsgWalkEx.h"
#undef	protected
#undef	private

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define	INFO(C)		C::MSG_Info
#define	SIZE(C, N, T)	static_assert(sizeof(INFO(C)) == (N), "")

SIZE(CMsgAction, 28, "");					SIZE(CMsgAllot, 8, "");
SIZE(CMsgAnnounceInfo, 32, "");			SIZE(CMsgAnnounceList, 48, "");
SIZE(CMsgAuction, 24, "");				SIZE(CMsgDataArray, 12, "");
SIZE(CMsgDice, 20, "");
SIZE(CMsgFlushExp, 12, "");				SIZE(CMsgFriend, 32, "");
SIZE(CMsgFriendInfo, 40, "");				SIZE(CMsgGemEmbed, 20, "");
SIZE(CMsgInteract, 28, "");				SIZE(CMsgItem, 20, "");
SIZE(CMsgItemAttrib, 20, "");				SIZE(CMsgItemInfo, 44, "");
SIZE(CMsgItemInfoEx, 52, "");				SIZE(CMsgMagicEffect, 28, "");
SIZE(CMsgMagicInfo, 16, "");				SIZE(CMsgMapInfo, 16, "");
SIZE(CMsgMapItem, 20, "");				SIZE(CMsgMessageBoard, 10, "");
SIZE(CMsgName, 12, "");					SIZE(CMsgNpc, 16, "");
SIZE(CMsgNpcInfo, 24, "");				SIZE(CMsgNpcInfoEX, 32, "");
SIZE(CMsgPackage, 68, "");				SIZE(CMsgPetInfo, 24, "");
SIZE(CMsgPlayer, 60, "");					SIZE(CMsgPlayerTask, 64, "");
SIZE(CMsgSchoolMember, 56, "");			SIZE(CMsgSyndicate, 20, "");
SIZE(CMsgSyndicateAttributeInfo, 48, "");
SIZE(CMsgSyndicateInfo, 56, "");
SIZE(CMsgSynMemberInfo, 52, "");			SIZE(CMsgTaskDialog, 16, "");
SIZE(CMsgTaskList, 48, "");				SIZE(CMsgTeam, 12, "");
SIZE(CMsgTeamMember, 148, "");			SIZE(CMsgTick, 16, "");
SIZE(CMsgTrade, 12, "");					SIZE(CMsgUserInfo, 76, "");
SIZE(CMsgWalk, 12, "");					SIZE(CMsgWalkEx, 16, "");
SIZE(CMsgWeaponSkill, 16, "");
static_assert(sizeof(MSG_WeatherInfo) == 20, "");
SIZE(CMsgLogin, 40, "");					SIZE(CMsgConnect, 28, "");
SIZE(CMsgRegister, 64, "");				SIZE(CMsgTalk, 20, "");
SIZE(CMsgAccount, 52, "");
SIZE(CMsgEudemonAttrib, 20, "");
SIZE(CMsgTime, 6, "");
SIZE(CMsgUserAttrib, 292, "");
SIZE(CMsgEudemonInfo, 44, "");	SIZE(CMsgMagicIntone, 28, "");

static_assert(offsetof(INFO(CMsgPlayer), szBuf) == 56 && offsetof(INFO(CMsgPlayer), ucMercenaryLevel) == 54, "");
static_assert(offsetof(INFO(CMsgMagicEffect), ucDir) == 16 && offsetof(INFO(CMsgMagicEffect), ucEffectNum) == 17 && offsetof(INFO(CMsgMagicEffect), setEffectRole) == 20, "");
static_assert(offsetof(INFO(CMsgNpc), dwData) == 8 && offsetof(INFO(CMsgNpc), usAction) == 12, "");
static_assert(offsetof(INFO(CMsgItem), usAction) == 12 && offsetof(INFO(CMsgItem), idTarget) == 16, "");
static_assert(offsetof(INFO(CMsgUserInfo), ucMercenaryLevel) == 64 && offsetof(INFO(CMsgUserInfo), usMaxEudemon) == 66 && offsetof(INFO(CMsgUserInfo), dwExploit) == 68 && offsetof(INFO(CMsgUserInfo), szBuf) == 72, "");
static_assert(offsetof(INFO(CMsgPackage), setItemInfo) == 16, "");
static_assert(offsetof(INFO(CMsgRegister), idAccount) == 52 && offsetof(INFO(CMsgRegister), unData) == 60 && offsetof(INFO(CMsgRegister), cFat) == 63, "");
static_assert(offsetof(INFO(CMsgTalk), dwTime) == 12 && offsetof(INFO(CMsgTalk), szBuf) == 16, "");
static_assert(offsetof(INFO(CMsgLogin), szAccount) == 8, "");
static_assert(offsetof(INFO(CMsgConnect), szInfo) == 12, "");
static_assert(offsetof(INFO(CMsgAccount), szServer) == 36, "");
static_assert(offsetof(INFO(CMsgEudemonAttrib), idEudemon) == 4 && offsetof(INFO(CMsgEudemonAttrib), setEudemonAttrib) == 12, "");

TEST_CLASS(NetMsg_tests)
{
public:
	TEST_METHOD(TheHeaderIsTheFirstFourBytes)
	{
		Assert::AreEqual(0, (int)offsetof(INFO(CMsgConnect), unMsgSize));
		Assert::AreEqual(2, (int)offsetof(INFO(CMsgConnect), unMsgType));
	}
};
