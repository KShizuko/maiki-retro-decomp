#if !defined(AFX_AUTOALLOC_H__D1ACB192_904A_4723_835D_541423CBAEB7__INCLUDED_)
#define AFX_AUTOALLOC_H__D1ACB192_904A_4723_835D_541423CBAEB7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

typedef struct
{
	DWORD dwForce;
	DWORD dwSpeed;
	DWORD dwHealth;
	DWORD dwSoul;
}FourAttribInfo; 

class CAutoAllot  
{
public:
	CAutoAllot();
	virtual ~CAutoAllot();
private:
	DWORD			m_dwLevelAmount;
	DWORD			m_dwProfessionalAmount;
	DWORD*			m_pdwProfessionalIndex;

private:
	void	BulidIndex();

public:
	BOOL	GetAllot(DWORD dwLevel, DWORD dwProfessional, FourAttribInfo& infoAttrib);
};

#endif
