#include "CppUnitTest.h"
#include "define.h"
#include "protocol.h"
#include "AllMsg.h"
#include "Team.h"
#include <stddef.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define	LAYOUT_OF(C)	struct C##_Layout : public C { typedef MSG_Info Info; };

LAYOUT_OF(CMsgAction)
LAYOUT_OF(CMsgAiNpcInfo)
LAYOUT_OF(CMsgItem)
LAYOUT_OF(CMsgItemInfo)
LAYOUT_OF(CMsgLogin)
LAYOUT_OF(CMsgNpc)
LAYOUT_OF(CMsgPlayer)
LAYOUT_OF(CMsgSyndicate)
LAYOUT_OF(CMsgUserInfo)
LAYOUT_OF(CMsgWalk)
LAYOUT_OF(CMsgWalkEx)

static_assert(sizeof(CProtocolNpcMsgStruct) == 12 && offsetof(CProtocolNpcMsgStruct, idNpc) == 4 && offsetof(CProtocolNpcMsgStruct, pMsg) == 8, "");
static_assert(sizeof(CMsgAction_Layout::Info) == 24, "");
static_assert(sizeof(CMsgAiNpcInfo_Layout::Info) == 32, "");
static_assert(sizeof(CMsgItem_Layout::Info) == 12, "");
static_assert(sizeof(CMsgItemInfo_Layout::Info) == 40, "");
static_assert(sizeof(CMsgLogin_Layout::Info) == 32, "");
static_assert(sizeof(CMsgNpc_Layout::Info) == 12 && offsetof(CMsgNpc_Layout::Info, usAction) == 4 && offsetof(CMsgNpc_Layout::Info, dwData) == 8, "");
static_assert(sizeof(CMsgPlayer_Layout::Info) == 52 && offsetof(CMsgPlayer_Layout::Info, szBuf) == 50, "");
static_assert(sizeof(CMsgSyndicate_Layout::Info) == 8, "");
static_assert(sizeof(TeamMemberInfo) == 28, "");
static_assert(sizeof(CMsgUserInfo_Layout::Info) == 72, "");
static_assert(sizeof(CMsgWalk_Layout::Info) == 8, "");
static_assert(sizeof(CMsgWalkEx_Layout::Info) == 12, "");
static_assert(offsetof(CMsgAction_Layout::Info, usAction) == 20, "");
static_assert(offsetof(CMsgAiNpcInfo_Layout::Info, ucOwnerType) == 28, "");
static_assert(offsetof(CMsgItem_Layout::Info, usAction) == 8, "");
static_assert(offsetof(CMsgItemInfo_Layout::Info, szBuf) == 36, "");
static_assert(offsetof(CMsgLogin_Layout::Info, szPassword) == 16, "");
static_assert(offsetof(CMsgPlayer_Layout::Info, dwSynID_Rank) == 16 && offsetof(CMsgPlayer_Layout::Info, dwMountType) == 32, "");
static_assert(offsetof(CMsgSyndicate_Layout::Info, idTarget) == 4, "");
static_assert(offsetof(CMsgUserInfo_Layout::Info, dwExploit) == 64 && offsetof(CMsgUserInfo_Layout::Info, szBuf) == 68, "");
static_assert(offsetof(CMsgWalk_Layout::Info, ucMode) == 5, "");
static_assert(offsetof(CMsgWalkEx_Layout::Info, ucMode) == 9, "");
static_assert(offsetof(TeamMemberInfo, usHp) == 26, "");

TEST_CLASS(ProtocolTests)
{
public:
	TEST_METHOD(UniteThenSplit)
	{
		char	buf[64] = "";
		const char	body[] = "abcdefghij";
		int	nNet = UniteNpcPacket(buf, sizeof(buf), 1009, body, 10, 123456);
		Assert::AreEqual(18, nNet);
		OBJID	idPacket = 0, idNpc = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		Assert::AreEqual(18, SplitNpcPacket(buf, nNet, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(1009ul, idPacket);
		Assert::AreEqual(123456ul, idNpc);
		Assert::AreEqual(10, nMsgSize);
		Assert::IsTrue(pMsg == buf + 8);
		Assert::AreEqual(0, memcmp(pMsg, body, 10));
	}

	TEST_METHOD(SplitRefusesShortAndLarge)
	{
		char	buf[2048] = "";
		const char	body[16] = "";
		OBJID	idPacket = 0, idNpc = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		int	nNet = UniteNpcPacket(buf, sizeof(buf), 1, body, 16, 1);
		Assert::AreEqual(0, SplitNpcPacket(buf, nNet - 1, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(0, SplitNpcPacket(buf, 8, &idPacket, &pMsg, &nMsgSize, &idNpc));
		((CProtocolNpcMsgStruct*)buf)->nMsgSize = MAX_PACKETSIZE + 1;
		Assert::AreEqual(0, SplitNpcPacket(buf, sizeof(buf), &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(0, UniteNpcPacket(buf, 20, 1, body, 16, 1));
		int	nHead = UniteNpcPacket(buf, sizeof(buf), 2, body, 0, 7);
		Assert::AreEqual(8, nHead);
		Assert::AreEqual(0, SplitNpcPacket(buf, 8, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(8, SplitNpcPacket(buf, 9, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(0, nMsgSize);
	}
};

TEST_CLASS(DefineTests)
{
public:
	TEST_METHOD(GetDirByPosFollowsTheDeltas)
	{
		for(int dx = -1; dx <= 1; dx++)
		{
			for(int dy = -1; dy <= 1; dy++)
			{
				int	nDir = GetDirByPos(10, 10, 10 + dx * 3, 10 + dy * 5);
				if(dx == 0 && dy == 0)
				{
					Assert::AreEqual(MAX_DIRSIZE, nDir);
					continue;
				}
				Assert::AreEqual(dx, _DELTA_X[nDir]);
				Assert::AreEqual(dy, _DELTA_Y[nDir]);
			}
		}
	}
};
