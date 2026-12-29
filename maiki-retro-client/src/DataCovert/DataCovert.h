#if !defined(AFX_DATACOVERT_H__D650053E_615E_4356_A22B_419291561D06__INCLUDED_)
#define AFX_DATACOVERT_H__D650053E_615E_4356_A22B_419291561D06__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CDataCovertApp : public CWinApp
{
public:
	CDataCovertApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
