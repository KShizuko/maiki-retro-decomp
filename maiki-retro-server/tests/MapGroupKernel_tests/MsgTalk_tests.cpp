#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "define.h"
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MsgTalkTests)
{
public:
	TEST_METHOD(CreatePacksTheFourStrings)
	{
		CMsgTalk	msg;
		Assert::IsTrue(FALSE != msg.Create("Speaker", "Hearer", "Hello there", NULL, 0x00FF00, 2000, 0));
		Assert::AreEqual((OBJID)_MSG_TALK, msg.GetType());
		const int	nPacked = 1 + (1 + 7) + (1 + 6) + (1 + 0) + (1 + 11);
		Assert::AreEqual(16 - 1 + nPacked, msg.GetSize());

		const unsigned char*	pBody = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(0x00FF00ul, *(const DWORD*)pBody);
		Assert::AreEqual((unsigned short)2000, *(const unsigned short*)(pBody + 4));
		Assert::AreEqual((unsigned char)4, pBody[12]);
		Assert::AreEqual((unsigned char)7, pBody[13]);
		Assert::AreEqual(0, memcmp(pBody + 14, "Speaker", 7));
		Assert::AreEqual((unsigned char)6, pBody[21]);
		Assert::AreEqual((unsigned char)0, pBody[28]);
		Assert::AreEqual((unsigned char)11, pBody[29]);
		Assert::AreEqual(0, memcmp(pBody + 30, "Hello there", 11));
	}

	TEST_METHOD(CreateRefusesLongOrMissingNames)
	{
		CMsgTalk	msg;
		Assert::IsTrue(FALSE == msg.Create("SixteenCharsLong", "Hearer", "words", NULL, 0, 2000, 0));
		Assert::IsTrue(FALSE != msg.Create("FifteenCharLong", "Hearer", "words", NULL, 0, 2000, 0));
		Assert::IsTrue(FALSE == msg.Create("Speaker", "SixteenCharsLong", "words", NULL, 0, 2000, 0));
		Assert::IsTrue(FALSE == msg.Create("Speaker", "Hearer", "words", "SixteenCharsLong", 0, 2000, 0));
		Assert::IsTrue(FALSE == msg.Create(NULL, "Hearer", "words", NULL, 0, 2000, 0));
		Assert::IsTrue(FALSE == msg.Create("Speaker", "Hearer", NULL, NULL, 0, 2000, 0));
		char	szLong[_MAX_WORDSSIZE + 1];
		memset(szLong, 'a', sizeof(szLong) - 1);
		szLong[sizeof(szLong) - 1] = 0;
		Assert::IsTrue(FALSE == msg.Create("Speaker", "Hearer", szLong, NULL, 0, 2000, 0));
	}
};

TEST_CLASS(NetMsgTests)
{
public:
	TEST_METHOD(CreateClientMsgMakesTheMessageOfItsType)
	{
		CMsgTalk	src;
		Assert::IsTrue(FALSE != src.Create("Speaker", "Hearer", "Hello", NULL, 0, 2000, 0));
		CNetMsg*	pMsg = CNetMsg::CreateClientMsg(3, 17, _MSG_TALK, src.GetBuf(), src.GetSize(), 0);
		Assert::IsNotNull(pMsg);
		Assert::IsNotNull(dynamic_cast<CMsgTalk*>(pMsg));
		Assert::AreEqual((OBJID)_MSG_TALK, pMsg->GetType());
		Assert::AreEqual(src.GetSize(), pMsg->GetSize());
		Assert::AreEqual(0, memcmp(pMsg->GetBuf(), src.GetBuf(), src.GetSize()));
		delete pMsg;
	}

	TEST_METHOD(CreateClientMsgRefuses)
	{
		char	buf[_MAX_MSGSIZE + 1] = "";
		Assert::IsNull(CNetMsg::CreateClientMsg(3, 17, _MSG_NONE, buf, 8, 0));
		Assert::IsNull(CNetMsg::CreateClientMsg(3, 17, _MSG_TALK, NULL, 8, 0));
		Assert::IsNull(CNetMsg::CreateClientMsg(3, 17, _MSG_TALK, buf, _MAX_MSGSIZE + 1, 0));
		Assert::IsNull(CNetMsg::CreateClientMsg(3, 17, 999, buf, 8, 0));
		CNetMsg*	pMsg = CNetMsg::CreateClientMsg(3, 17, _MSG_TALK, buf, _MAX_MSGSIZE, 0);
		Assert::IsNotNull(pMsg);
		delete pMsg;
	}
};
