#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include <time.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct FaultsWhenDestroyed
{
	int* m_pNothing;
	FaultsWhenDestroyed() : m_pNothing(NULL) {}
	~FaultsWhenDestroyed() { *m_pNothing = 1; }
};

TEST_CLASS(BuildSettingsTests)
{
public:
	TEST_METHOD(PointersAreFourBytes)
	{
		static_assert(sizeof(void*) == 4, "");
		Assert::AreEqual((size_t)4, sizeof(void*));
	}

	TEST_METHOD(LiteralsReachTheBinaryAsGbk)
	{
		static const unsigned char expected[] = { 0xC4, 0xA7, 0xD3, 0xF2, 0x00 };
		const char* title = "魔域";
		Assert::AreEqual((size_t)4, strlen(title));
		Assert::AreEqual(0, memcmp(title, expected, sizeof(expected)));
	}

	TEST_METHOD(CharacterSetIsMbcs)
	{
#if defined(_UNICODE) || defined(UNICODE) || !defined(_MBCS)
		Assert::Fail(L"_MBCS must be defined and _UNICODE must not");
#endif
		Assert::AreEqual((size_t)1, sizeof(TCHAR));
	}

	TEST_METHOD(TimeIsFourBytes)
	{
		static_assert(sizeof(time_t) == 4, "");
		Assert::AreEqual((size_t)4, sizeof(time_t));
	}

	TEST_METHOD(ForVariableOutlivesItsLoop)
	{
		int nSum = 0;
		for(int i = 0; i < 3; i++)
			nSum += i;
		Assert::AreEqual(3, i);
		Assert::AreEqual(3, nSum);
	}

	TEST_METHOD(CatchAllCatchesAFault)
	{
		bool bCaught = false;
		try
		{
			volatile int* pNothing = NULL;
			*pNothing = 1;
		}
		catch(...)
		{
			bCaught = true;
		}
		Assert::IsTrue(bCaught);
	}

	TEST_METHOD(DestructorFaultReachesTheCatch)
	{
		bool bCaught = false;
		FaultsWhenDestroyed* pObject = new FaultsWhenDestroyed;
		try
		{
			delete pObject;
		}
		catch(...)
		{
			bCaught = true;
		}
		Assert::IsTrue(bCaught);
	}

	TEST_METHOD(FloatingPointIsX87)
	{
#if defined(_M_IX86_FP) && _M_IX86_FP != 0
		Assert::Fail(L"/arch:IA32 expected (_M_IX86_FP must be 0)");
#endif
	}
};
