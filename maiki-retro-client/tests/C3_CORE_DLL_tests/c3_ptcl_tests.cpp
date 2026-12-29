#include "CppUnitTest.h"
#include "c3_ptcl.h"
#include <string.h>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(PtclVertex) == 24, "");

namespace
{
	struct Bytes
	{
		std::vector<char> v;
		Bytes() { const char h[] = "MAXFILE C3 00001"; v.insert(v.end(), h, h + 16); }
		template<class T> void Put(const T& t) { const char* p = (const char*)&t; v.insert(v.end(), p, p + sizeof(T)); }
		void Str(const char* s) { Put((DWORD)strlen(s)); v.insert(v.end(), s, s + strlen(s)); }
	};
}

TEST_CLASS(PtclTests)
{
public:
	TEST_METHOD(ParticlesAreReadFrameByFrame)
	{
		Bytes b;
		b.Str("spark");
		b.Str("spark4.dds");
		b.Put((DWORD)4);
		b.Put((DWORD)3);
		b.Put((DWORD)2);
		b.Put((DWORD)2);
		b.Put(D3DXVECTOR3(1, 2, 3)); b.Put(D3DXVECTOR3(4, 5, 6));
		b.Put(0.25f); b.Put(0.5f);
		b.Put(8.0f); b.Put(9.0f);
		D3DXMATRIX m; D3DXMatrixTranslation(&m, 10, 20, 30); b.Put(m);
		b.Put((DWORD)0);
		char path[MAX_PATH];
		::GetTempPathA(MAX_PATH, path);
		strcat(path, "maiki_c3_ptcl_tests.c3");
		HANDLE h = ::CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		Assert::IsTrue(h != INVALID_HANDLE_VALUE);
		DWORD n = 0;
		::WriteFile(h, &b.v[0], (DWORD)b.v.size(), &n, NULL);
		::CloseHandle(h);
		FILE* f = Common_OpenRes(path);
		Assert::IsNotNull(f);
		C3Ptcl* p = NULL;
		Assert::IsTrue(Ptcl_Load(&p, f, false) != FALSE);
		Assert::IsTrue(Common_IsEofRes() != FALSE, L"every byte consumed");
		Common_ClearRes(f);
		g_filetemp = NULL;
		::DeleteFileA(path);
		Assert::AreEqual("spark", p->lpName);
		Assert::AreEqual("spark4.dds", p->lpTexName);
		Assert::AreEqual(-1, p->nTex, L"no texture loaded");
		Assert::AreEqual(4UL, (unsigned long)p->dwRow);
		Assert::AreEqual(3UL, (unsigned long)p->dwCount);
		Assert::AreEqual(2UL, (unsigned long)p->dwFrames);
		Assert::AreEqual(2UL, (unsigned long)p->lpPtcl[0].dwCount);
		Assert::AreEqual(5.0f, p->lpPtcl[0].lpPos[1].y);
		Assert::AreEqual(0.5f, p->lpPtcl[0].lpAge[1]);
		Assert::AreEqual(8.0f, p->lpPtcl[0].lpSize[0]);
		Assert::AreEqual(20.0f, p->lpPtcl[0].matrix._42);
		Assert::AreEqual(0UL, (unsigned long)p->lpPtcl[1].dwCount);
		Assert::IsNull(p->lpPtcl[1].lpPos);
		Ptcl_Unload(&p);
		Assert::IsNull(p);
	}
};
