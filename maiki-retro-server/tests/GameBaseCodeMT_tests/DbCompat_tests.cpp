#include "CppUnitTest.h"
#include "Mydb.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(DbCompatNameTests)
{
public:
	TEST_METHOD(OnlyTheReservedNamesAreQuoted)
	{
		Assert::AreEqual("`force`", DbCompatName("force"));
		Assert::AreEqual("`condition`", DbCompatName("condition"));
		Assert::AreEqual("`range`", DbCompatName("range"));
		Assert::AreEqual("`force`", DbCompatName("FORCE"));
		Assert::AreEqual("id", DbCompatName("id"));
		Assert::AreEqual("forceful", DbCompatName("forceful"));
		Assert::AreEqual("", DbCompatName(""));
		Assert::IsNull(DbCompatName(NULL));
	}

	TEST_METHOD(OtherNamesAreTheSamePointer)
	{
		const char*	psz = "money";
		Assert::IsTrue(DbCompatName(psz) == psz);
	}
};
