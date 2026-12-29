#if !defined(AFX_MYARRAY_H__04538BAC_0EF7_46EB_AAF7_9201677B5D10__INCLUDED_)
#define AFX_MYARRAY_H__04538BAC_0EF7_46EB_AAF7_9201677B5D10__INCLUDED_

#pragma warning( disable : 4786 ) 
#if _MSC_VER > 1000
#pragma once
#endif

#include "common.h"

template<class T, int SIZE, int HINT=0>
class CMyArray
{
public:
	CMyArray()	{}
	CMyArray(const T* buf, int nSize)		{ IF_OK(nSize && nSize<=SIZE) memcpy(m_set, buf, sizeof(T)*nSize); }

public:
	template<class E>
	T& operator [] (E nPos)	{ IF_NOT(nPos>=0 && nPos<SIZE) if(HINT) ::LogSave("★MyArray(%d)★",HINT); return m_set[nPos]; }
	template<class E>
	const T& operator [] (E nPos) const	{ IF_NOT(nPos>=0 && nPos<SIZE) if(HINT) ::LogSave("★MyArray(%d)★",HINT); return m_set[nPos]; }
public:
	operator char* ()			{ return (char*)m_set; }

protected:
	T	m_set[SIZE];
};

#define	MY_ARRAY2(T,CX,CY,H)		CMyArray<CMyArray<T, CY, (H)+1>, CX, H>

#define	MY_ARRAY3(T,CX,CY,CZ,H)		CMyArray<MY_ARRAY2(T, CY,CZ, (H)+1), CX, H>

#endif
