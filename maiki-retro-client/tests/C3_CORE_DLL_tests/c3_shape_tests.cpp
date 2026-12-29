#include "CppUnitTest.h"
#include "c3_shape.h"
#include <string.h>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(D3DXVECTOR3) == 12, "");
static_assert(sizeof(D3DXMATRIX) == 64, "");

namespace
{
	struct Bytes
	{
		std::vector<char> v;
		Bytes() { const char h[] = "MAXFILE C3 00001"; v.insert(v.end(), h, h + 16); }
		template<class T> void Put(const T& t) { const char* p = (const char*)&t; v.insert(v.end(), p, p + sizeof(T)); }
		void Str(const char* s) { Put((DWORD)strlen(s)); v.insert(v.end(), s, s + strlen(s)); }
	};

	FILE* Open(const Bytes& b, const char* name)
	{
		char path[MAX_PATH];
		::GetTempPathA(MAX_PATH, path);
		strcat(path, name);
		HANDLE h = ::CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		Assert::IsTrue(h != INVALID_HANDLE_VALUE);
		DWORD n = 0;
		::WriteFile(h, &b.v[0], (DWORD)b.v.size(), &n, NULL);
		::CloseHandle(h);
		FILE* f = Common_OpenRes(path);
		Assert::IsNotNull(f);
		return f;
	}
	void Close(FILE* f) { Common_ClearRes(f); g_filetemp = NULL; }
}

TEST_CLASS(ShapeTests)
{
public:
	TEST_METHOD(AShapeIsReadWithoutItsTexture)
	{
		Bytes b;
		b.Str("trail");
		b.Put((DWORD)2);
		b.Put((DWORD)2); b.Put(D3DXVECTOR3(1, 2, 3)); b.Put(D3DXVECTOR3(4, 5, 6));
		b.Put((DWORD)1); b.Put(D3DXVECTOR3(7, 8, 9));
		b.Str("sword.dds");
		b.Put((DWORD)3);
		FILE* f = Open(b, "maiki_c3_shape_tests.c3");
		C3Shape* s = NULL;
		Assert::IsTrue(Shape_Load(&s, f, false) != FALSE);
		Assert::IsTrue(Common_IsEofRes() != FALSE, L"every byte consumed");
		Close(f);
		Assert::AreEqual("trail", s->lpName);
		Assert::AreEqual(2UL, (unsigned long)s->dwLineCount);
		Assert::AreEqual(2UL, (unsigned long)s->lpLine[0].dwVecCount);
		Assert::AreEqual(6.0f, s->lpLine[0].lpVB[1].z);
		Assert::AreEqual(1UL, (unsigned long)s->lpLine[1].dwVecCount);
		Assert::AreEqual(7.0f, s->lpLine[1].lpVB[0].x);
		Assert::AreEqual("sword.dds", s->lpTexName);
		Assert::AreEqual(-1, s->nTex, L"no texture loaded");
		Assert::AreEqual(33UL, (unsigned long)s->dwSegment, L"3 segments times (the smoothing 10 + 1)");
		Assert::AreEqual(10UL, (unsigned long)s->dwSmooth);
		Shape_Unload(&s);
		Assert::IsNull(s);
	}

	TEST_METHOD(AShapeMotionIsItsFrames)
	{
		Bytes b;
		b.Put((DWORD)2);
		D3DXMATRIX a, z;
		for (int i = 0; i < 16; i++) { ((float*)&a)[i] = (float)i; ((float*)&z)[i] = (float)(100 + i); }
		b.Put(a); b.Put(z);
		FILE* f = Open(b, "maiki_c3_smotion_tests.c3");
		C3SMotion* m = NULL;
		Assert::IsTrue(SMotion_Load(&m, f) != FALSE);
		Assert::IsTrue(Common_IsEofRes() != FALSE);
		Close(f);
		Assert::AreEqual(2UL, (unsigned long)m->dwFrames);
		Assert::AreEqual(15.0f, ((float*)&m->lpFrames[0])[15]);
		Assert::AreEqual(100.0f, ((float*)&m->lpFrames[1])[0]);
		D3DXMATRIX id; D3DXMatrixIdentity(&id);
		Assert::AreEqual(0, memcmp(&id, &m->matrix, sizeof(id)));
		SMotion_Unload(&m);
		Assert::IsNull(m);
	}
};
