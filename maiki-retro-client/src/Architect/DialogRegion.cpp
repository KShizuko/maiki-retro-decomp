#include "stdafx.h"
#include "Architect.h"
#include "DialogRegion.h"
#include "ArchitectDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDialogRegion::CDialogRegion(CWnd* pParent )
	: CDialog(CDialogRegion::IDD, pParent)
{
	m_dwCx = 0;
	m_dwCy = 0;
	m_dwData0 = 0;
	m_dwData1 = 0;
	m_dwData2 = 0;
	m_dwData3 = 0;
	m_dwType = 4;
	m_dwX = 0;
	m_dwY = 0;
	m_pRegion = NULL;
}


void CDialogRegion::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_STR, m_ctrlStr);
	DDX_Text(pDX, IDC_EDIT_CX, m_dwCx);
	DDX_Text(pDX, IDC_EDIT_CY, m_dwCy);
	DDX_Text(pDX, IDC_EDIT_DATA0, m_dwData0);
	DDX_Text(pDX, IDC_EDIT_DATA1, m_dwData1);
	DDX_Text(pDX, IDC_EDIT_DATA2, m_dwData2);
	DDX_Text(pDX, IDC_EDIT_DATA3, m_dwData3);
	DDX_Text(pDX, IDC_EDIT_TYPE, m_dwType);
	DDX_Text(pDX, IDC_EDIT_X, m_dwX);
	DDX_Text(pDX, IDC_EDIT_Y, m_dwY);
}


BEGIN_MESSAGE_MAP(CDialogRegion, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_ADDNEW, OnButtonAddnew)
	ON_BN_CLICKED(IDC_BUTTON_SEL, OnButtonSel)
	ON_BN_CLICKED(IDC_BUTTON_MODIFY, OnButtonModify)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
END_MESSAGE_MAP()

BOOL CDialogRegion::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_ctrlStr.SetLimitText(31);
	return TRUE;
}

void CDialogRegion::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CDialogRegion::OnCancel() 
{
	return;
	CDialog::OnCancel();
}

void CDialogRegion::OnButtonAddnew() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_nMouseOperate = CArchitectDlg::_MOUSE_OPT_ADDREGION;
	g_pDialog->m_strMouseOperate = "当前鼠标操作:添加Region";
	this->UpdateData(false);
	
}

void CDialogRegion::OnButtonSel() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_nMouseOperate = CArchitectDlg::_MOUSE_OPT_SELECTREGION;
	g_pDialog->m_strMouseOperate = "当前鼠标操作:选择Region";
	this->UpdateData(false);
	
}

void  CDialogRegion::SetRegion(C2DMapRegion* pRegion)
{
}

void CDialogRegion::OnButtonModify() 
{
}

void CDialogRegion::OnButtonDel() 
{
	extern CArchitectDlg* g_pDialog;
	g_pDialog->m_nMouseOperate = CArchitectDlg::_MOUSE_OPT_DELREGION;
	g_pDialog->m_strMouseOperate = "当前鼠标操作:删除Region";
	this->UpdateData(false);
	
}
