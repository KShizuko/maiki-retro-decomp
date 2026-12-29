#include "CppUnitTest.h"
#include "c3_common.h"
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(ChunkHeader) == 8, "");

namespace
{
	void	Near(const D3DXMATRIX& a, const D3DXMATRIX& b)
	{
		for(int i = 0; i < 16; i++)
			Assert::AreEqual(((const float*)&a)[i], ((const float*)&b)[i], 1e-6f);
	}
}

TEST_CLASS(CommonTests)
{
public:
	TEST_METHOD(FloatCmpOrders)
	{
		Assert::AreEqual(0, FloatCmp(1.0f, 1.00005f));
		Assert::AreEqual(1, FloatCmp(2.0f, 1.0f));
		Assert::AreEqual(-1, FloatCmp(1.0f, 2.0f));
		Assert::AreEqual(0, FloatCmp(1.0f, 1.4f, 0.5f));
		Assert::AreEqual(1, FloatCmp(1.0f, 0.9f, 0.1f));
	}

	TEST_METHOD(CutStringDropsLevels)
	{
		char s[64];
		strcpy(s, "data\\c3\\a.c3");	CutString(s, 1);	Assert::AreEqual("c3\\a.c3", s);
		strcpy(s, "data\\c3\\a.c3");	CutString(s, 2);	Assert::AreEqual("a.c3", s);
		strcpy(s, "data\\c3\\a.c3");	CutString(s, 3);	Assert::AreEqual("data\\c3\\a.c3", s);
		strcpy(s, "data\\c3\\a.c3");	CutString(s, 0);	Assert::AreEqual("data\\c3\\a.c3", s);
		strcpy(s, "a/b\\c");			CutString(s, 1);	Assert::AreEqual("c", s);
	}

	TEST_METHOD(RandomStaysInRange)
	{
		bool seen[5] = { false };
		for(int i = 0; i < 2000; i++)
		{
			int r = Random(3, 7);
			Assert::IsTrue(r >= 3 && r <= 7);
			seen[r - 3] = true;
		}
		for(int k = 0; k < 5; k++)
			Assert::IsTrue(seen[k]);
		Assert::AreEqual(5, Random(5, 5));
	}

	TEST_METHOD(MatrixHelpersPostMultiply)
	{
		D3DXMATRIX m, e, t;
		D3DXMatrixScaling(&m, 2, 3, 4);
		Common_Translate(&m, 1, 2, 3);
		D3DXMatrixScaling(&e, 2, 3, 4); D3DXMatrixTranslation(&t, 1, 2, 3); D3DXMatrixMultiply(&e, &e, &t);
		Near(e, m);
		Assert::AreEqual(1.0f, m._41); Assert::AreEqual(2.0f, m._42); Assert::AreEqual(3.0f, m._43);

		D3DXMatrixTranslation(&m, 1, 2, 3);
		Common_Scale(&m, 2, 2, 2);
		Assert::AreEqual(2.0f, m._41); Assert::AreEqual(4.0f, m._42); Assert::AreEqual(6.0f, m._43);

		D3DXMatrixIdentity(&m);
		Common_Rotate(&m, 0.3f, 0.5f, 0.7f);
		D3DXMATRIX x, y, z;
		D3DXMatrixRotationX(&x, 0.3f); D3DXMatrixRotationY(&y, 0.5f); D3DXMatrixRotationZ(&z, 0.7f);
		D3DXMatrixMultiply(&e, &x, &y); D3DXMatrixMultiply(&e, &e, &z);
		Near(e, m);
	}

	TEST_METHOD(OpenResSkipsTheHeader)
	{
		char path[MAX_PATH];
		::GetTempPathA(MAX_PATH, path);
		strcat(path, "maiki_c3_common_tests.c3");
		HANDLE h = ::CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		Assert::IsTrue(h != INVALID_HANDLE_VALUE);
		const char bytes[] = "MAXFILE C3 00001PHY \x04\x00\x00\x00wxyz";
		DWORD n = 0;
		::WriteFile(h, bytes, sizeof(bytes) - 1, &n, NULL);
		::CloseHandle(h);

		FILE* f = Common_OpenRes(path);
		Assert::IsNotNull(f);
		Assert::IsTrue(f == g_filetemp);
		ChunkHeader c;
		Common_GetChunk(f, &c);
		Assert::IsTrue(memcmp(c.byChunkID, "PHY ", 4) == 0);
		Assert::AreEqual(4UL, (unsigned long)c.dwChunkSize);
		Assert::IsFalse(Common_IsEofRes() != FALSE);
		Common_SeekRes(f, c.dwChunkSize);
		Assert::IsTrue(Common_IsEofRes() != FALSE);
		Common_ClearRes(f);
		g_filetemp = NULL;
		::DeleteFileA(path);
	}
};
