#ifndef C3_D3D9_H
#define C3_D3D9_H

#include <string.h>
#include <d3d9.h>

#define D3DTSS_MAGFILTER	((D3DTEXTURESTAGESTATETYPE) 16)
#define D3DTSS_MINFILTER	((D3DTEXTURESTAGESTATETYPE) 17)
#define D3DTSS_MIPFILTER	((D3DTEXTURESTAGESTATETYPE) 18)

#define D3DPRASTERCAPS_ANTIALIASEDGES	0x00001000L

inline HRESULT C3CopyRenderTargetRect ( IDirect3DSurface9* pSrc, const RECT* pRect, IDirect3DSurface9* pDst, const POINT* pPoint )
{
	if ( !pSrc || !pRect || !pDst || !pPoint )
		return D3DERR_INVALIDCALL;
	D3DSURFACE_DESC src, dst;
	if ( FAILED ( pSrc->GetDesc ( &src ) ) || FAILED ( pDst->GetDesc ( &dst ) ) || src.Format != dst.Format )
		return D3DERR_INVALIDCALL;
	UINT bpp = 0;
	switch ( src.Format )
	{
	case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: bpp = 2; break;
	case D3DFMT_X8R8G8B8: case D3DFMT_A8R8G8B8: bpp = 4; break;
	default: return D3DERR_INVALIDCALL;
	}
	const LONG w = pRect->right - pRect->left, h = pRect->bottom - pRect->top;
	if ( w <= 0 || h <= 0 || pRect->left < 0 || pRect->top < 0 || pRect->right > (LONG) src.Width || pRect->bottom > (LONG) src.Height
		|| pPoint->x < 0 || pPoint->y < 0 || pPoint->x + w > (LONG) dst.Width || pPoint->y + h > (LONG) dst.Height )
		return D3DERR_INVALIDCALL;
	IDirect3DDevice9* pDevice = NULL;
	if ( FAILED ( pSrc->GetDevice ( &pDevice ) ) )
		return D3DERR_INVALIDCALL;
	IDirect3DSurface9* pCopy = NULL;
	HRESULT hr = pDevice->CreateOffscreenPlainSurface ( src.Width, src.Height, src.Format, D3DPOOL_SYSTEMMEM, &pCopy, NULL );
	if ( SUCCEEDED ( hr ) )
		hr = pDevice->GetRenderTargetData ( pSrc, pCopy );
	if ( SUCCEEDED ( hr ) )
	{
		D3DLOCKED_RECT from, to;
		RECT target = { pPoint->x, pPoint->y, pPoint->x + w, pPoint->y + h };
		hr = pCopy->LockRect ( &from, pRect, D3DLOCK_READONLY );
		if ( SUCCEEDED ( hr ) )
		{
			hr = pDst->LockRect ( &to, &target, 0 );
			if ( SUCCEEDED ( hr ) )
			{
				for ( LONG y = 0; y < h; y++ )
					memcpy ( (BYTE*) to.pBits + y * to.Pitch, (const BYTE*) from.pBits + y * from.Pitch, w * bpp );
				pDst->UnlockRect ();
			}
			pCopy->UnlockRect ();
		}
	}
	if ( pCopy )
		pCopy->Release ();
	pDevice->Release ();
	return hr;
}
#endif
