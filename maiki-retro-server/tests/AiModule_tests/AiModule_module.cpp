#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "logfile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_MODULE_INITIALIZE(AiModuleTestsStart)
{
	char	szTemp[MAX_PATH] = "";
	char	szLog[MAX_PATH] = "";
	::GetTempPathA(MAX_PATH, szTemp);
	sprintf(szLog, "%smaiki_aimodule_tests", szTemp);
	::CreateDirectoryA(szLog, NULL);
	strcat(szLog, "\\aimodule_tests");
	InitLog("AiModule_tests", szLog, time(NULL));
}
