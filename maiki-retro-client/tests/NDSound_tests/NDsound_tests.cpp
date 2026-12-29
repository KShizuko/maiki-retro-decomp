#include "CppUnitTest.h"
#include <math.h>
#include <limits.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	int	ThroughInt64(double d)	{ return (int)(__int64)d; }
	int	Plain(double d)			{ return (int)d; }
}

TEST_CLASS(DistanceCastTests)
{
public:
	TEST_METHOD(NanGivesZeroThroughInt64)
	{
		volatile int	nSum = 46341 * 46341;
		volatile double	d = sqrt((double)nSum);
		Assert::IsTrue(d != d, L"sqrt of the negative sum is NaN");
		Assert::AreEqual(0, ThroughInt64(d));
		Assert::AreEqual(INT_MIN, Plain(d), L"");
	}

	TEST_METHOD(PastTheRangeKeepsTheLow32Bits)
	{
		volatile double	d = 3000000000.0;
		Assert::AreEqual((int)(3000000000LL - 4294967296LL), ThroughInt64(d));
		Assert::AreEqual(INT_MIN, Plain(d));
		volatile double	e = 1234.9;
		Assert::AreEqual(1234, ThroughInt64(e), L"in range both truncate alike");
		Assert::AreEqual(1234, Plain(e));
	}
};