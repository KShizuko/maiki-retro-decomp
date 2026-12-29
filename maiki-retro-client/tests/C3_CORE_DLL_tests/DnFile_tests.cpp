#include "CppUnitTest.h"
#include "c3_phy.h"
#include "MyDataFile.h"
#include <string.h>
#include <stdio.h>
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

__declspec(dllimport) DWORD stringtoid(const char* str);

namespace
{
	std::vector<char> Motion(DWORD frames)
	{
		std::vector<char> v;
		const char h[] = "MAXFILE C3 00001";
		v.insert(v.end(), h, h + 16);
		DWORD bones = 1, keys = 1, morphs = 0; WORD pos = 0;
		float q[4] = { 0, 0, 0, 1 }, t[3] = { 1, 2, 3 };
		v.insert(v.end(), (char*)&bones, (char*)&bones + 4);
		v.insert(v.end(), (char*)&frames, (char*)&frames + 4);
		const char z[] = "ZKEY";
		v.insert(v.end(), z, z + 4);
		v.insert(v.end(), (char*)&keys, (char*)&keys + 4);
		v.insert(v.end(), (char*)&pos, (char*)&pos + 2);
		v.insert(v.end(), (char*)q, (char*)q + 16);
		v.insert(v.end(), (char*)t, (char*)t + 12);
		v.insert(v.end(), (char*)&morphs, (char*)&morphs + 4);
		return v;
	}

	void Write(const std::string& path, const std::vector<char>& v)
	{
		FILE* f = fopen(path.c_str(), "wb");
		Assert::IsNotNull(f);
		if (!v.empty()) fwrite(&v[0], 1, v.size(), f);
		fclose(f);
	}

	std::vector<char> Package(const char* header, DWORD version, const std::string& innerName, const std::vector<char>& data)
	{
		std::vector<char> v(32, 0);
		strcpy(&v[0], header);
		DWORD count = 1, id = stringtoid(innerName.c_str()), size = (DWORD)data.size(), offset = 32 + 4 + 4 + 12;
		v.insert(v.end(), (char*)&version, (char*)&version + 4);
		v.insert(v.end(), (char*)&count, (char*)&count + 4);
		v.insert(v.end(), (char*)&id, (char*)&id + 4);
		v.insert(v.end(), (char*)&size, (char*)&size + 4);
		v.insert(v.end(), (char*)&offset, (char*)&offset + 4);
		v.insert(v.end(), data.begin(), data.end());
		return v;
	}

	std::string Here(const char* tag)
	{
		char t[MAX_PATH];
		::GetTempPathA(MAX_PATH, t);
		char d[MAX_PATH];
		sprintf(d, "%smaiki_dnp_%lu_%s", t, ::GetCurrentProcessId(), tag);
		::CreateDirectoryA(d, NULL);
		Assert::IsTrue(::SetCurrentDirectoryA(d) != FALSE);
		return d;
	}

	DWORD FramesThrough(const char* name)
	{
		Common_BeforeUseDnp();
		int n = 0;
		FILE* f = Common_OpenDnp(name, n);
		Assert::IsNotNull(f, L"found");
		C3Motion* m = NULL;
		Assert::IsTrue(Motion_Load(&m, f) != FALSE);
		DWORD frames = m->dwFrames;
		Motion_Unload(&m);
		Common_AfterUseDnp();
		return frames;
	}
}

TEST_CLASS(DnFileTests)
{
public:
	TEST_METHOD(APackedFileIsReadThroughThePackage)
	{
		Here("a");
		std::vector<char> mo = Motion(10);
		Write("mkpa.dnp", Package("DawnPack.TqDigital", 1000, "mkpa\\m.c3", mo));
		Assert::IsTrue(MyDnpFileOpen("mkpa.dnp") != FALSE);
		Assert::IsFalse(MyDnpFileOpen("mkpa.dnp") != FALSE, L"a package already open is refused");
		Common_BeforeUseDnp();
		int n = 0;
		FILE* f = Common_OpenDnp("MKPA/M.c3", n);
		Assert::IsNotNull(f);
		Assert::AreEqual((int)mo.size(), n, L"the size from the index");
		Common_AfterUseDnp();
		Assert::AreEqual(10UL, (unsigned long)FramesThrough("mkpa/m.c3"), L"the engine read the motion from inside the package");
		Common_BeforeUseDnp();
		Assert::IsNull(Common_OpenDnp("mkpa/missing.c3", n), L"neither packed nor loose");
		Common_AfterUseDnp();
	}

	TEST_METHOD(ALooseFileListedAtOpeningWins)
	{
		std::string d = Here("b");
		::CreateDirectoryA("mkpb", NULL);
		Write("mkpb\\m.c3", Motion(7));
		Write("mkpb.dnp", Package("DawnPack.TqDigital", 1000, "mkpb\\m.c3", Motion(10)));
		Assert::IsTrue(MyDnpFileOpen("mkpb.dnp") != FALSE);
		Assert::AreEqual(7UL, (unsigned long)FramesThrough("mkpb/m.c3"), L"the loose copy, listed by ProcessDir, not the packed one");
	}

	TEST_METHOD(ABadHeaderOrVersionIsRefused)
	{
		Here("c");
		Write("mkpc.dnp", Package("DawnPack.Other", 1000, "mkpc\\m.c3", Motion(1)));
		Assert::IsFalse(MyDnpFileOpen("mkpc.dnp") != FALSE);
		Write("mkpd.dnp", Package("DawnPack.TqDigital", 999, "mkpd\\m.c3", Motion(1)));
		Assert::IsFalse(MyDnpFileOpen("mkpd.dnp") != FALSE);
		Assert::IsFalse(MyDnpFileOpen("mkpe.wdf") != FALSE, L"only a .dnp name");
	}
};
