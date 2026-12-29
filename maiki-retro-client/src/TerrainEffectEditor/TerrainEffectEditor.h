#if !defined(AFX_TERRAINEFFECTEDITOR_H__1FF19AB6_6F5E_49FE_AD5C_98EDECB66432__INCLUDED_)
#define AFX_TERRAINEFFECTEDITOR_H__1FF19AB6_6F5E_49FE_AD5C_98EDECB66432__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CTerrainEffectEditorApp : public CWinApp
{
public:
	CTerrainEffectEditorApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
