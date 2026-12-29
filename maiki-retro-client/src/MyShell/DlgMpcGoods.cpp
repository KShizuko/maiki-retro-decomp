#include "stdafx.h"
#include "MyShell.h"
#include "DlgMpcGoods.h"

#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int		MPCGOODS_PAGE_AMOUNT = 40 ;

CDlgMpcGoods::CDlgMpcGoods(CWnd* pParent )
	: CDialog(CDlgMpcGoods::IDD, pParent)
{
	m_bShow = false ;
	m_Pnt = CPoint ( 0, 0 ) ;
	m_fFrameStep = 0.0f ;
	m_nFrameMode = 0 ;
	m_nPntX = 0 ;
	m_nPickUpItemID = 0 ;
	m_PickUpMousePnt = CPoint ( 0, 0 );
	m_nPickUpItemPosition = 0 ;
	m_btCurPage = 0 ;
}


void CDlgMpcGoods::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MPCGOODS_STONEBOX, m_MpcStonesGri);
	DDX_Control(pDX, IDC_CHK_STONES, m_ChkStones);
	DDX_Control(pDX, IDC_CHK_GOODS, m_ChkGoods);
	DDX_Control(pDX, IDC_MPCGOODS_GOODBOX, m_MpcGoodsGri);
	DDX_Control(pDX, IDC_MPCGOODS_STA_MONEY, m_MpcGoodsMoneySta);
	DDX_Control(pDX, IDC_MPCGOODS_BTN_CLOSE, m_MpcGoodsCloseBtn);
	DDX_Control(pDX, IDC_MPCGOODS_BTN_MONEY, m_MpcGoodsMoneyBtn);
}


BEGIN_MESSAGE_MAP(CDlgMpcGoods, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_MPCGOODS_BTN_CLOSE, OnMpcgoodsBtnClose)
	ON_BN_CLICKED(IDC_MPCGOODS_BTN_MONEY, OnMpcgoodsBtnMoney)
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_CHK_GOODS, OnChkGoods)
	ON_BN_CLICKED(IDC_CHK_STONES, OnChkStones)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_SETCURSOR()
END_MESSAGE_MAP()

LRESULT CDlgMpcGoods::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam == false )
		{
			DXPlaySound ( "Sound/window_close.wav" ) ;
			CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_CLOSE ) ;
		}
		else
		{
			m_dwLastShowTime = TimeGet() ;
			m_nFrameMode = 1 ;
			CRect rect ;
			CDlgMpcGoods::GetWindowRect( rect ) ;
			m_nPntX = _SCR_WIDTH ;
			m_MpcGoodsGri.EnableWindow(false);
			m_MpcStonesGri.EnableWindow(false);
			
			DXPlaySound ( "Sound/Open.wav" ) ;
			CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, ON_RSIDEDLG_OPEN ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if (wParam == 2)
		{
			CDlgMpcGoods::OnMpcgoodsBtnClose();
			return true;
		}
	}

	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case ON_MSGDLG_IMAGE:
			{
				m_nMouseMovePosition = lParam ;
				CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, ON_MSGDLG_GOODS, DLG_EQUIP ) ;
			}
			break ;
		default:
			break ;
		}
	}
	
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgMpcGoods::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgMpcGoods::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect ;
	CDlgMpcGoods::GetWindowRect ( rect ) ;
	m_fFrameStep = ( float ) (rect.Width ()+100) / DLG_FRAME_AMOUNT ;

	m_MpcGoodsGri.Init ( rect.left, rect.top, 5, 8, DLG_MPCGOODS );
	m_MpcStonesGri.Init ( rect.left, rect.top, 5, 8, DLG_STONEGOODS0 );
	m_MpcStonesGri.EnableWindow(false);
	
	m_MpcGoodsMoneySta.Init( rect.left, rect.top );
	m_MpcGoodsMoneySta.SetFontColor( 0xffffff ) ;

	m_MpcGoodsCloseBtn.Init ( rect.left, rect.top, "Button540" );
	m_MpcGoodsMoneyBtn.Init ( rect.left, rect.top, "Button120" );

	m_ChkStones.Init(rect.left,rect.top,"Button122",2);
	m_ChkGoods.Init(rect.left,rect.top,"Button121",2);
	m_ChkGoods.SetCheckValue(1);
	m_ChkStones.SetCheckValue(0);
	
	m_MpcGoodsMoneyBtn.SetTipShow ((char*)g_objGameDataSet.GetStr(10753));
	m_ChkGoods.SetTipShow((char*)g_objGameDataSet.GetStr(10742));
	m_ChkStones.SetTipShow((char*)g_objGameDataSet.GetStr(10743));

	return TRUE;
}

void CDlgMpcGoods::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_nPntX = x ;
	m_Pnt.y = y ;
	
}

void CDlgMpcGoods::Show()
{
	if ( m_bShow )
	{
		if ( m_nFrameMode != 0 )
		{
			if ( TimeGet() - m_dwLastShowTime <= 300 )
			{	
				m_Pnt.x = m_nPntX - ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep;
			}
			else
			{
				CRect rect ;
				CDlgMpcGoods::GetWindowRect( rect ) ;
				m_Pnt.x = _SCR_WIDTH -  rect.Width()-100;
				m_nFrameMode = 0 ;
				if (m_ChkGoods.GetCheckValue() ==1 ) 
					m_MpcGoodsGri.EnableWindow();
				else if (m_ChkStones.GetCheckValue() == 1) 
					m_MpcStonesGri.EnableWindow();
			}
		}

		CAni* ShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
													  "Dialog12",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y );
			ShowAni->Show ( 1, m_Pnt.x + 256, m_Pnt.y );
			ShowAni->Show ( 2, m_Pnt.x + 256, m_Pnt.y + 128);
		}
		else
			return ;

		if (m_MpcGoodsGri.IsWindowEnabled())
			m_MpcGoodsGri.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_MpcStonesGri.IsWindowEnabled())
			m_MpcStonesGri.Show(m_Pnt.x, m_Pnt.y);
		static DWORD dwShowTimes = 0;

		if ((++dwShowTimes)%32 == 1)
		{
			char szMsg[256] = "";
			sprintf(szMsg, "%u", g_objHero.GetMoney());
			m_MpcGoodsMoneySta.SetWindowText (szMsg) ;
		}

		m_MpcGoodsMoneySta.Show( m_Pnt.x, m_Pnt.y ) ;

		m_MpcGoodsCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcGoodsMoneyBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkStones.Show(m_Pnt.x, m_Pnt.y);
		m_ChkGoods.Show(m_Pnt.x, m_Pnt.y);

	}
}

void CDlgMpcGoods::SetGridContain()
{
	m_MpcGoodsGri.RemoveIcon ( 0, 0, true ) ;

	DWORD dwMoney = g_objHero.GetMoney () ;
	char strText[32] ;
	itoa ( dwMoney, strText, 10 ) ;
	m_MpcGoodsMoneySta.SetWindowText ( strText ) ;

	int nAmount = g_objHero.GetItemAmount();
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeId = pItem->GetTypeID() ;
			int nIndex = m_MpcGoodsGri.InsertIcon( 1, 1, ItemTypeId, i, ICON_TYPE_ITEM ) ;
			m_MpcGoodsGri.SetIconRealID( nIndex, pItem->GetID () ) ;
		}
	}
}

void CDlgMpcGoods::OnMpcgoodsBtnClose()
{
	DXPlaySound( "Sound/window_close.wav" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCGOODS_CLOSE ) ;
}

void CDlgMpcGoods::OnMpcgoodsBtnMoney() 
{
	DXPlaySound( "Sound/Dlg_Ok.wav" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_MPCGOODS_MONEYDROP ) ;
}
	


void CDlgMpcGoods::SetPickUpItemID(int nID)
{
	m_nPickUpItemID = nID ;
}

CPoint CDlgMpcGoods::GetPickUpMousePnt()
{
	return m_PickUpMousePnt ;
}

int CDlgMpcGoods::GetPickUpPosition()
{
	return m_nPickUpItemPosition ;
}

int CDlgMpcGoods::GetMouseMovePosition()
{
	return m_nMouseMovePosition ;
}

void CDlgMpcGoods::HeroEquipItem(int nPos)
{
	DXPlaySound ( "Sound/Equip.wav" ) ;
	
	g_objHero.EquipItem( nPos, m_nPickUpItemID ) ;
	g_bPickUp = false ;
	m_nPickUpItemID = 0 ;
	
	CDlgMpcGoods::GetParent ()->PostMessage( WM_MY_MESSAGE, ON_ICON_DROP,  DLG_ALL) ;
}

void CDlgMpcGoods::OnMouseMove(UINT nFlags, CPoint point) 
{
	CDialog::OnMouseMove(nFlags, point); 
}

void CDlgMpcGoods::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (g_bPickUp)
		CDlgMpcGoods::GetParent()->PostMessage(WM_MY_MESSAGE,ON_ICON_DROP,DLG_ALL);
	
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMpcGoods::SetStoneGrid()
{
	m_MpcStonesGri.RemoveIcon ( 0, 0, true ) ;
	
	int nAmount = g_objHero.GetItemAmount(PACKAGE_SOUL);
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i,PACKAGE_SOUL ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeId = pItem->GetTypeID() ;
			int nIndex = m_MpcStonesGri.InsertIcon( 1, 1, ItemTypeId, i, ICON_TYPE_ITEM ) ;
			m_MpcStonesGri.SetIconRealID( nIndex, pItem->GetID () ) ;
		}
	}
}

void CDlgMpcGoods::OnChkGoods() 
{
	DXPlaySound( "Sound/Dlg_Ok.wav" ) ;
	if (m_ChkGoods.GetCheckValue() == 1)
	{
		m_ChkStones.SetCheckValue(0);
		m_MpcStonesGri.EnableWindow(false);
		m_MpcGoodsGri.EnableWindow();
	}
	else
		m_ChkGoods.SetCheckValue(1);
}

void CDlgMpcGoods::OnChkStones() 
{
	DXPlaySound( "Sound/Dlg_Ok.wav" ) ;
	if (m_ChkStones.GetCheckValue() == 1)
	{
		m_ChkGoods.SetCheckValue(0);
		m_MpcStonesGri.EnableWindow();
		m_MpcGoodsGri.EnableWindow(false);
	}
	else
		m_ChkStones.SetCheckValue(1);	
}


void CDlgMpcGoods::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgMpcGoods::OnLButtonUp(UINT nFlags, CPoint point) 
{
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL CDlgMpcGoods::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}
