#if !defined(AFX_ARCHITECT_H__745C9A2B_B920_4F41_9A23_CCA421B5166F__INCLUDED_)
#define AFX_ARCHITECT_H__745C9A2B_B920_4F41_9A23_CCA421B5166F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class CArchitectApp : public CWinApp
{
public:
	CArchitectApp();

	public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};

#endif
