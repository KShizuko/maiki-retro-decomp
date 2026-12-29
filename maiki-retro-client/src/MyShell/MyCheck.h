#if !defined(AFX_MYCHECK_H__2A2CC6D4_5479_4754_A9E3_1D533D17CD04__INCLUDED_)
#define AFX_MYCHECK_H__2A2CC6D4_5479_4754_A9E3_1D533D17CD04__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CMyCheck : public CButton
{
public:
	CMyCheck();
	
private:
	bool	m_bInJustNow;
	DWORD	m_dwInTime;
	char m_szTip[32];
	DWORD m_dwTipColor;
	struct MyCheckParameter 
	{
		UINT		m_uFrame ;
		char		m_strCheckID[64] ;
		CPoint		m_IntPoint ;
		BYTE		m_btType ;
		BYTE		m_btCurrent ;
		CRect m_ShowRect ;
		int m_nWidth ;
		int m_nHeight ;
		BOOL m_bStaticMode;
		DWORD m_dwStaticColor;
	} m_ChkPar ;

public:

	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

public:
	void ShowTip(int x, int y);
	void SetTipShow(char* szTip, DWORD dwColor = 0xffffff);
	void SetStaticMode( BOOL bStatic = true,DWORD dwColor=0xffffff);
	void SetCheckValue( BYTE btValue );
	BYTE GetCheckValue();
	void Show ( int x, int y);
	BOOL IsMouseFocus ();
	BOOL Init ( int xPos, int yPos, char *CheckID, BYTE btType );
	void ReInit(int xPos,int yPos);
	virtual ~CMyCheck();

protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);

	DECLARE_MESSAGE_MAP()
};

#endif
