#include "CppUnitTest.h"
#include <windows.h>
#include <string>
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	std::wstring	ProgramPath()
	{
		HMODULE	self = NULL;
		::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&ProgramPath, &self);
		wchar_t	path[MAX_PATH];
		::GetModuleFileNameW(self, path, MAX_PATH);
		std::wstring	s(path);
		return s.substr(0, s.find_last_of(L'\\') + 1) + L"MyShell.exe";
	}

	struct	Program
	{
		HMODULE	h;
		Program() { h = ::LoadLibraryExW(ProgramPath().c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE); }
		~Program() { if (h) ::FreeLibrary(h); }
		const BYTE*	Find(LPCWSTR type, LPCWSTR name, DWORD* size, WORD lang = 0)
		{
			HRSRC	r = lang ? ::FindResourceExW(h, type, name, lang) : ::FindResourceW(h, name, type);
			if (!r) return NULL;
			*size = ::SizeofResource(h, r);
			return (const BYTE*)::LockResource(::LoadResource(h, r));
		}
	};

	const WORD*	SkipSzOrOrd(const WORD* p)
	{
		if (*p == 0x0000) return p + 1;
		if (*p == 0xFFFF) return p + 2;
		while (*p) p++;
		return p + 1;
	}
}

TEST_CLASS(MyShell_tests)
{
public:
	TEST_METHOD(TheManifestSaysNothingOfDpi)
	{
		Program	exe;
		Assert::IsNotNull(exe.h, L"MyShell.exe beside the tests (build the game first)");
		DWORD	size = 0;
		const BYTE*	m = exe.Find(MAKEINTRESOURCEW(24), MAKEINTRESOURCEW(1), &size);
		Assert::IsNotNull(m, L"the embedded manifest");
		std::string	text((const char*)m, size);
		Assert::IsTrue(text.find("dpiAware") == std::string::npos, L"");
		Assert::IsTrue(text.find("dpiAwareness") == std::string::npos);
		Assert::IsTrue(text.find("asInvoker") != std::string::npos);
	}

	TEST_METHOD(TheMainDialogsFontIsNinePointSimSun)
	{
		Program	exe;
		Assert::IsNotNull(exe.h);
		DWORD	size = 0;
		const BYTE*	d = exe.Find(MAKEINTRESOURCEW(5), MAKEINTRESOURCEW(102), &size, MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED));
		Assert::IsNotNull(d, L"IDD_MYSHELL_DIALOG in Chinese (PRC)");
		const WORD*	w = (const WORD*)d;
		Assert::AreEqual((WORD)1, w[0], L"DLGTEMPLATEEX");
		Assert::AreEqual((WORD)0xFFFF, w[1]);
		DWORD	style = *(const DWORD*)(d + 12);
		Assert::IsTrue((style & DS_SETFONT) != 0);
		const WORD*	p = (const WORD*)(d + 26);
		p = SkipSzOrOrd(p);
		p = SkipSzOrOrd(p);
		while (*p) p++;
		p++;
		Assert::AreEqual((WORD)9, p[0], L"9 points");
		const BYTE*	b = (const BYTE*)(p + 2);
		Assert::AreEqual((BYTE)0, b[0], L"not italic");
		Assert::AreEqual((BYTE)1, b[1], L"DEFAULT_CHARSET, the .rc's 0x1");
		const wchar_t*	face = (const wchar_t*)(b + 2);
		Assert::AreEqual(L"\x5B8B\x4F53", face, L"SimSun, from the .rc's GBK name read as code page 936");
		Assert::AreEqual(12, ::MulDiv(9, 96, 72), L"9 points at 96 DPI: the -12 MyShellDlg.cpp tests for");
	}
};
