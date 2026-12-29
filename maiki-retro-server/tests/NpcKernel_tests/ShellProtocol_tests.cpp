#include "CppUnitTest.h"
#include <windows.h>
#include "..\..\src\NpcServer\typedef.h"
#include "..\..\src\NpcServer\protocol.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ShellProtocolTests)
{
public:
	TEST_METHOD(UniteThenSplit)
	{
		char	buf[64] = "";
		const char	body[] = "0123456789";
		int	nNet = UniteNpcPacket(buf, sizeof(buf), 1011, body, 10, 99);
		Assert::AreEqual(18, nNet);
		OBJID	idPacket = 0, idNpc = 0;
		char*	pMsg = NULL;
		int		nMsgSize = 0;
		Assert::AreEqual(18, SplitNpcPacket(buf, nNet, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual(1011ul, idPacket);
		Assert::AreEqual(99ul, idNpc);
		Assert::AreEqual(10, nMsgSize);
		Assert::AreEqual(0, SplitNpcPacket(buf, 8, &idPacket, &pMsg, &nMsgSize, &idNpc));
		((CProtocolNpcMsgStruct*)buf)->nMsgSize = MAX_PACKETSIZE + 1;
		Assert::AreEqual(0, SplitNpcPacket(buf, sizeof(buf), &idPacket, &pMsg, &nMsgSize, &idNpc));
	}
};