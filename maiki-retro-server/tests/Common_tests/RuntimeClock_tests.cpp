#include "CppUnitTest.h"
#include "Common_tests.h"
#include "RuntimeClock.h"
#include <limits.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	unsigned __int64	FileTimeNow()
	{
		FILETIME	ft;
		::GetSystemTimeAsFileTime(&ft);
		return (unsigned __int64)ft.dwLowDateTime + (((unsigned __int64)ft.dwHighDateTime) << 32);
	}

	const unsigned __int64	MS = 10000;
}

TEST_CLASS(RuntimeClockTests)
{
public:
	TEST_METHOD(CountsMilliseconds)
	{
		Assert::AreEqual(0L, (long)RuntimeClockFrom(1000, 1000));
		Assert::AreEqual(0L, (long)RuntimeClockFrom(1000 + MS - 1, 1000));
		Assert::AreEqual(1L, (long)RuntimeClockFrom(1000 + MS, 1000));
		Assert::AreEqual(86400000L, (long)RuntimeClockFrom(86400000 * MS, 0));
	}

	TEST_METHOD(WrapsPastLongMax)
	{
		Assert::AreEqual(LONG_MAX, (long)RuntimeClockFrom((unsigned __int64)LONG_MAX * MS, 0));
		Assert::AreEqual(LONG_MIN, (long)RuntimeClockFrom(((unsigned __int64)LONG_MAX + 1) * MS, 0));
		Assert::AreEqual(0L, (long)RuntimeClockFrom(0x100000000ULL * MS, 0));
		Assert::AreEqual(5L, (long)RuntimeClockFrom((0x100000000ULL + 5) * MS, 0));
	}

	TEST_METHOD(TimeSetBackGivesTheUnsignedDifference)
	{
		Assert::AreEqual((long)(clock_t)((0ULL - MS) / MS), (long)RuntimeClockFrom(0, MS));
	}

	TEST_METHOD(ClockIsTheTimeSinceTheStart)
	{
		unsigned __int64	nStart = RuntimeClockStart();
		Assert::IsTrue(nStart > 0);
		long		t = (long)clock();
		long		nExpected = (long)RuntimeClockFrom(FileTimeNow(), nStart);
		long		nGap = nExpected - t;
		Assert::IsTrue(nGap > -1000 && nGap < 1000);
	}
};
