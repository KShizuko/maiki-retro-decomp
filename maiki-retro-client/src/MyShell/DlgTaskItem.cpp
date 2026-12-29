#include "stdafx.h"
#include "myshell.h"
#include "DlgTaskItem.h"

#include "Item.h"
#include "GameMsg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTaskItem::CDlgTaskItem(CWnd* pParent )
	: CDialog(CDlgTaskItem::IDD, pParent)
{
	m_bShow = false;
	m_bSetOk = false;
	m_Pnt = CPoint(0,0);
	m_nItemAmount = 0;
	m_nItemMark = 0;
	m_nItemSoul = 0;
}


void CDlgTaskItem::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ITEMSOUL, m_EditItemSoul);
	DDX_Control(pDX, IDC_EDIT_ITEMNAME, m_EditItemName);
	DDX_Control(pDX, IDC_EDIT_ITEMMARK, m_EditItemMark);
	DDX_Control(pDX, IDC_EDIT_ITEMAMOUNT, m_EditItemAmount);
	DDX_Control(pDX, IDC_BTN_SETOK, m_BtnSetOk);
	DDX_Control(pDX, IDC_BTN_SETCANCEL, m_BtnSetCancel);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Text(pDX, IDC_EDIT_ITEMAMOUNT, m_nItemAmount);
	DDX_Text(pDX, IDC_EDIT_ITEMMARK, m_nItemMark);
	DDX_Text(pDX, IDC_EDIT_ITEMSOUL, m_nItemSoul);
}


BEGIN_MESSAGE_MAP(CDlgTaskItem, CDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_BN_CLICKED(IDC_BTN_SETOK, OnBtnSetok)
	ON_BN_CLICKED(IDC_BTN_SETCANCEL, OnBtnSetcancel)
END_MESSAGE_MAP()

void CDlgTaskItem::Show()
{
	if (m_bShow)
	{
		CAni* pShowAni = g_objGameDataSet.GetDataAni ( ( char * )g_strControlAni,
			"Dialog73",
			EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni != NULL )
		{
			pShowAni->Show(0,m_Pnt.x,m_Pnt.y);
		}
		m_BtnClose.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetOk.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetCancel.Show(m_Pnt.x,m_Pnt.y);
		
		m_EditItemAmount.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemName.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemSoul.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemMark.Show(m_Pnt.x,m_Pnt.y);
	}
}

void CDlgTaskItem::OnBtnClose() 
{
	DXPlaySound("Sound/window_close.wav");
	CDlgTaskItem::EnableWindow(false);
}

LRESULT CDlgTaskItem::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	switch ( message )
	{
	case WM_ENABLE:
		m_bShow = wParam ;
		if (m_bShow)
		{
			DXPlaySound("Sound/Open.wav");			
			m_EditItemName.SetFocus();
		}
		else
			DXPlaySound("Sound/window_close.wav");		
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

HBRUSH CDlgTaskItem::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush;
}

BOOL CDlgTaskItem::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CRect rect;
	CDlgTaskItem::GetWindowRect(rect);
	
	m_BtnClose.Init(rect.left,rect.top,"Button540");
	m_BtnSetOk.Init(rect.left,rect.top,"Button76");
	m_BtnSetCancel.Init(rect.left,rect.top,"Button77");
	
	m_EditItemAmount.Init(rect.left,rect.top);
	m_EditItemAmount.SetLimitText(4);
	m_EditItemName.Init(rect.left,rect.top);
	m_EditItemName.SetLimitText(_MAX_NAMESIZE);
	m_EditItemMark.Init(rect.left,rect.top);
	m_EditItemMark.SetLimitText(4);
	m_EditItemSoul.Init(rect.left,rect.top);
	m_EditItemSoul.SetLimitText(4);
	return TRUE;
}

void CDlgTaskItem::OnMove(int x, int y) 
{
	CDialog::OnMove(x, y);
	
	m_Pnt.x = x;
	m_Pnt.y = y;
}

void CDlgTaskItem::ReSetDlg()
{
	m_EditItemAmount.SetWindowText("");
	m_EditItemName.SetWindowText("");
	m_EditItemMark.SetWindowText("");
	m_EditItemSoul.SetWindowText("");
}

void CDlgTaskItem::OnBtnSetok() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	m_bSetOk = true;
	UpdateData(true);
	char strItemName[16]="";
	m_EditItemName.GetWindowText(strItemName,16);
	if(CItem::s_ItemData.CheckItem(strItemName))
		CDlgTaskItem::GetParent()->PostMessage(WM_MY_MESSAGE,ON_TASKSET_OK,2);
	else
		g_objGameMsg.AddMsg(g_objGameDataSet.GetStr(10616));
	CDlgTaskItem::EnableWindow(false);
}

void CDlgTaskItem::OnBtnSetcancel() 
{
	DXPlaySound("Sound/Dlg_Ok.wav");
	m_bSetOk = false;
	CDlgTaskItem::EnableWindow(false);
}

BOOL CDlgTaskItem::IsSetOk()
{
	return m_bSetOk;
}	
