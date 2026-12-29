#include "CppUnitTest.h"
#include <windows.h>
#include <wincodec.h>
#include <stdio.h>
#include <stdlib.h>
#include "jpegenc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	char	s_szFile[MAX_PATH];

	const char*	TempJpeg()
	{
		char szDir[MAX_PATH];
		GetTempPathA(MAX_PATH, szDir);
		sprintf(s_szFile, "%smaiki_jpegenc_test.jpg", szDir);
		DeleteFileA(s_szFile);
		return s_szFile;
	}

	bool	Decode(const char* pszFile, UINT& w, UINT& h, BYTE* pBGRA, UINT nMax)
	{
		IWICImagingFactory* f = NULL;
		if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, (void**) &f))) return false;
		WCHAR wsz[MAX_PATH];
		MultiByteToWideChar(CP_ACP, 0, pszFile, -1, wsz, MAX_PATH);
		IWICBitmapDecoder* d = NULL;
		IWICBitmapFrameDecode* fr = NULL;
		IWICFormatConverter* c = NULL;
		bool ok = SUCCEEDED(f->CreateDecoderFromFilename(wsz, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &d))
			&& SUCCEEDED(d->GetFrame(0, &fr)) && SUCCEEDED(f->CreateFormatConverter(&c))
			&& SUCCEEDED(c->Initialize(fr, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, NULL, 0.0, WICBitmapPaletteTypeCustom))
			&& SUCCEEDED(c->GetSize(&w, &h)) && w * h * 4 <= nMax && SUCCEEDED(c->CopyPixels(NULL, w * 4, w * h * 4, pBGRA));
		if (c) c->Release(); if (fr) fr->Release(); if (d) d->Release(); f->Release();
		return ok;
	}
}

TEST_CLASS(JpegEncodeTests)
{
public:
	TEST_METHOD_INITIALIZE(Com) { CoInitialize(NULL); }
	TEST_METHOD_CLEANUP(NoCom) { DeleteFileA(s_szFile); CoUninitialize(); }

	TEST_METHOD(WritesTheRowsAsAJpeg)
	{
		BYTE rows[16 * 8 * 3];
		for (int y = 0; y < 8; y++) for (int x = 0; x < 16; x++)
		{
			BYTE* p = rows + (y * 16 + x) * 3;
			if (x < 8) { p[0] = 200; p[1] = 100; p[2] = 30; } else { p[0] = 20; p[1] = 180; p[2] = 240; }
		}
		const char* pszFile = TempJpeg();
		Assert::IsTrue(FALSE != jpegencode24(pszFile, 16, 8, rows, TRUE, 95));
		UINT w = 0, h = 0;
		BYTE px[16 * 8 * 4];
		Assert::IsTrue(Decode(pszFile, w, h, px, sizeof(px)));
		Assert::AreEqual(16u, w);
		Assert::AreEqual(8u, h);
		const BYTE* a = px + (4 * 16 + 2) * 4;
		const BYTE* b = px + (4 * 16 + 13) * 4;
		Assert::IsTrue(abs(a[0] - 200) <= 6 && abs(a[1] - 100) <= 6 && abs(a[2] - 30) <= 6, L"left, B-G-R");
		Assert::IsTrue(abs(b[0] - 20) <= 6 && abs(b[1] - 180) <= 6 && abs(b[2] - 240) <= 6, L"right, B-G-R");
	}

	TEST_METHOD(TakesRgbRowsWhenAsked)
	{
		BYTE rows[8 * 8 * 3];
		for (int i = 0; i < 64; i++) { rows[i * 3] = 30; rows[i * 3 + 1] = 100; rows[i * 3 + 2] = 200; }
		const char* pszFile = TempJpeg();
		Assert::IsTrue(FALSE != jpegencode24(pszFile, 8, 8, rows, FALSE, 95));
		UINT w = 0, h = 0;
		BYTE px[8 * 8 * 4];
		Assert::IsTrue(Decode(pszFile, w, h, px, sizeof(px)));
		const BYTE* a = px + (3 * 8 + 3) * 4;
		Assert::IsTrue(abs(a[0] - 200) <= 6 && abs(a[1] - 100) <= 6 && abs(a[2] - 30) <= 6, L"blue 200, red 30");
	}

	TEST_METHOD(RefusesAndLeavesNoFile)
	{
		BYTE rows[3] = { 1, 2, 3 };
		const char* pszFile = TempJpeg();
		Assert::IsTrue(FALSE == jpegencode24(pszFile, 1, 1, NULL, TRUE, 95));
		Assert::IsTrue(FALSE == jpegencode24(pszFile, 0, 1, rows, TRUE, 95));
		Assert::IsTrue(FALSE == jpegencode24(NULL, 1, 1, rows, TRUE, 95));
		Assert::AreEqual((DWORD) INVALID_FILE_ATTRIBUTES, GetFileAttributesA(pszFile));
		Assert::IsTrue(FALSE == jpegencode24("Z:\\maiki_no_such_folder\\x.jpg", 1, 1, rows, TRUE, 95));
	}
};