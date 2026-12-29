#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "define.h"
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MsgConnectTests)
{
public:
	TEST_METHOD(CreateFillsTheBody)
	{
		CMsgConnect	msg;
		char	szInfo[] = "zh_cn";
		Assert::IsTrue(FALSE != msg.Create(1000123, 0xCAFE, szInfo));
		Assert::AreEqual((OBJID)_MSG_CONNECT, msg.GetType());
		Assert::AreEqual(24, msg.GetSize());
		const char*	pBody = msg.GetBuf();
		Assert::AreEqual(1000123ul, *(const DWORD*)pBody);
		Assert::AreEqual(0xCAFEul, *(const DWORD*)(pBody + 4));
		Assert::AreEqual(0, strcmp(pBody + 8, "zh_cn"));
	}

	TEST_METHOD(CreateRefusesALongText)
	{
		CMsgConnect	msg;
		char	szLong[] = "SixteenCharsLong";
		char	szFits[] = "FifteenCharLong";
		Assert::IsTrue(FALSE == msg.Create(1, 2, szLong));
		Assert::IsTrue(FALSE == msg.Create(1, 2, NULL));
		Assert::IsTrue(FALSE != msg.Create(1, 2, szFits));
	}

	TEST_METHOD(ReadTakesOnlyItsType)
	{
		CMsgConnect	src;
		char	szInfo[] = "x";
		Assert::IsTrue(FALSE != src.Create(7, 8, szInfo));
		char	buf[24];
		memcpy(buf, src.GetBuf(), sizeof(buf));
		CMsgConnect	msg;
		Assert::IsTrue(FALSE == msg.Create(buf, sizeof(buf)));
		Assert::IsTrue(FALSE != src.Create(buf, sizeof(buf)));
		Assert::AreEqual(7ul, *(const DWORD*)src.GetBuf());
	}
};
