#include "CppUnitTest.h"
#include "DataAniModule.h"
#include <string>
#include <vector>
#include <stddef.h>
#include <ctype.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct DaiFrameInfoMirror
	{
		unsigned short	usPath;
		unsigned char	ucExtendName;
		unsigned short	usFileNameIndex;
		char			cFileNameAdjust1;
		char			cFileNameAdjust2;
	};
	static_assert(sizeof(DaiFrameInfoMirror) == 8, "");
	static_assert(offsetof(DaiFrameInfoMirror, ucExtendName) == 2 && offsetof(DaiFrameInfoMirror, usFileNameIndex) == 4
		&& offsetof(DaiFrameInfoMirror, cFileNameAdjust1) == 6 && offsetof(DaiFrameInfoMirror, cFileNameAdjust2) == 7, "");

	struct Ani { unsigned short piece; char a1, a2; std::vector<DaiFrameInfoMirror> frames; };

	struct Dai
	{
		std::vector<std::string> dirs, exts, strs;
		std::vector<Ani> anis;
		std::string	Bytes(const std::string& upperName) const
		{
			std::string b("ND_DAI\0\0", 8);
			Put(b, (DWORD)1000);
			Put(b, (unsigned short)dirs.size()); Strings(b, dirs);
			Put(b, (unsigned char)exts.size()); Strings(b, exts);
			Put(b, (unsigned short)strs.size()); Strings(b, strs);
			Put(b, (DWORD)anis.size());
			for(size_t i = 0; i < anis.size(); i++)
			{
				Put(b, (unsigned char)(anis[i].frames.size() ^ (unsigned char)upperName[i % upperName.size()]));
				Put(b, anis[i].piece); Put(b, anis[i].a1); Put(b, anis[i].a2);
				for(size_t f = 0; f < anis[i].frames.size(); f++)
				{
					DaiFrameInfoMirror r = anis[i].frames[f];
					char raw[8] = { 0 };
					memcpy(raw, &r.usPath, 2); raw[2] = r.ucExtendName; raw[3] = (char)0xCD;
					memcpy(raw + 4, &r.usFileNameIndex, 2); raw[6] = r.cFileNameAdjust1; raw[7] = r.cFileNameAdjust2;
					b.append(raw, 8);
				}
			}
			return b;
		}
		template<class T> static void Put(std::string& b, T v) { b.append((const char*)&v, sizeof(T)); }
		static void Strings(std::string& b, const std::vector<std::string>& s)
		{
			for(size_t i = 0; i < s.size(); i++) { Put(b, (unsigned short)(s[i].size() + 1)); b.append(s[i].c_str(), s[i].size() + 1); }
		}
	};

	DaiFrameInfoMirror Frame(unsigned short dir, unsigned char ext, unsigned short piece, char a1, char a2)
	{
		DaiFrameInfoMirror f = { dir, ext, piece, a1, a2 };
		return f;
	}

	std::string TempPath(const char* name)
	{
		char dir[MAX_PATH];
		::GetTempPathA(MAX_PATH, dir);
		return std::string(dir) + name;
	}

	void Write(const std::string& path, const std::string& bytes)
	{
		HANDLE h = ::CreateFileA(path.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		Assert::IsTrue(h != INVALID_HANDLE_VALUE);
		DWORD n = 0;
		::WriteFile(h, bytes.data(), (DWORD)bytes.size(), &n, NULL);
		::CloseHandle(h);
	}

	Dai Sample()
	{
		Dai d;
		d.dirs.push_back("data/x/"); d.dirs.push_back("data/y/");
		d.exts.push_back(".dds"); d.exts.push_back(".tga");
		d.strs.push_back("Comm"); d.strs.push_back("frame");
		Ani common = { 0, 'o', 'n' };
		common.frames.push_back(Frame(0, 0, 1, '0', '1'));
		common.frames.push_back(Frame(1, 1, 65534, 'a', 'b'));
		common.frames.push_back(Frame(0, 1, 65535, 'q', 0));
		d.anis.push_back(common);
		Ani z = { 65535, 'Z', 0 };
		z.frames.push_back(Frame(0, 0, 65535, 'k', 0));
		d.anis.push_back(z);
		return d;
	}

	struct Objects
	{
		IDai* dai; IFrameSet* set;
		Objects() : dai(IDai::CreateNew()), set(IFrameSet::CreateNew()) {}
		~Objects() { delete set; delete dai; }
	};
}

TEST_CLASS(DaiTests)
{
public:
	TEST_METHOD(LoadAndLocate)
	{
		const std::string dai = TempPath("maiki_dai_a.DAI");
		Write(dai, Sample().Bytes("MAIKI_DAI_A"));
		Objects o;
		const std::string asked = TempPath("maiki_dai_a.ani");
		Assert::AreEqual(0UL, o.dai->Load(asked.c_str(), TRUE));
		Assert::AreEqual(0UL, o.dai->Locate(asked.c_str(), "Common", o.set));
		Assert::AreEqual(3UL, o.set->GetFrameAmount());
		Assert::AreEqual("data/x/frame01.dds", o.set->GetFrameByIndex(0));
		Assert::AreEqual("data/y/ab.tga", o.set->GetFrameByIndex(1));
		Assert::AreEqual("data/x/q.tga", o.set->GetFrameByIndex(2));
		Assert::AreEqual(0UL, o.dai->Locate(asked.c_str(), "Z", o.set));
		Assert::AreEqual(1UL, o.set->GetFrameAmount());
		Assert::AreEqual("data/x/k.dds", o.set->GetFrameByIndex(0));
		::DeleteFileA(dai.c_str());
	}

	TEST_METHOD(MatchingAndErrors)
	{
		const std::string dai = TempPath("maiki_dai_b.DAI");
		Write(dai, Sample().Bytes("MAIKI_DAI_B"));
		Objects o;
		Assert::AreEqual(0UL, o.dai->Load(dai.c_str(), TRUE));
		::DeleteFileA(dai.c_str());
		Assert::AreEqual(0UL, o.dai->Load(dai.c_str(), TRUE));
		std::string upper = TempPath("MAIKI_DAI_B.DAI");
		for(size_t i = 0; i < upper.size(); i++) upper[i] = (char)toupper((unsigned char)upper[i]);
		Assert::AreEqual(0UL, o.dai->Locate(upper.c_str(), "Common", o.set));
		Assert::AreEqual((unsigned long)IDai::CODE_INFO_NOTFOUND, o.dai->Locate(dai.c_str(), "common", o.set));
		Assert::AreEqual((unsigned long)IDai::CODE_INFO_NOTFOUND, o.dai->Locate(TempPath("maiki_dai_none.DAI").c_str(), "Common", o.set));
		Assert::AreEqual((unsigned long)IDai::CODE_OPENFILE_FALSE, o.dai->Load(TempPath("maiki_dai_none.ani").c_str(), TRUE));
		Assert::AreEqual((unsigned long)IDai::CODE_UNKNOW_FEXT, o.dai->Load(TempPath("maiki_dai_g.txt").c_str(), FALSE));
		Assert::AreEqual((unsigned long)IDai::CODE_INTERIOR_ERROR, o.dai->Locate(dai.c_str(), "Common", NULL));
	}

	TEST_METHOD(DuplicateTitleLastWins)
	{
		Dai d = Sample();
		Ani z2 = { 65535, 'Z', 0 };
		z2.frames.push_back(Frame(1, 0, 65535, 'm', 0));
		z2.frames.push_back(Frame(1, 0, 65535, 'n', 0));
		d.anis.push_back(z2);
		const std::string dai = TempPath("maiki_dai_c.DAI");
		Write(dai, d.Bytes("MAIKI_DAI_C"));
		Objects o;
		Assert::AreEqual(0UL, o.dai->Load(dai.c_str(), TRUE));
		Assert::AreEqual(0UL, o.dai->Locate(dai.c_str(), "Z", o.set));
		Assert::AreEqual(2UL, o.set->GetFrameAmount());
		Assert::AreEqual("data/y/n.dds", o.set->GetFrameByIndex(1));
		::DeleteFileA(dai.c_str());
	}

	TEST_METHOD(LoadsTheTextForm)
	{
		const std::string ani = TempPath("maiki_ani_f.ani");
		Write(ani, "[Walk]\nFrameAmount=2\nFrame0=data/a/0.dds\nFrame1=data/a/1.dds\n[Stand]\nFrameAmount=1\nFrame0=data/b/0.dds\n");
		Objects o;
		Assert::AreEqual(0UL, o.dai->Load(ani.c_str(), FALSE));
		Assert::AreEqual(0UL, o.dai->Locate(ani.c_str(), "Walk", o.set));
		Assert::AreEqual(2UL, o.set->GetFrameAmount());
		Assert::AreEqual("data/a/1.dds", o.set->GetFrameByIndex(1));
		Assert::AreEqual(0UL, o.dai->Locate(ani.c_str(), "Stand", o.set));
		Assert::AreEqual("data/b/0.dds", o.set->GetFrameByIndex(0));
		::DeleteFileA(ani.c_str());
	}

	TEST_METHOD(FrameSetCopies)
	{
		IFrameSet* s = IFrameSet::CreateNew();
		char buf[16] = "one";
		s->InsertFrame(buf);
		strcpy(buf, "two");
		s->InsertFrame(buf);
		s->InsertFrame(NULL);
		Assert::AreEqual(2UL, s->GetFrameAmount());
		Assert::AreEqual("one", s->GetFrameByIndex(0));
		s->Clear();
		Assert::AreEqual(0UL, s->GetFrameAmount());
		delete s;
	}
};
