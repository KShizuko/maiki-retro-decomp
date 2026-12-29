#include "CppUnitTest.h"
#include "c3_phy.h"
#include <string.h>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(PhyVertex) == 76, "");
static_assert(sizeof(PhyOutVertex) == 24, "");
static_assert(sizeof(D3DXMATRIXA16) == 64 && __alignof(D3DXMATRIXA16) == 4, "");

namespace
{
	struct Bytes
	{
		std::vector<char> v;
		Bytes() { const char h[] = "MAXFILE C3 00001"; v.insert(v.end(), h, h + 16); }
		template<class T> void Put(const T& t) { const char* p = (const char*)&t; v.insert(v.end(), p, p + sizeof(T)); }
		void Tag(const char* s) { v.insert(v.end(), s, s + 4); }
	};

	C3Motion*	Load(const Bytes& b)
	{
		char path[MAX_PATH];
		::GetTempPathA(MAX_PATH, path);
		strcat(path, "maiki_c3_phy_tests.c3");
		HANDLE h = ::CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		Assert::IsTrue(h != INVALID_HANDLE_VALUE);
		DWORD n = 0;
		::WriteFile(h, &b.v[0], (DWORD)b.v.size(), &n, NULL);
		::CloseHandle(h);
		FILE* f = Common_OpenRes(path);
		Assert::IsNotNull(f);
		C3Motion* m = NULL;
		Assert::IsTrue(Motion_Load(&m, f) != FALSE);
		Assert::IsTrue(Common_IsEofRes() != FALSE);
		Common_ClearRes(f);
		g_filetemp = NULL;
		::DeleteFileA(path);
		return m;
	}

	void	Near(const D3DXMATRIX& a, const D3DXMATRIX& b)
	{
		for(int i = 0; i < 16; i++)
			Assert::AreEqual(((const float*)&a)[i], ((const float*)&b)[i], 1e-6f);
	}

	D3DXMATRIX	Numbered(float base)
	{
		D3DXMATRIX m;
		for(int i = 0; i < 16; i++)
			((float*)&m)[i] = base + i;
		return m;
	}
}

TEST_CLASS(MotionTests)
{
public:
	TEST_METHOD(ZKeyFramesBecomeMatrices)
	{
		Bytes b;
		b.Put((DWORD)1);
		b.Put((DWORD)10);
		b.Tag("ZKEY");
		b.Put((DWORD)2);
		const float s = sqrtf(0.5f);
		b.Put((WORD)0);		b.Put(D3DXQUATERNION(0, 0, 0, 1));	b.Put(1.0f); b.Put(2.0f); b.Put(3.0f);
		b.Put((WORD)10);	b.Put(D3DXQUATERNION(0, 0, s, s));	b.Put(0.0f); b.Put(0.0f); b.Put(0.0f);
		b.Put((DWORD)0);
		C3Motion* m = Load(b);
		Assert::AreEqual(1UL, (unsigned long)m->dwBoneCount);
		Assert::AreEqual(10UL, (unsigned long)m->dwFrames);
		Assert::AreEqual(2UL, (unsigned long)m->dwKeyFrames);
		Assert::AreEqual(10UL, (unsigned long)m->lpKeyFrame[1].pos);

		D3DXMATRIX e;
		D3DXMatrixTranslation(&e, 1, 2, 3);
		Near(e, m->lpKeyFrame[0].matrix[0]);
		D3DXMatrixRotationZ(&e, D3DX_PI / 2);
		Near(e, m->lpKeyFrame[1].matrix[0]);

		D3DXMATRIXA16 r;
		m->nFrame = 5;
		Motion_GetMatrix(m, 0, &r);
		D3DXMATRIX a = m->lpKeyFrame[0].matrix[0], z = m->lpKeyFrame[1].matrix[0];
		for(int i = 0; i < 16; i++)
			Assert::AreEqual((((float*)&a)[i] + ((float*)&z)[i]) / 2, ((float*)&r)[i], 1e-6f);
		m->nFrame = 12;
		Motion_GetMatrix(m, 0, &r);
		Near(z, r);
		Motion_Unload(&m);
		Assert::IsNull(m);
	}

	TEST_METHOD(WholeMatricesBoneByBone)
	{
		Bytes b;
		b.Put((DWORD)2);
		b.Put((DWORD)2);
		b.Put(Numbered(100)); b.Put(Numbered(200));
		b.Put(Numbered(300)); b.Put(Numbered(400));
		b.Put((DWORD)1);
		b.Put(0.25f); b.Put(0.75f);
		C3Motion* m = Load(b);
		Assert::AreEqual(2UL, (unsigned long)m->dwKeyFrames);
		Assert::AreEqual(1UL, (unsigned long)m->lpKeyFrame[1].pos);
		Near(Numbered(100), m->lpKeyFrame[0].matrix[0]);
		Near(Numbered(200), m->lpKeyFrame[1].matrix[0]);
		Near(Numbered(300), m->lpKeyFrame[0].matrix[1]);
		Near(Numbered(400), m->lpKeyFrame[1].matrix[1]);
		Assert::AreEqual(1UL, (unsigned long)m->dwMorphCount);
		Assert::AreEqual(0.75f, m->lpMorph[1]);
		Near(D3DXMATRIX(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1), m->matrix[1]);
		Motion_Unload(&m);
	}
};
