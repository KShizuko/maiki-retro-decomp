#if !defined(AFX_PUZZLE_H__286CDA07_F502_4AB1_A390_22C4F082E919__INCLUDED_)
#define AFX_PUZZLE_H__286CDA07_F502_4AB1_A390_22C4F082E919__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CPuzzleApp : public CWinApp
{
public:
	CPuzzleApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
