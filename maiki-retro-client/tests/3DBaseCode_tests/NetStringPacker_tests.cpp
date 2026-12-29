#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "NetStringPacker.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(NetStringPacker_tests)
{
public:
	TEST_METHOD(AddString_WritesCountLengthAndCharacters)
	{
		char buf[64];
		memset(buf, 0, sizeof(buf));
		CNetStringPacker packer;
		packer.SetBuf(buf, sizeof(buf));
		Assert::IsTrue(packer.AddString("abc") != FALSE);
		Assert::IsTrue(packer.AddString("hello") != FALSE);
		Assert::AreEqual(2u, packer.GetStrAmount());
		Assert::AreEqual(1u + 1 + 3 + 1 + 5, packer.GetSize());
		const unsigned char expect[] = { 2, 3, 'a', 'b', 'c', 5, 'h', 'e', 'l', 'l', 'o' };
		Assert::AreEqual(0, memcmp(buf, expect, sizeof(expect)));
	}

	TEST_METHOD(GetString_ReadsBackByIndexFromZero)
	{
		char buf[64];
		memset(buf, 0, sizeof(buf));
		CNetStringPacker packer;
		packer.SetBuf(buf, sizeof(buf));
		packer.AddString("first");
		packer.AddString("");
		packer.AddString("third");
		char out[32];
		Assert::IsTrue(packer.GetString(0, out, sizeof(out)) != FALSE);
		Assert::AreEqual("first", out);
		Assert::IsTrue(packer.GetString(1, out, sizeof(out)) != FALSE);
		Assert::AreEqual("", out);
		Assert::IsTrue(packer.GetString(2, out, sizeof(out)) != FALSE);
		Assert::AreEqual("third", out);
		Assert::IsFalse(packer.GetString(3, out, sizeof(out)) != FALSE, L"past the count");
	}

	TEST_METHOD(AddString_RefusesALongerThan255)
	{
		char buf[600];
		memset(buf, 0, sizeof(buf));
		CNetStringPacker packer;
		packer.SetBuf(buf, sizeof(buf));
		char longer[257];
		memset(longer, 'x', 256);
		longer[256] = 0;
		Assert::IsFalse(packer.AddString(longer) != FALSE);
		Assert::AreEqual(0u, packer.GetStrAmount());
	}
};
