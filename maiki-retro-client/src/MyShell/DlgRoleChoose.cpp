#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleChoose.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

CDlgRoleChoose::CDlgRoleChoose(CWnd* pParent )
	: CDialog(CDlgRoleChoose::IDD, pParent)
{
	m_bLoad = false ;
	m_bShow = false ;
	m_btRoleType = 0 ;	
	m_b1024 = false ;
}


void CDlgRoleChoose::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ROLECHOOSE_STA_DATA, m_RoleChooseDataSta ) ;
	DDX_Control(pDX, IDC_ROLECHOOSE_BTN_RETURN, m_RoleChooseReturnBtn);
	DDX_Control(pDX, IDC_ROLECHOOSE_BTN_OK, m_RoleChooseOkBtn);
	DDX_Control(pDX, IDC_BTN_HELP, m_HelpBtn);
}


BEGIN_MESSAGE_MAP(CDlgRoleChoose, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_ROLECHOOSE_BTN_RETURN, OnRolechooseBtnReturn)
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_ROLECHOOSE_BTN_OK, OnRolechooseBtnOk)
END_MESSAGE_MAP()

LRESULT CDlgRoleChoose::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{ 
			return true ;
		}
		else if ( wParam == 2 ) 
		{
			CDlgRoleChoose::OnRolechooseBtnReturn () ;
			return true ;
		}
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgRoleChoose::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgRoleChoose::OnInitDialog() 
{
	CDialog::OnInitDialog();

	if ( ! ( m_RoleChooseDataSta.Init ( 0, 0 ) ) ) 
		return false ;
	m_RoleChooseDataSta.SetFontColor ( 0xffffff ) ;

	if ( ! ( m_RoleChooseOkBtn.Init ( 0, 0, "Button20" ) ) )
		return false ;
	if ( ! ( m_RoleChooseReturnBtn.Init ( 0, 0, "Button14" ) ) )
		return false ;
	if ( ! ( m_HelpBtn.Init ( 0, 0, "Button15" ) ) )
		return false ;

	m_bLoad = true ;
	return TRUE;
}

void CDlgRoleChoose::Show()
{
	if ( m_bLoad && m_bShow )
	{
		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog2",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			if ( !m_b1024 )
				ShowAni->Show ( 0, 0, 0 );
			else
				ShowAni->Show ( 1, 0, 0 );
		}
		else
			return ;

		CMyPos pos ;
		if ( !m_b1024 )
		{
			pos.x = 400 ;
			pos.y = 350 ;
		}
		else
		{
			pos.x = 512 ;
			pos.y = 420 ;
		}
		m_ShowRole.Show ( m_btRoleType, pos, 160 ) ;

		switch ( m_btRoleType % 4 )
		{
		case 1:
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y,
									0xffffff,
									g_objGameDataSet.GetStr ( 10022 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 20,
									0xffffff,
									g_objGameDataSet.GetStr ( 10023 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 40,
									0xffffff,
									g_objGameDataSet.GetStr ( 10024 ) ) ;

			break ;
		case 0:
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y,
									0xffffff,
									g_objGameDataSet.GetStr ( 10025 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 20,
									0xffffff,
									g_objGameDataSet.GetStr ( 10026 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 40,
									0xffffff,
									g_objGameDataSet.GetStr ( 10027 ) ) ;
			break ;
		case 2:
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y,
									0xffffff,
									g_objGameDataSet.GetStr ( 10028 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 20,
									0xffffff,
									g_objGameDataSet.GetStr ( 10029 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 40,
									0xffffff,
									g_objGameDataSet.GetStr ( 10030 ) ) ;
			break ;
		case 3:
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y,
									0xffffff,
									g_objGameDataSet.GetStr ( 10031 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 20,
									0xffffff,
									g_objGameDataSet.GetStr ( 10032 ) ) ;
			CMyBitmap::ShowString ( m_RoleChooseDataSta.m_IntPoint.x,
									m_RoleChooseDataSta.m_IntPoint.y + 40,
									0xffffff,
									g_objGameDataSet.GetStr ( 10033 ) ) ;
			break ;
		}

		m_RoleChooseOkBtn.Show ( 0, 0 ) ;
		m_RoleChooseReturnBtn.Show ( 0, 0 ) ;
		m_HelpBtn.Show ( 0, 0 ) ;
	}
}

void CDlgRoleChoose::OnRolechooseBtnReturn() 
{
	DXPlaySound ( "Sound/BtnClick.wav" ) ;
	CDlgRoleChoose::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_EXIT ) ;	
}

void CDlgRoleChoose::CreateRole(BYTE btRoleType)
{
	LPARAM lParam = btRoleType ;
	CDlgRoleChoose::ShowWindow (SW_HIDE ) ;
	CDlgRoleChoose::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_ROLECHOOSE_CHOOSE, lParam ) ;
}

void CDlgRoleChoose::OnRolechooseBtnOk() 
{
	DXPlaySound ( "Sound/BtnClick.wav" ) ;
	
	CreateRole ( m_btRoleType ) ;	
	return ;
}

void CDlgRoleChoose::OnBtnHelp() 
{
	CDlgRoleChoose::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_HELPDLG_SHOW, DLG_ROLECHOOSE ) ;		
}

void CDlgRoleChoose::ReInit()
{
	m_RoleChooseDataSta.Init ( 0, 0 ) ;
	m_RoleChooseOkBtn.Init ( 0, 0, "Button20" ) ;
	m_RoleChooseReturnBtn.Init ( 0, 0, "Button14" ) ;
	m_HelpBtn.Init ( 0, 0, "Button15" ) ;
	m_b1024 = true ;
}
















