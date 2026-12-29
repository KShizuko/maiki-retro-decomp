#include "CppUnitTest.h"
#include <windows.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct Layer { unsigned short usTerrain, usMask; short sAltitude; };

	DWORD RowCheck(const Layer* row, int nWidth, int i)
	{
		DWORD dwCheckData = 0;
		for (int j = 0; j < nWidth; j++)
		{
			const Layer* pLayerInfo = &row[j];
			dwCheckData += pLayerInfo->usMask * (pLayerInfo->usTerrain+i+1) + (pLayerInfo->sAltitude+2)*(j+1+pLayerInfo->usTerrain);
		}
		return dwCheckData;
	}

	DWORD RowCheckWrapped(const Layer* row, int nWidth, int i)
	{
		DWORD d = 0;
		for (int j = 0; j < nWidth; j++)
			d += (DWORD)row[j].usMask * (DWORD)(row[j].usTerrain + i + 1) + (DWORD)(row[j].sAltitude + 2) * (DWORD)(j + 1 + row[j].usTerrain);
		return d;
	}

	volatile int g_row = 0;
}

TEST_CLASS(GameMap_tests)
{
public:
	TEST_METHOD(RowChecksum_SmallValues)
	{
		Layer row[3] = { { 1, 2, 3 }, { 4, 0, -2 }, { 7, 1, 0 } };
		int i = g_row;
		Assert::AreEqual((DWORD)42, RowCheck(row, 3, i));
	}

	TEST_METHOD(RowChecksum_PastTwoToThe31_Wraps)
	{
		Layer row[4] = { { 65535, 65535, 32767 }, { 65000, 65535, 32767 }, { 65535, 40000, -32768 }, { 30000, 65535, 100 } };
		int i = g_row + 1000;
		Assert::AreEqual(RowCheckWrapped(row, 4, i), RowCheck(row, 4, i), L"the int sum wraps as unsigned arithmetic would");
	}
};
