#include "CppUnitTest.h"
#include "c3_datafile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

__declspec(dllimport) DWORD stringtoid(const char* str);

static_assert(sizeof(C3DataFileIndex) == 16, "");
static_assert(sizeof(C3DataFileHeader) == 12, "");

TEST_CLASS(DataFileTests)
{
public:
	TEST_METHOD(StringToIdIsPinned)
	{
		Assert::AreEqual(0xD6122DF8UL, (unsigned long)stringtoid("data.wdf"));
		Assert::AreEqual(0x337333A1UL, (unsigned long)stringtoid("c3.wdf"));
		Assert::AreEqual(0x92BDCD43UL, (unsigned long)stringtoid("data/map/puzzle/a.pul"));
		Assert::AreEqual(0x514FF88FUL, (unsigned long)stringtoid(""));
	}

	TEST_METHOD(StringToIdDependsOnEveryByte)
	{
		Assert::AreNotEqual((unsigned long)stringtoid("data.wdf"), (unsigned long)stringtoid("Data.wdf"));
		Assert::AreNotEqual((unsigned long)stringtoid("data.wdf"), (unsigned long)stringtoid("data.wdg"));
		Assert::AreEqual((unsigned long)stringtoid("data.wdf"), (unsigned long)stringtoid("data.wdf"));
	}

	TEST_METHOD(PackNameIsTheFirstPart)
	{
		Assert::AreEqual((unsigned long)stringtoid("data.wdf"), (unsigned long)pack_name("data/map/a.pul"));
		Assert::AreEqual((unsigned long)stringtoid("data.wdf"), (unsigned long)pack_name("DATA/x"));
		Assert::AreEqual((unsigned long)stringtoid("c3.wdf"), (unsigned long)pack_name("c3/a.c3"));
		Assert::AreEqual(0UL, (unsigned long)pack_name("/a"));
	}
};
