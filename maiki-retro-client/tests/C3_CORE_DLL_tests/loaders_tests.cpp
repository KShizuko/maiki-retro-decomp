#include "CppUnitTest.h"
#include "d3dx8.h"
#include <wincodec.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
    HWND               g_hWnd = NULL;
    LPDIRECT3D9        g_pD3D = NULL;
    LPDIRECT3DDEVICE9  g_pDevice = NULL;
    wchar_t            g_szNoDevice[128] = L"";

    LPDIRECT3DDEVICE9 Device()
    {
        if (!g_pDevice)
            Assert::Fail(g_szNoDevice);
        return g_pDevice;
    }

    void Put16(std::vector<BYTE>& b, WORD v) { b.push_back((BYTE) v); b.push_back((BYTE) (v >> 8)); }
    void Put32(std::vector<BYTE>& b, DWORD v) { for (int i = 0; i < 4; i++) b.push_back((BYTE) (v >> (8 * i))); }

    std::vector<BYTE> DdsHeader(UINT w, UINT h, DWORD fourCC, DWORD bits, DWORD rm, DWORD gm, DWORD bm, DWORD am)
    {
        std::vector<BYTE> b;
        Put32(b, 0x20534444);
        Put32(b, 124);
        Put32(b, 0x1 | 0x2 | 0x4 | 0x1000);
        Put32(b, h);
        Put32(b, w);
        Put32(b, 0);
        Put32(b, 0);
        Put32(b, 0);
        for (int i = 0; i < 11; i++) Put32(b, 0);
        Put32(b, 32);
        Put32(b, fourCC ? 0x4 : (0x40 | (am ? 0x1 : 0)));
        Put32(b, fourCC);
        Put32(b, bits);
        Put32(b, rm); Put32(b, gm); Put32(b, bm); Put32(b, am);
        Put32(b, 0x1000);
        for (int i = 0; i < 4; i++) Put32(b, 0);
        return b;
    }

    void DxtColourBlock(std::vector<BYTE>& b)
    {
        Put16(b, 0xF800);
        Put16(b, 0x001F);
        Put32(b, 0xE4E4E4E4);
    }
    const DWORD kDxtRow[4] = { 0xFFFF0000, 0xFF0000FF, 0xFFAA0055, 0xFF5500AA };

    std::vector<BYTE> Bmp(UINT w, UINT h, UINT bits, const DWORD* px)
    {
        const UINT bytes = bits / 8, pitch = (w * bytes + 3) & ~3u;
        std::vector<BYTE> b;
        b.push_back('B'); b.push_back('M');
        Put32(b, 54 + pitch * h); Put32(b, 0); Put32(b, 54);
        Put32(b, 40); Put32(b, w); Put32(b, h); Put16(b, 1); Put16(b, (WORD) bits); Put32(b, 0); Put32(b, pitch * h);
        Put32(b, 2835); Put32(b, 2835); Put32(b, 0); Put32(b, 0);
        for (UINT y = 0; y < h; y++)
        {
            const DWORD* row = px + (size_t) (h - 1 - y) * w;
            UINT n = 0;
            for (UINT x = 0; x < w; x++)
            {
                b.push_back((BYTE) row[x]); b.push_back((BYTE) (row[x] >> 8)); b.push_back((BYTE) (row[x] >> 16));
                if (bytes == 4) b.push_back((BYTE) (row[x] >> 24));
                n += bytes;
            }
            for (; n < pitch; n++) b.push_back(0);
        }
        return b;
    }

    struct Loaded
    {
        HRESULT hr;
        LPDIRECT3DTEXTURE9 tex;
        D3DXIMAGE_INFO info;
    };

    Loaded Load(const std::vector<BYTE>& data, UINT mips, D3DCOLOR key = 0)
    {
        Loaded r;
        r.tex = NULL;
        memset(&r.info, 0xCD, sizeof(r.info));
        r.hr = D3DXCreateTextureFromFileInMemoryEx(Device(), &data[0], (UINT) data.size(), D3DX_DEFAULT, D3DX_DEFAULT, mips, 0,
                                                   D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_FILTER_LINEAR, D3DX_FILTER_LINEAR, key,
                                                   &r.info, NULL, &r.tex);
        return r;
    }

    D3DFORMAT LevelFormat(LPDIRECT3DTEXTURE9 tex, UINT level, UINT* pW = NULL, UINT* pH = NULL)
    {
        D3DSURFACE_DESC d;
        Assert::IsTrue(SUCCEEDED(tex->GetLevelDesc(level, &d)));
        if (pW) *pW = d.Width;
        if (pH) *pH = d.Height;
        return d.Format;
    }

    DWORD Pixel32(LPDIRECT3DTEXTURE9 tex, UINT level, UINT x, UINT y)
    {
        D3DLOCKED_RECT lr;
        Assert::IsTrue(SUCCEEDED(tex->LockRect(level, &lr, NULL, D3DLOCK_READONLY)));
        const DWORD v = *(const DWORD*) ((const BYTE*) lr.pBits + (size_t) y * lr.Pitch + (size_t) x * 4);
        tex->UnlockRect(level);
        return v;
    }

    void Release(Loaded& r)
    {
        if (r.tex) r.tex->Release();
        r.tex = NULL;
    }
}

TEST_CLASS(loaders)
{
public:
    TEST_CLASS_INITIALIZE(CreateDevice)
    {
        g_hWnd = CreateWindowA("STATIC", "loaders_tests", WS_POPUP, 0, 0, 16, 16, NULL, NULL, GetModuleHandleA(NULL), NULL);
        g_pD3D = Direct3DCreate9(D3D_SDK_VERSION);
        if (!g_hWnd || !g_pD3D)
        {
            wcscpy_s(g_szNoDevice, L"no window or no Direct3D 9 on this machine");
            return;
        }
        D3DPRESENT_PARAMETERS pp;
        ZeroMemory(&pp, sizeof(pp));
        pp.Windowed = TRUE;
        pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        pp.BackBufferFormat = D3DFMT_UNKNOWN;
        pp.BackBufferWidth = 16;
        pp.BackBufferHeight = 16;
        pp.hDeviceWindow = g_hWnd;
        HRESULT hr = g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, g_hWnd,
                                          D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &pp, &g_pDevice);
        if (FAILED(hr))
        {
            g_pDevice = NULL;
            swprintf_s(g_szNoDevice, L"no Direct3D 9 HAL device on this machine (CreateDevice %08X)", (unsigned) hr);
        }
    }

    TEST_CLASS_CLEANUP(DestroyDevice)
    {
        if (g_pDevice) g_pDevice->Release();
        if (g_pD3D) g_pD3D->Release();
        if (g_hWnd) DestroyWindow(g_hWnd);
        g_pDevice = NULL; g_pD3D = NULL; g_hWnd = NULL;
    }

    TEST_METHOD(DdsDxtOneLevelPassesThrough)
    {
        std::vector<BYTE> f = DdsHeader(8, 8, D3DFMT_DXT1, 0, 0, 0, 0, 0);
        const size_t data = f.size();
        for (int i = 0; i < 4; i++) DxtColourBlock(f);
        Loaded r = Load(f, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((DWORD) 1, r.tex->GetLevelCount());
        Assert::AreEqual((int) D3DFMT_DXT1, (int) LevelFormat(r.tex, 0));
        D3DLOCKED_RECT lr;
        Assert::IsTrue(SUCCEEDED(r.tex->LockRect(0, &lr, NULL, D3DLOCK_READONLY)));
        Assert::AreEqual(0, memcmp(lr.pBits, &f[data], 16));
        Assert::AreEqual(0, memcmp((const BYTE*) lr.pBits + lr.Pitch, &f[data + 16], 16));
        r.tex->UnlockRect(0);
        Assert::AreEqual(8u, r.info.Width);
        Assert::AreEqual(8u, r.info.Height);
        Assert::AreEqual(1u, r.info.Depth);
        Assert::AreEqual(1u, r.info.MipLevels);
        Assert::AreEqual((int) D3DFMT_DXT1, (int) r.info.Format);
        Assert::AreEqual((int) D3DRTYPE_TEXTURE, (int) r.info.ResourceType);
        Assert::AreEqual((int) D3DXIFF_DDS, (int) r.info.ImageFileFormat);
        Release(r);
    }

    TEST_METHOD(DdsDxtOffTheGridIsPadded)
    {
        std::vector<BYTE> f = DdsHeader(1, 1, D3DFMT_DXT3, 0, 0, 0, 0, 0);
        const size_t data = f.size();
        for (int i = 0; i < 16; i++) f.push_back((BYTE) (0x11 * (i + 1)));
        Loaded r = Load(f, 1);
        Assert::AreEqual(S_OK, r.hr);
        D3DSURFACE_DESC d;
        Assert::IsTrue(SUCCEEDED(r.tex->GetLevelDesc(0, &d)));
        Assert::AreEqual(4u, d.Width);
        Assert::AreEqual(4u, d.Height);
        Assert::AreEqual((int) D3DFMT_DXT3, (int) d.Format);
        D3DLOCKED_RECT lr;
        Assert::IsTrue(SUCCEEDED(r.tex->LockRect(0, &lr, NULL, D3DLOCK_READONLY)));
        Assert::AreEqual(0, memcmp(lr.pBits, &f[data], 16));
        r.tex->UnlockRect(0);
        Assert::AreEqual(1u, r.info.Width);
        Assert::AreEqual(1u, r.info.Height);
        Release(r);
    }

    TEST_METHOD(OversizedHeaderIsRefused)
    {
        std::vector<BYTE> f = DdsHeader(65536, 65536, D3DFMT_DXT1, 0, 0, 0, 0, 0);
        for (int i = 0; i < 4; i++) DxtColourBlock(f);
        Loaded r = Load(f, 1);
        Assert::IsTrue(FAILED(r.hr));
        Assert::IsNull(r.tex);
        std::vector<BYTE> g = DdsHeader(8, 8, D3DFMT_DXT1, 0, 0, 0, 0, 0);
        g[28] = 17;
        for (int i = 0; i < 4; i++) DxtColourBlock(g);
        r = Load(g, 1);
        Assert::IsTrue(FAILED(r.hr));
        Assert::IsNull(r.tex);
    }
    TEST_METHOD(DdsDxtAskedMoreLevelsIsDecoded)
    {
        std::vector<BYTE> f = DdsHeader(8, 8, D3DFMT_DXT3, 0, 0, 0, 0, 0);
        for (int i = 0; i < 4; i++)
        {
            for (int k = 0; k < 8; k++) f.push_back(0x8F);
            DxtColourBlock(f);
        }
        Loaded r = Load(f, 3);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((DWORD) 3, r.tex->GetLevelCount());
        Assert::AreEqual((int) D3DFMT_A8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((int) D3DFMT_DXT3, (int) r.info.Format);
        for (UINT x = 0; x < 4; x++)
        {
            const DWORD a = (x & 1) ? 0x88000000 : 0xFF000000;
            Assert::AreEqual((kDxtRow[x] & 0x00FFFFFF) | a, Pixel32(r.tex, 0, x, 1));
        }
        const DWORD e = (((0xFF + 0x88 + 0xFF + 0x88 + 2) >> 2) << 24) | (((0xFF + 0 + 0xFF + 0 + 2) >> 2) << 16) |
                        (((0 + 0xFF + 0 + 0xFF + 2) >> 2));
        Assert::AreEqual(e, Pixel32(r.tex, 1, 0, 0));
        UINT w2 = 0, h2 = 0;
        LevelFormat(r.tex, 2, &w2, &h2);
        Assert::AreEqual(2u, w2);
        Assert::AreEqual(2u, h2);
        Release(r);
    }

    TEST_METHOD(DdsA8R8G8B8)
    {
        std::vector<BYTE> f = DdsHeader(2, 2, 0, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
        const DWORD px[4] = { 0x80102030, 0xFF405060, 0x00708090, 0x12A0B0C0 };
        for (int i = 0; i < 4; i++) Put32(f, px[i]);
        Loaded r = Load(f, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_A8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual(px[1], Pixel32(r.tex, 0, 1, 0));
        Assert::AreEqual(px[2], Pixel32(r.tex, 0, 0, 1));
        Assert::AreEqual((int) D3DFMT_A8R8G8B8, (int) r.info.Format);
        Release(r);
    }

    TEST_METHOD(TgaUncompressed)
    {
        std::vector<BYTE> t;
        BYTE hdr[18] = { 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 2, 0, 32, 0x08 };
        t.assign(hdr, hdr + 18);
        const DWORD fileOrder[4] = { 0x40112233, 0x80445566, 0xC0778899, 0xFFAABBCC };
        for (int i = 0; i < 4; i++) Put32(t, fileOrder[i]);
        Loaded r = Load(t, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_A8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual(fileOrder[2], Pixel32(r.tex, 0, 0, 0));
        Assert::AreEqual(fileOrder[1], Pixel32(r.tex, 0, 1, 1));
        Assert::AreEqual((int) D3DXIFF_TGA, (int) r.info.ImageFileFormat);
        Release(r);
        BYTE hdr24[18] = { 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1, 0, 24, 0x20 };
        t.assign(hdr24, hdr24 + 18);
        const BYTE bgr[6] = { 0x33, 0x22, 0x11, 0x66, 0x55, 0x44 };
        t.insert(t.end(), bgr, bgr + 6);
        r = Load(t, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((int) D3DFMT_R8G8B8, (int) r.info.Format);
        Assert::AreEqual((DWORD) 0x00112233, Pixel32(r.tex, 0, 0, 0) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x00445566, Pixel32(r.tex, 0, 1, 0) & 0x00FFFFFF);
        Release(r);
    }

    TEST_METHOD(TgaRunLength)
    {
        BYTE hdr[18] = { 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 1, 0, 24, 0x20 };
        std::vector<BYTE> t(hdr, hdr + 18);
        const BYTE packets[] = { 0x82, 0x01, 0x02, 0x03,
                                 0x00, 0x0A, 0x0B, 0x0C };
        t.insert(t.end(), packets, packets + sizeof(packets));
        Loaded r = Load(t, 1);
        Assert::AreEqual(S_OK, r.hr);
        for (UINT x = 0; x < 3; x++)
            Assert::AreEqual((DWORD) 0x00030201, Pixel32(r.tex, 0, x, 0) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x000C0B0A, Pixel32(r.tex, 0, 3, 0) & 0x00FFFFFF);
        Release(r);
    }

    TEST_METHOD(BmpUncompressed)
    {
        const DWORD px[6] = { 0xFF102030, 0xFF405060, 0xFF708090, 0xFFA0B0C0, 0xFFD0E0F0, 0xFF010203 };
        Loaded r = Load(Bmp(3, 2, 24, px), 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((int) D3DFMT_R8G8B8, (int) r.info.Format);
        Assert::AreEqual((int) D3DXIFF_BMP, (int) r.info.ImageFileFormat);
        Assert::AreEqual(3u, r.info.Width);
        Assert::AreEqual(px[0] & 0x00FFFFFF, Pixel32(r.tex, 0, 0, 0) & 0x00FFFFFF);
        Assert::AreEqual(px[5] & 0x00FFFFFF, Pixel32(r.tex, 0, 2, 1) & 0x00FFFFFF);
        Release(r);
        const DWORD px32[4] = { 0x10203040, 0x50607080, 0x90A0B0C0, 0xD0E0F000 };
        r = Load(Bmp(2, 2, 32, px32), 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) r.info.Format);
        Assert::AreEqual(px32[3] & 0x00FFFFFF, Pixel32(r.tex, 0, 1, 1) & 0x00FFFFFF);
        Release(r);
    }

    TEST_METHOD(BmpRle8)
    {
        std::vector<BYTE> b;
        const BYTE rle[] = { 4, 1,
                             0, 0,
                             0, 3, 2, 1, 2, 0,
                             1, 0,
                             0, 1 };
        const UINT colours = 3, off = 54 + colours * 4;
        b.push_back('B'); b.push_back('M');
        Put32(b, off + sizeof(rle)); Put32(b, 0); Put32(b, off);
        Put32(b, 40); Put32(b, 4); Put32(b, 2); Put16(b, 1); Put16(b, 8); Put32(b, 1); Put32(b, sizeof(rle));
        Put32(b, 0); Put32(b, 0); Put32(b, colours); Put32(b, 0);
        Put32(b, 0x00102030); Put32(b, 0x00405060); Put32(b, 0x00708090);
        b.insert(b.end(), rle, rle + sizeof(rle));
        Loaded r = Load(b, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_P8, (int) r.info.Format);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        for (UINT x = 0; x < 4; x++)
            Assert::AreEqual((DWORD) 0x00405060, Pixel32(r.tex, 0, x, 1) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x00708090, Pixel32(r.tex, 0, 0, 0) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x00405060, Pixel32(r.tex, 0, 1, 0) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x00708090, Pixel32(r.tex, 0, 2, 0) & 0x00FFFFFF);
        Assert::AreEqual((DWORD) 0x00102030, Pixel32(r.tex, 0, 3, 0) & 0x00FFFFFF);
        Release(r);
    }

    TEST_METHOD(JpegThroughWic)
    {
        const HRESULT hrCom = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
        IWICImagingFactory* pF = NULL;
        Assert::IsTrue(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory, (void**) &pF)));
        IStream* pS = NULL;
        Assert::IsTrue(SUCCEEDED(CreateStreamOnHGlobal(NULL, TRUE, &pS)));
        IWICBitmapEncoder* pE = NULL;
        Assert::IsTrue(SUCCEEDED(pF->CreateEncoder(GUID_ContainerFormatJpeg, NULL, &pE)));
        Assert::IsTrue(SUCCEEDED(pE->Initialize(pS, WICBitmapEncoderNoCache)));
        IWICBitmapFrameEncode* pFr = NULL;
        Assert::IsTrue(SUCCEEDED(pE->CreateNewFrame(&pFr, NULL)));
        Assert::IsTrue(SUCCEEDED(pFr->Initialize(NULL)));
        Assert::IsTrue(SUCCEEDED(pFr->SetSize(16, 16)));
        WICPixelFormatGUID fmt = GUID_WICPixelFormat24bppBGR;
        Assert::IsTrue(SUCCEEDED(pFr->SetPixelFormat(&fmt)));
        BYTE px[16 * 16 * 3];
        for (int i = 0; i < 16 * 16; i++) { px[i * 3] = 0x40; px[i * 3 + 1] = 0x80; px[i * 3 + 2] = 0xC0; }
        Assert::IsTrue(SUCCEEDED(pFr->WritePixels(16, 16 * 3, sizeof(px), px)));
        Assert::IsTrue(SUCCEEDED(pFr->Commit()));
        Assert::IsTrue(SUCCEEDED(pE->Commit()));
        HGLOBAL hg = NULL;
        Assert::IsTrue(SUCCEEDED(GetHGlobalFromStream(pS, &hg)));
        STATSTG st;
        pS->Stat(&st, STATFLAG_NONAME);
        std::vector<BYTE> j((size_t) st.cbSize.QuadPart);
        memcpy(&j[0], GlobalLock(hg), j.size());
        GlobalUnlock(hg);
        pFr->Release(); pE->Release(); pS->Release(); pF->Release();
        Loaded r = Load(j, 1);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DXIFF_JPG, (int) r.info.ImageFileFormat);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        const DWORD c = Pixel32(r.tex, 0, 8, 8);
        Assert::IsTrue(abs((int) ((c >> 16) & 0xFF) - 0xC0) <= 4 && abs((int) ((c >> 8) & 0xFF) - 0x80) <= 4 && abs((int) (c & 0xFF) - 0x40) <= 4);
        Release(r);
        if (SUCCEEDED(hrCom)) CoUninitialize();
    }

    TEST_METHOD(ColourKey)
    {
        const DWORD px[4] = { 0xFF000000, 0xFF123456, 0xFFFF00FF, 0xFF000000 };
        Loaded r = Load(Bmp(2, 2, 24, px), 1, 0);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_X8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((DWORD) 0, Pixel32(r.tex, 0, 0, 0) & 0x00FFFFFF);
        Release(r);
        r = Load(Bmp(2, 2, 24, px), 1, 0xFFFF00FF);
        Assert::AreEqual(S_OK, r.hr);
        Assert::AreEqual((int) D3DFMT_A8R8G8B8, (int) LevelFormat(r.tex, 0));
        Assert::AreEqual((DWORD) 0x00000000, Pixel32(r.tex, 0, 0, 1));
        Assert::AreEqual((DWORD) 0xFF000000, Pixel32(r.tex, 0, 0, 0));
        Assert::AreEqual((DWORD) 0xFF123456, Pixel32(r.tex, 0, 1, 0));
        Release(r);
    }

    TEST_METHOD(DdsA8B8G8R8IsRefused)
    {
        std::vector<BYTE> f = DdsHeader(2, 2, 0, 32, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
        for (int i = 0; i < 4; i++) Put32(f, 0x80102030);
        Loaded r = Load(f, 1);
        Assert::AreEqual((HRESULT) 0x88760B59, r.hr);
        Assert::IsTrue(r.tex == NULL);
    }

    TEST_METHOD(UnreadableData)
    {
        std::vector<BYTE> g(64, 0x5A);
        Loaded r = Load(g, 1);
        Assert::AreEqual((HRESULT) 0x88760B59, r.hr);
        Assert::IsTrue(r.tex == NULL);
        LPDIRECT3DTEXTURE9 t = NULL;
        Assert::AreEqual(D3DERR_INVALIDCALL, D3DXCreateTextureFromFileInMemoryEx(NULL, &g[0], 64, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0,
                         D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_FILTER_LINEAR, D3DX_FILTER_LINEAR, 0, NULL, NULL, &t));
    }

    TEST_METHOD(FromFile)
    {
        char dir[MAX_PATH], path[MAX_PATH];
        GetTempPathA(MAX_PATH, dir);
        sprintf_s(path, "%sC3_CORE_DLL_tests_%lu.bmp", dir, GetCurrentProcessId());
        const DWORD px[4] = { 0xFF102030, 0xFF405060, 0xFF708090, 0xFFA0B0C0 };
        std::vector<BYTE> b = Bmp(2, 2, 24, px);
        FILE* f = fopen(path, "wb");
        Assert::IsTrue(f != NULL);
        fwrite(&b[0], 1, b.size(), f);
        fclose(f);
        LPDIRECT3DTEXTURE9 t = NULL;
        D3DXIMAGE_INFO info;
        HRESULT hr = D3DXCreateTextureFromFileEx(Device(), path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
                                                 D3DX_FILTER_LINEAR, D3DX_FILTER_LINEAR, 0, &info, NULL, &t);
        DeleteFileA(path);
        Assert::AreEqual(S_OK, hr);
        Assert::AreEqual(2u, info.Width);
        Assert::AreEqual(px[3] & 0x00FFFFFF, Pixel32(t, 0, 1, 1) & 0x00FFFFFF);
        t->Release();
        t = NULL;
        Assert::IsTrue(FAILED(D3DXCreateTextureFromFileEx(Device(), path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_UNKNOWN,
                                                          D3DPOOL_MANAGED, D3DX_FILTER_LINEAR, D3DX_FILTER_LINEAR, 0, NULL, NULL, &t)));
    }

    TEST_METHOD(CreateTexture)
    {
        LPDIRECT3DTEXTURE9 t = NULL;
        Assert::AreEqual(S_OK, D3DXCreateTexture(Device(), 32, 32, 1, 0, D3DFMT_A4R4G4B4, D3DPOOL_MANAGED, &t));
        Assert::AreEqual((DWORD) 1, t->GetLevelCount());
        UINT w = 0, h = 0;
        Assert::AreEqual((int) D3DFMT_A4R4G4B4, (int) LevelFormat(t, 0, &w, &h));
        Assert::AreEqual(32u, w);
        t->Release();
        t = NULL;
        Assert::AreEqual(S_OK, D3DXCreateTexture(Device(), D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &t));
        LevelFormat(t, 0, &w, &h);
        Assert::AreEqual(256u, w);
        Assert::AreEqual(256u, h);
        Assert::AreEqual((DWORD) 9, t->GetLevelCount());
        t->Release();
    }
};
