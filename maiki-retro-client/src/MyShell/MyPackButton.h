#if !defined(AFX_PACKBUTTON_H__09937443_ADBD_4C9E_8331_EFF50D12A5F5__INCLUDED_)
#define AFX_PACKBUTTON_H__09937443_ADBD_4C9E_8331_EFF50D12A5F5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyButton.h"

class CMyPackButton : public CMyButton
{
public:
	CMyPackButton();
	
public:

public:

public:
	void Show(int x, int y);
	CPoint m_MoveInitPos;
	CPoint GetMovePos();
	CPoint m_MovePos;
	virtual ~CMyPackButton();

protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()
};

#endif
