#include "CppUnitTest.h"
#include "AllHeads.h"
#include <stddef.h>
#include "MsgAccount.h"
#include "MsgConnect.h"
#include "MsgLogin.h"
#include "MsgFee.h"
#include "MsgQueryFee.h"
#include "MsgBarAccount.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define	BODY(C)		C::MSG_Info

static_assert(FD_SETSIZE == 600, "");

static_assert(sizeof(BODY(CMsgAccount)) == 52 && offsetof(BODY(CMsgAccount), szAccount) == 4 && offsetof(BODY(CMsgAccount), szPassword) == 20 && offsetof(BODY(CMsgAccount), szServer) == 36, "");
static_assert(sizeof(BODY(CMsgConnect)) == 28 && offsetof(BODY(CMsgConnect), idAccount) == 4 && offsetof(BODY(CMsgConnect), dwData) == 8 && offsetof(BODY(CMsgConnect), szInfo) == 12, "");
static_assert(sizeof(BODY(CMsgLogin)) == 32 && offsetof(BODY(CMsgLogin), idAccount) == 4 && offsetof(BODY(CMsgLogin), dwCheckData) == 8 && offsetof(BODY(CMsgLogin), usVersion) == 12 && offsetof(BODY(CMsgLogin), szUserName) == 14, "");
static_assert(sizeof(BODY(CMsgFee)) == 12 && offsetof(BODY(CMsgFee), idAccount) == 4 && offsetof(BODY(CMsgFee), ucType) == 8, "");
static_assert(sizeof(BODY(CMsgQueryFee)) == 20 && offsetof(BODY(CMsgQueryFee), dwData) == 8 && offsetof(BODY(CMsgQueryFee), nTime) == 12 && offsetof(BODY(CMsgQueryFee), ucType) == 16, "");
static_assert(sizeof(BODY(CMsgBarAccount)) == 88 && offsetof(BODY(CMsgBarAccount), szBarAccount) == 52 && offsetof(BODY(CMsgBarAccount), szBarPassword) == 68 && offsetof(BODY(CMsgBarAccount), nCount) == 84, "");

TEST_CLASS(SocketTests)
{
public:
	TEST_METHOD(InetAddrOfEmptyTextIsNone)
	{
		Assert::AreEqual((unsigned long)INADDR_NONE, (unsigned long)inet_addr(""));
		Assert::AreEqual(0x0100007Ful, (unsigned long)inet_addr("127.0.0.1"));
		Assert::AreEqual(0x00FFFFFFul, (unsigned long)inet_addr("255.255.255.0"));
	}
};