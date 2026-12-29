#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include <mysql.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(BuildSettingsConnectorTests)
{
public:
	TEST_METHOD(ClientIsTheVendoredVersion)
	{
		Assert::AreEqual("3.3.19", MARIADB_PACKAGE_VERSION);
		Assert::AreEqual("3.3.19", mysql_get_client_info());
	}

	TEST_METHOD(ClientIsLinkedStatically)
	{
		mysql_get_client_info();
		Assert::IsNull(GetModuleHandleA("libmariadb.dll"));
	}

	TEST_METHOD(HandleInitsAndCloses)
	{
		MYSQL* pHandle = mysql_init(NULL);
		Assert::IsNotNull(pHandle);
		mysql_close(pHandle);
	}
};
