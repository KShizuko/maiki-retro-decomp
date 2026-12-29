#include "CppUnitTest.h"
#include <windows.h>
#include "c3_d3d9.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(D3DTSS_MAGFILTER == 16 && D3DTSS_MINFILTER == 17 && D3DTSS_MIPFILTER == 18, "");
static_assert(D3DTSS_TEXCOORDINDEX == 11 && D3DTSS_BUMPENVLSCALE == 22, "");
static_assert(D3DPRASTERCAPS_ANTIALIASEDGES == 0x1000, "");
static_assert(((D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE
	| D3DPRASTERCAPS_MIPMAPLODBIAS | D3DPRASTERCAPS_ZBUFFERLESSHSR | D3DPRASTERCAPS_FOGRANGE | D3DPRASTERCAPS_ANISOTROPY
	| D3DPRASTERCAPS_WBUFFER | D3DPRASTERCAPS_WFOG | D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_COLORPERSPECTIVE
	| D3DPRASTERCAPS_SCISSORTEST | D3DPRASTERCAPS_SLOPESCALEDEPTHBIAS | D3DPRASTERCAPS_DEPTHBIAS
	| D3DPRASTERCAPS_MULTISAMPLE_TOGGLE) & D3DPRASTERCAPS_ANTIALIASEDGES) == 0, "");

namespace
{
	HWND				s_hWnd = NULL;
	LPDIRECT3D9			s_pD3D = NULL;
	LPDIRECT3DDEVICE9	s_pDevice = NULL;

	DWORD	Pixel(IDirect3DSurface9* p, int x, int y)
	{
		D3DLOCKED_RECT lr;
		RECT r = { x, y, x + 1, y + 1 };
		Assert::IsTrue(SUCCEEDED(p->LockRect(&lr, &r, D3DLOCK_READONLY)));
		DWORD v = *(const DWORD*) lr.pBits & 0x00FFFFFF;
		p->UnlockRect();
		return v;
	}
}

TEST_CLASS(CopyRenderTargetRectTests)
{
public:
	TEST_CLASS_INITIALIZE(MakeDevice)
	{
		s_hWnd = CreateWindowA("STATIC", "c3_d3d9_tests", WS_POPUP, 0, 0, 64, 64, NULL, NULL, GetModuleHandleA(NULL), NULL);
		s_pD3D = Direct3DCreate9(D3D_SDK_VERSION);
		Assert::IsNotNull(s_pD3D);
		D3DPRESENT_PARAMETERS pp = { 0 };
		pp.Windowed = TRUE;
		pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
		pp.BackBufferFormat = D3DFMT_X8R8G8B8;
		pp.BackBufferWidth = 64;
		pp.BackBufferHeight = 64;
		pp.hDeviceWindow = s_hWnd;
		Assert::AreEqual(S_OK, s_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, s_hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &s_pDevice), L"a Direct3D 9 device");
	}
	TEST_CLASS_CLEANUP(FreeDevice)
	{
		if (s_pDevice) s_pDevice->Release();
		if (s_pD3D) s_pD3D->Release();
		if (s_hWnd) DestroyWindow(s_hWnd);
	}

	TEST_METHOD(CopiesTheRectangleAtThePoint)
	{
		IDirect3DSurface9* pBack = NULL;
		Assert::AreEqual(S_OK, s_pDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBack));
		D3DRECT left = { 0, 0, 32, 64 }, right = { 32, 0, 64, 64 };
		s_pDevice->Clear(1, &left, D3DCLEAR_TARGET, 0xFF102030, 1.0f, 0);
		s_pDevice->Clear(1, &right, D3DCLEAR_TARGET, 0xFF405060, 1.0f, 0);
		IDirect3DTexture9* pTex = NULL;
		Assert::AreEqual(S_OK, s_pDevice->CreateTexture(16, 16, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_MANAGED, &pTex, NULL));
		IDirect3DSurface9* pDst = NULL;
		pTex->GetSurfaceLevel(0, &pDst);
		D3DLOCKED_RECT lr;
		pDst->LockRect(&lr, NULL, 0);
		for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) ((DWORD*) ((BYTE*) lr.pBits + y * lr.Pitch))[x] = 0xFF777777;
		pDst->UnlockRect();
		RECT r = { 28, 10, 36, 14 };
		POINT pt = { 2, 1 };
		Assert::AreEqual(S_OK, C3CopyRenderTargetRect(pBack, &r, pDst, &pt));
		Assert::AreEqual(0x102030ul, Pixel(pDst, 2, 1));
		Assert::AreEqual(0x102030ul, Pixel(pDst, 5, 4));
		Assert::AreEqual(0x405060ul, Pixel(pDst, 6, 1));
		Assert::AreEqual(0x405060ul, Pixel(pDst, 9, 4));
		Assert::AreEqual(0x777777ul, Pixel(pDst, 1, 1), L"left of the point");
		Assert::AreEqual(0x777777ul, Pixel(pDst, 10, 1), L"past the rectangle");
		Assert::AreEqual(0x777777ul, Pixel(pDst, 2, 5), L"below it");
		pDst->Release(); pTex->Release(); pBack->Release();
	}

	TEST_METHOD(RefusesLikeCopyRects)
	{
		IDirect3DSurface9* pBack = NULL;
		s_pDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBack);
		IDirect3DTexture9* pTex = NULL;
		s_pDevice->CreateTexture(16, 16, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_MANAGED, &pTex, NULL);
		IDirect3DSurface9* pDst = NULL;
		pTex->GetSurfaceLevel(0, &pDst);
		RECT outside = { 60, 0, 70, 4 }, fits = { 0, 0, 8, 8 }, big = { 0, 0, 20, 4 };
		POINT origin = { 0, 0 }, late = { 12, 12 };
		Assert::IsTrue(FAILED(C3CopyRenderTargetRect(pBack, &outside, pDst, &origin)));
		Assert::IsTrue(FAILED(C3CopyRenderTargetRect(pBack, &big, pDst, &origin)));
		Assert::IsTrue(FAILED(C3CopyRenderTargetRect(pBack, &fits, pDst, &late)));
		IDirect3DTexture9* p565 = NULL;
		Assert::AreEqual(S_OK, s_pDevice->CreateTexture(16, 16, 1, 0, D3DFMT_R5G6B5, D3DPOOL_MANAGED, &p565, NULL));
		IDirect3DSurface9* pOther = NULL;
		p565->GetSurfaceLevel(0, &pOther);
		Assert::IsTrue(FAILED(C3CopyRenderTargetRect(pBack, &fits, pOther, &origin)), L"two formats");
		Assert::IsTrue(FAILED(C3CopyRenderTargetRect(NULL, &fits, pDst, &origin)));
		pOther->Release(); p565->Release(); pDst->Release(); pTex->Release(); pBack->Release();
	}
};