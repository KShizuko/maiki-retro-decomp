#if !defined(AFX_3DSIMPLEOBSERVER_H__CDDC524D_FA5D_4E6C_ACA3_34FF2DE357B2__INCLUDED_)
#define AFX_3DSIMPLEOBSERVER_H__CDDC524D_FA5D_4E6C_ACA3_34FF2DE357B2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CMy3DSimpleObserverApp : public CWinApp
{
public:
	CMy3DSimpleObserverApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
