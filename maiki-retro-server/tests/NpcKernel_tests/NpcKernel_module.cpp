#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "logfile.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_MODULE_INITIALIZE(NpcKernelTestsStart)
{
	char	szTemp[MAX_PATH] = "";
	char	szLog[MAX_PATH] = "";
	::GetTempPathA(MAX_PATH, szTemp);
	sprintf(szLog, "%smaiki_npckernel_tests", szTemp);
	::CreateDirectoryA(szLog, NULL);
	strcat(szLog, "\\npckernel_tests");
	InitLog("NpcKernel_tests", szLog, time(NULL));
}
