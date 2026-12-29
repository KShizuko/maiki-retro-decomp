#include "stdafx.h"
#include "Puzzle.h"
#include "NewPuzzle.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CNewPuzzle::CNewPuzzle(CWnd* pParent )
	: CDialog(CNewPuzzle::IDD, pParent)
{
	m_strH = _T("");
	m_strW = _T("");
}


void CNewPuzzle::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_H, m_strH);
	DDX_Text(pDX, IDC_EDIT_W, m_strW);
}


BEGIN_MESSAGE_MAP(CNewPuzzle, CDialog)
	ON_EN_CHANGE(IDC_EDIT_H, OnChangeEditH)
END_MESSAGE_MAP()

void CNewPuzzle::OnChangeEditH() 
{
}
