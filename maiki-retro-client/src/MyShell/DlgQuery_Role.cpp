#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Role.h"

#include "Hero.h"
#include "3dRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQuery_Role::CDlgQuery_Role(CWnd* pParent )
	: CDialog(CDlgQuery_Role::IDD, pParent)
{
	m_DlgPnt = CPoint ( 0, 0 ) ;
}


void CDlgQuery_Role::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_POTENTIAL, m_StaPotential);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_STA_STRONG, m_StaStrong);
	DDX_Control(pDX, IDC_STA_SMART, m_StaSmart);
	DDX_Control(pDX, IDC_STA_PK, m_StaPk);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_HA, m_StaHa);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_FAMOR, m_StaFamor);
	DDX_Control(pDX, IDC_STA_ENERGY, m_StaEnergy);
}


BEGIN_MESSAGE_MAP(CDlgQuery_Role, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

HBRUSH CDlgQuery_Role::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgQuery_Role::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgQuery_Role::GetWindowRect ( rect ) ;

	m_StaEnergy.Init(rect.left,rect.top);
	m_StaFamor.Init(rect.left,rect.top);
	m_StaFere.Init(rect.left,rect.top);
	m_StaTitle.Init(rect.left,rect.top);

	m_StaHa.Init(rect.left,rect.top);
	m_StaLev.Init(rect.left,rect.top);
	m_StaPk.Init(rect.left,rect.top);
	m_StaSmart.Init(rect.left,rect.top);
	m_StaStrong.Init(rect.left,rect.top);
	m_StaPotential.Init(rect.left,rect.top);

	return TRUE;
}

void CDlgQuery_Role::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	m_DlgPnt.x = x ;
	m_DlgPnt.y = y ;	
}

void CDlgQuery_Role::Show( int xPos, int yPos )
{
	CDlgQuery_Role::SetRoleInfo();
	m_StaEnergy.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaHa.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaSmart.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaStrong.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);

	m_StaLev.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaPk.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFere.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFamor.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaPotential.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);

}

LRESULT CDlgQuery_Role::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2)
			return true ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Role::SetRoleInfo () 
{
	char strText[64] ;	
	
	itoa( g_objHero.GetLev (), strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;

	m_StaFamor.SetWindowText( g_objHero.GetProfessionalName(g_objHero.GetProfession())) ;

	itoa( g_objHero.GetPk(), strText, 10);
	m_StaPk.SetWindowText ( strText) ;

	m_StaFere.SetWindowText ( g_objHero.GetMate () ) ;
	
	m_StaTitle.SetWindowText((char*)g_obj3DRoleData.GetNobilityTitle(g_objHero.GetNobilityRank()));
		
	itoa( g_objHero.GetHealth(),strText,10);
	m_StaHa.SetWindowText( strText);

	itoa( g_objHero.GetForce(),strText,10);
	m_StaStrong.SetWindowText(strText);

	itoa( g_objHero.GetSoul(),strText,10);
	m_StaEnergy.SetWindowText(strText);

	itoa( g_objHero.GetSpeed(), strText, 10);
	m_StaSmart.SetWindowText(strText);

	itoa(g_objHero.GetPotential(),strText,10);
	m_StaPotential.SetWindowText(strText);
}

void CDlgQuery_Role::OnMouseMove(UINT nFlags, CPoint point) 
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ;
	CDlgQuery_Role::GetParent()->PostMessage(WM_MOUSEMOVE,nFlags,lParam);
	
	CDialog::OnMouseMove(nFlags, point);
}
