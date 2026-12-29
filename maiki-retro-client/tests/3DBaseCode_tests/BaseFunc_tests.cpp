#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include <limits>
#include "BaseFunc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	volatile double g_zero = 0.0;
}

TEST_CLASS(BaseFunc_tests)
{
public:
	TEST_METHOD(Double2Int_RoundsHalfUpInRange)
	{
		Assert::AreEqual(2, Double2Int(2.4));
		Assert::AreEqual(3, Double2Int(2.5));
		Assert::AreEqual(-2, Double2Int(-2.5), L"(int)(-2.0) is not above (int)(-2.5): the truncation stands");
		Assert::AreEqual(0, Double2Int(0.0));
	}

	TEST_METHOD(Double2Int_NaNIsZero)
	{
		double nan = g_zero / g_zero;
		Assert::IsTrue(nan != nan);
		Assert::AreEqual(0, Double2Int(nan), L"");
	}

	TEST_METHOD(Double2Int_PastTheRangeKeepsTheLow32Bits)
	{
		volatile double big = 3e9;
		Assert::AreEqual(-1294967296, Double2Int(big), L"3e9 truncated through 64 bits, low 32 kept");
		volatile double inf = 1.0 / g_zero;
		Assert::AreEqual(0, Double2Int(inf), L"");
	}

	TEST_METHOD(StringCheck_RefusesTheTwoGbkSpacesAndControls)
	{
		char ok[] = "Hero01";
		Assert::IsTrue(StringCheck(ok) != FALSE);
		char gbk[] = "\xC4\xE3\xBA\xC3";
		Assert::IsTrue(StringCheck(gbk) != FALSE);
		char a3a0[] = "ab\xA3\xA0" "cd";
		Assert::IsFalse(StringCheck(a3a0) != FALSE);
		char a1a1[] = "ab\xA1\xA1" "cd";
		Assert::IsFalse(StringCheck(a1a1) != FALSE);
		char cut[] = "ab\xC4";
		Assert::IsFalse(StringCheck(cut) != FALSE);
		char ctl[] = "ab\x01";
		Assert::IsFalse(StringCheck(ctl) != FALSE);
		char b80[] = "ab\x80";
		Assert::IsFalse(StringCheck(b80) != FALSE);
		char nl[] = "a\r\nb";
		Assert::IsTrue(StringCheck(nl) != FALSE);
	}

	TEST_METHOD(RepairString_CutsAnUnfinishedCharacterAnd80h)
	{
		char cut[] = "ab\xC4";
		RepairString(cut);
		Assert::AreEqual("ab", cut);
		char whole[] = "a\xC4\xE3" "b";
		RepairString(whole);
		Assert::AreEqual("a\xC4\xE3" "b", whole);
		char b80[] = "ab\x80" "cd";
		RepairString(b80);
		Assert::AreEqual("ab", b80);
	}
};
