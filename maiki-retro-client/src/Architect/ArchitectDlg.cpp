#include "stdafx.h"
#include "Architect.h"
#include "ArchitectDlg.h"
#include "ND_Bitmap.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "DialogExit.h"
#include "3DGameMap.h"
#include "2DMapCoverObj.h"
#include "2DMapSceneObj.h"
#include "2DMapTerrainObjPart.h"
#include "CoverDialog.h"
#include "TerrainDialog.h"
#include "SceneLayer.h"
#include "DialogSceneLayer.h"
#include "DialogNew.h"
#include "DialogForePlayer.h"
#include "DialogSound.h"
#include "DialogEffect.h"
#include "DialogSetView.h"
#include "DialogRegion.h"
#include "DialogResource.h"
#include "DlgCoverList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
CCoverDialog* g_pCoverDialog = NULL;
CTerrainDialog* g_pTerrainDialog = NULL;
CDialogSceneLayer* g_pSceneLayerDialog = NULL;
CDialogForePlayer* g_pForeplayerDialog = NULL;
CDialogSound* g_pSoundDialog = NULL;
CDialogEffect* g_pEffectDialog = NULL;
CDialogRegion* g_pRegionDialog = NULL;
CDialogSetView* g_pSetViewDialog = NULL;
CDialogResource* g_pResourceDialog = NULL;
CDlgCoverList*	 g_pCoverListDialog = NULL;

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

CArchitectDlg::CArchitectDlg(CWnd* pParent )
	: CDialog(CArchitectDlg::IDD, pParent)
{
	m_strMouseScrPos = _T("");
	m_strMouseOperate = _T("");
	m_strAltitude = _T("");
	m_strPassage = _T("");
	m_strLocateX = _T("");
	m_strLocateY = _T("");
	m_bCover = FALSE;
	m_bTerrain = FALSE;
	m_bSound = FALSE;
	m_bEffect = FALSE;
	m_bScale2 = FALSE;
	m_bScale16 = FALSE;
	m_bScale4 = FALSE;
	m_bScale8 = FALSE;
	m_bRegion = FALSE;
	m_bViewSet = FALSE;
	m_bResource = FALSE;
	m_iAltMouseCount = -1;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	g_objGameDataSet.Init();
	g_obj3DRoleData.Init();

}

void CArchitectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_LAYER, m_ctrlList);
	DDX_Control(pDX, IDC_COMBO_AREA, m_ctrlAreaList);
	DDX_Control(pDX, IDC_SLIDER_MOUSE, m_ctrlSliderMouse);
	DDX_Control(pDX, IDC_PICMAIN, m_ctrlPicMain);
	DDX_Text(pDX, IDC_MOUSE_SCRPOS, m_strMouseScrPos);
	DDX_Text(pDX, IDC_CURRENT_MOUSEOPT, m_strMouseOperate);
	DDX_Text(pDX, IDC_EDIT_ALTITUDE, m_strAltitude);
	DDX_Text(pDX, IDC_EDIT_PASSAGEINDEX, m_strPassage);
	DDX_Text(pDX, IDC_EDIT_LOCATE_X, m_strLocateX);
	DDX_Text(pDX, IDC_EDIT_LOCATE_Y, m_strLocateY);
	DDX_Check(pDX, IDC_CHECK_COVER, m_bCover);
	DDX_Check(pDX, IDC_CHECK_TERRAIN, m_bTerrain);
	DDX_Check(pDX, IDC_CHECK_SCRINFO, m_bScrInfo);
	DDX_Check(pDX, IDC_CHECK_SOUND, m_bSound);
	DDX_Check(pDX, IDC_CHECK_EFFECT, m_bEffect);
	DDX_Check(pDX, IDC_CHECK_SCALE2, m_bScale2);
	DDX_Check(pDX, IDC_CHECK_SCALE16, m_bScale16);
	DDX_Check(pDX, IDC_CHECK_SCALE4, m_bScale4);
	DDX_Check(pDX, IDC_CHECK_SCALE8, m_bScale8);
	DDX_Check(pDX, IDC_CHECK_REGION, m_bRegion);
	DDX_Check(pDX, IDC_CHECK_VIEWSET, m_bViewSet);
	DDX_Check(pDX, IDC_CHECK_RESOURCE, m_bResource);
}

BEGIN_MESSAGE_MAP(CArchitectDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_CLOSE()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BUTTON_SETMASK, OnButtonSetmask)
	ON_WM_SETCURSOR()
	ON_BN_CLICKED(IDC_BUTTON_CLRMOUSE, OnButtonClrmouse)
	ON_BN_CLICKED(IDC_BUTTON2, OnButtonClearMask)
	ON_BN_CLICKED(IDC_BUTTON_LOADDMAP, OnButtonLoaddmap)
	ON_BN_CLICKED(IDC_BUTTON_INITMASK, OnButtonInitmask)
	ON_BN_CLICKED(IDC_BUTTON_SETAREA, OnButtonSetarea)
	ON_BN_CLICKED(IDC_BUTTON_SETALTITUDE, OnButtonSetaltitude)
	ON_EN_CHANGE(IDC_EDIT_ALTITUDE, OnChangeEditAltitude)
	ON_BN_CLICKED(IDC_BUTTON_DELEXIT, OnButtonDelexit)
	ON_BN_CLICKED(IDC_BUTTON_ADDEXIT, OnButtonAddexit)
	ON_EN_CHANGE(IDC_EDIT_LOCATE_X, OnChangeEditLocateX)
	ON_EN_CHANGE(IDC_EDIT_LOCATE_Y, OnChangeEditLocateY)
	ON_BN_CLICKED(IDC_BUTTON_LOCATE, OnButtonLocate)
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_BUTTON_DELCOVER, OnButtonDelcover)
	ON_BN_CLICKED(IDC_BUTTON_SAVEDMAP, OnButtonSavedmap)
	ON_BN_CLICKED(IDC_BUTTON_DELTERRAIN, OnButtonDelterrain)
	ON_BN_CLICKED(IDC_BUTTON_ADDLAYER, OnButtonAddlayer)
	ON_BN_CLICKED(IDC_BUTTON_DELLAYER, OnButtonDellayer)
	ON_BN_CLICKED(IDC_BUTTON_LAYER_UP, OnButtonLayerUp)
	ON_BN_CLICKED(IDC_BUTTON_LAYER_DOWN, OnButtonLayerDown)
	ON_BN_CLICKED(IDC_BUTTON_NEW, OnButtonNew)
	ON_BN_CLICKED(IDC_BUTTON_LOADTMAP, OnButtonLoadtmap)
	ON_BN_CLICKED(IDC_BUTTON_SAVETMAP, OnButtonSavetmap)
	ON_BN_CLICKED(IDC_CHECK_SOUND, OnCheckSound)
	ON_BN_CLICKED(IDC_CHECK_EFFECT, OnCheckEffect)
	ON_BN_CLICKED(IDC_BUTTON_WORLD_LOCATE, OnButtonWorldLocate)
	ON_BN_CLICKED(IDC_CHECK_SCALE2, OnCheckScale2)
	ON_BN_CLICKED(IDC_CHECK_SCALE4, OnCheckScale4)
	ON_BN_CLICKED(IDC_CHECK_SCALE8, OnCheckScale8)
	ON_BN_CLICKED(IDC_CHECK_SCALE16, OnCheckScale16)
	ON_BN_CLICKED(IDC_CHECK_REGION, OnCheckRegion)
	ON_BN_CLICKED(IDC_CHECK_VIEWSET, OnCheckViewset)
	ON_BN_CLICKED(IDC_CHECK_TERRAIN, OnCheckTerrain)
	ON_BN_CLICKED(IDC_CHECK_COVER, OnCheckCover)
	ON_BN_CLICKED(IDC_BUTTON_INDEXCOUNTER, OnButtonIndexcounter)
	ON_BN_CLICKED(IDC_BUTTON_RLE, OnButtonRle)
	ON_BN_CLICKED(IDC_BUTTON_256, OnButton256)
	ON_BN_CLICKED(IDC_BUTTON_128, OnButton128)
	ON_BN_CLICKED(IDC_BUTTON_COPYCOVER, OnButtonCopycover)
	ON_BN_CLICKED(IDC_BUTTON_PASTCOVER, OnButtonPastcover)
	ON_BN_CLICKED(IDC_CHECK_RESOURCE, OnCheckResource)
	ON_BN_CLICKED(IDC_CHECK_COVERLIST, OnCheckCoverList)	
	ON_WM_SYSKEYDOWN()
	ON_WM_SYSKEYUP()
	ON_BN_CLICKED(IDC_BUTTON_ALL, OnButtonAll)
END_MESSAGE_MAP()

BOOL CArchitectDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);
	
	RECT rectMain;
	this->GetWindowRect(&rectMain);

	RECT rectTool;


	this->MyInit();
	
	g_pCoverListDialog = new CDlgCoverList(this);
	g_pCoverListDialog->Create(IDD_DIALOG_COVERLIST);
	g_pCoverListDialog->GetWindowRect(&rectTool);
	g_pCoverListDialog->SetWindowPos(NULL, 805, 300, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);

	g_pResourceDialog = new CDialogResource(this);
	g_pResourceDialog->Create(IDD_DIALOG_RESOURCE);
	g_pResourceDialog->GetWindowRect (&rectTool);
	g_pResourceDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);
	
	g_pCoverDialog = new CCoverDialog(this);
	g_pCoverDialog->Create(IDD_DIALOG_COVER);
	g_pCoverDialog->GetWindowRect(&rectTool);
	g_pCoverDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);

	g_pTerrainDialog = new CTerrainDialog(this);
	g_pTerrainDialog->Create(IDD_DIALOG_TERRAIN);
	g_pTerrainDialog->GetWindowRect(&rectTool);
	g_pTerrainDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);
	
	g_pSceneLayerDialog = new CDialogSceneLayer(this);
	g_pSceneLayerDialog->Create(IDD_DIALOG_SCENELAYER);
	g_pSceneLayerDialog->GetWindowRect(&rectTool);
	g_pSceneLayerDialog->SetWindowPos(NULL, 0, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);
	
	g_pSoundDialog = new CDialogSound(this);
	g_pSoundDialog->Create(IDD_DIALOG_SOUND);
	g_pSoundDialog->GetWindowRect(&rectTool);
	g_pSoundDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);
	
	g_pEffectDialog = new CDialogEffect(this);
	g_pEffectDialog->Create(IDD_DIALOG_MAP_EFFECT);
	g_pEffectDialog->GetWindowRect(&rectTool);
	g_pEffectDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);

	g_pRegionDialog = new CDialogRegion(this);
	g_pRegionDialog->Create(IDD_DIALOG_REGION);
	g_pRegionDialog->GetWindowRect(&rectTool);
	g_pRegionDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);

	g_pSetViewDialog = new CDialogSetView(this);
	g_pSetViewDialog->Create(IDD_DIALOG_SETVIEW);
	g_pSetViewDialog->GetWindowRect(&rectTool);
	g_pSetViewDialog->SetWindowPos(NULL, 805, 0, rectTool.right - rectTool.left, rectTool.bottom - rectTool.top, SWP_HIDEWINDOW);

	this->SetWindowPos(NULL, 0, 0, rectMain.right - rectMain.left, rectMain.bottom - rectMain.top, SWP_SHOWWINDOW);
	return TRUE;
}

void CArchitectDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CArchitectDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CArchitectDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CArchitectDlg::OnTimer(UINT nIDEvent) 
{
	if(!m_bCover)
		this->Loop();
	else
		this->LoopCover();
	CDialog::OnTimer(nIDEvent);
}

void CArchitectDlg::OnCancel() 
{
	return;	
	CDialog::OnCancel();
}

void CArchitectDlg::OnOK() 
{
	return;
	CDialog::OnOK();
}

void CArchitectDlg::OnClose() 
{
	if(IDOK == MessageBox("我已经保存我的工作并确认要退出", "退出确认", MB_OK | MB_OKCANCEL))
	{
		this->ResetAltData();
		this->Destroy();
		delete g_pCoverDialog;
		delete g_pTerrainDialog;
		delete g_pSceneLayerDialog;
		delete g_pSoundDialog;
		delete g_pEffectDialog;
		delete g_pSetViewDialog;
		delete g_pRegionDialog;
		delete g_pResourceDialog;
		delete g_pCoverListDialog;
		this->ClearMapCoverObjSet();
		this->EndDialog(0);
	}
	else
	{
		return;
	}
	CDialog::OnClose();
}


void CArchitectDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;

	m_bInMainScr = true;
	if(x<0)
	{
		x = 0;
		m_bInMainScr = false;
	}
	if(y<0)
	{
		y = 0;
		m_bInMainScr = false;
	}
	if(x>=_SCR_WIDTH)
	{
		x=_SCR_WIDTH-1;
		m_bInMainScr = false;
	}
	if(y>=_SCR_HEIGHT)
	{
		y=_SCR_HEIGHT;
		m_bInMainScr = false;
	}
	char szstrMouseScrPos[64];
	sprintf(szstrMouseScrPos, "屏幕坐标:%03d,%03d", x, y);
	m_strMouseScrPos = szstrMouseScrPos;
	this->UpdateData(false);

	extern void	MouseSet (int x, int y, int event);

	if (m_iAltMouseCount > -1)
	{
		m_arrAltMousePos[m_iAltMouseCount].x	= x;
		m_arrAltMousePos[m_iAltMouseCount].y	= y;

		m_iAltMouseCount++;

		if (m_iAltMouseCount < 4)
		{
			m_arrAltMousePos[m_iAltMouseCount].x	= x;
			m_arrAltMousePos[m_iAltMouseCount].y	= y;
		}

		else
		{
			ShowAltRage();
		}
	}

	else
	{
		MouseSet(x, y, _MOUSE_CLICK);
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CArchitectDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;

	m_bInMainScr = true;
	if(x<0)
	{
		x = 0;
		m_bInMainScr = false;
	}
	if(y<0)
	{
		y = 0;
		m_bInMainScr = false;
	}
	if(x>=_SCR_WIDTH)
	{
		x=_SCR_WIDTH-1;
		m_bInMainScr = false;
	}
	if(y>=_SCR_HEIGHT)
	{
		y=_SCR_HEIGHT;
		m_bInMainScr = false;
	}
	char szstrMouseScrPos[64];
	sprintf(szstrMouseScrPos, "屏幕坐标:%03d,%03d", x, y);
	m_strMouseScrPos = szstrMouseScrPos;
	this->UpdateData(false);

	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, _MOUSE_RIGHTCLICK);
	CDialog::OnRButtonDown(nFlags, point);
}

void CArchitectDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;

	m_bInMainScr = true;
	if(x<0)
	{
		x = 0;
		m_bInMainScr = false;
	}
	if(y<0)
	{
		y = 0;
		m_bInMainScr = false;
	}
	if(x>=_SCR_WIDTH)
	{
		x=_SCR_WIDTH-1;
		m_bInMainScr = false;
	}
	if(y>=_SCR_HEIGHT)
	{
		y=_SCR_HEIGHT;
		m_bInMainScr = false;
	}
	
	char szstrMouseScrPos[64];
	sprintf(szstrMouseScrPos, "屏幕坐标:%03d,%03d", x, y);
	m_strMouseScrPos = szstrMouseScrPos;
	if(m_bInMainScr)
		this->UpdateData(false);
	
	if (m_iAltMouseCount > -1 && m_iAltMouseCount < 4)
	{
		m_arrAltMousePos[m_iAltMouseCount].x	= x;
		m_arrAltMousePos[m_iAltMouseCount].y	= y;

		SetAltLineCell(m_iAltMouseCount);
	}
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, 0);
	CDialog::OnMouseMove(nFlags, point);
}

void CArchitectDlg::OnButtonSetmask() 
{
	m_nMouseOperate = _MOUSE_OPT_SETMASK;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_SETMASK));
	m_strMouseOperate = "当前鼠标操作:设置掩码";
	this->UpdateData(false);
}

BOOL CArchitectDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	HCURSOR hCursor = NULL;
	
	if(m_bInMainScr)
	{
		switch(m_nMouseOperate)
		{
		case _MOUSE_OPT_NONE:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_SETMASK:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_SETMASK);
			break;
		
		case _MOUSE_OPT_CLEARMASK:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_CLEARMASK);
			break;

		case _MOUSE_OPT_SETAREA:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_SETAREA);
			break;

		case _MOUSE_OPT_SETALTITUDE:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_SETALTITUDE);
			break;

		case _MOUSE_OPT_ADDEXIT:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_DELEXIT:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_PUTCOVER:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_DELCOVER:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_PUTTERRAIN:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;

		case _MOUSE_OPT_DELTERRAIN:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;
		case _MOUSE_OPT_SETRESOURCE:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_SETMASK);
			break;
		case _MOUSE_OPT_DELRESOURCE:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_CLEARMASK);			
			break;
		default:
			hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
			break;
		}
	}
	else
	{
		hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT);
	}
	if(hCursor)
		::SetCursor(hCursor);

	return true;
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}

void CArchitectDlg::OnButtonClrmouse() 
{
	m_nMouseOperate = _MOUSE_OPT_NONE;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_POINT));
	m_strMouseOperate = "当前鼠标操作:无操作";
	this->UpdateData(false);
}

void CArchitectDlg::OnButtonClearMask() 
{
	m_nMouseOperate = _MOUSE_OPT_CLEARMASK;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_CLEARMASK));
	m_strMouseOperate = "当前鼠标操作:清除掩码";
	this->UpdateData(false);
}

void CArchitectDlg::OnButtonLoaddmap() 
{
	this->OnOpenDMap();
}


void CArchitectDlg::OnButtonInitmask() 
{
	g_objGameMap.InitMask();
}

void CArchitectDlg::OnButtonSetarea() 
{
	m_nMouseOperate = _MOUSE_OPT_SETAREA;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_SETAREA));
	m_strMouseOperate = "当前鼠标操作:设置地形";
	this->UpdateData(false);
	
}

void CArchitectDlg::OnButtonSetaltitude() 
{
	m_nMouseOperate = _MOUSE_OPT_SETALTITUDE;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_SETALTITUDE));
	m_strMouseOperate = "当前鼠标操作:设置高度";
	this->UpdateData(false);
}

void CArchitectDlg::OnChangeEditAltitude() 
{
	this->UpdateData(true);
	m_nAititude = atoi(m_strAltitude);
}


void CArchitectDlg::OnButtonDelexit() 
{
	m_nMouseOperate = _MOUSE_OPT_DELEXIT;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_POINT));
}

void CArchitectDlg::OnButtonAddexit() 
{
	this->UpdateData();
	m_nMouseOperate = _MOUSE_OPT_ADDEXIT;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_POINT));
}

void CArchitectDlg::OnChangeEditLocateX() 
{
	this->UpdateData(true);
}

void CArchitectDlg::OnChangeEditLocateY() 
{
	this->UpdateData(true);
}

void CArchitectDlg::OnButtonLocate() 
{
	CMyPos posCell;
	posCell.x = atoi(this->m_strLocateX);
	posCell.y = atoi(this->m_strLocateY);
	CMyPos posView;
	g_objGameMap.Cell2World(posCell.x, posCell.y, posView.x, posView.y);
	posView.x -= _SCR_WIDTH/2;
	posView.y -= _SCR_HEIGHT/2;
	g_objGameMap.SetViewPos(posView);
}


void CArchitectDlg::OnCheckTerrain() 
{
	this->UpdateData(true);
	if(m_bTerrain)
	{
		g_pTerrainDialog->ShowWindow(SW_SHOW);

		g_pResourceDialog->ShowWindow(SW_HIDE);
		m_bResource = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pEffectDialog->ShowWindow(SW_HIDE);
		m_bEffect = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;
		this->UpdateData(false);
	}
	else
	{
		g_pTerrainDialog->ShowWindow(SW_HIDE);
	}
}

void CArchitectDlg::OnCheckCoverList()
{
	if (!g_pCoverListDialog->IsWindowVisible () ) 
		g_pCoverListDialog->ShowWindow (SW_SHOW);
	else
		g_pCoverListDialog->ShowWindow (SW_HIDE);
}

void CArchitectDlg::OnCheckCover() 
{
	this->UpdateData(true);
	if(m_bCover)
	{
		g_pCoverDialog->ShowWindow(SW_SHOW);

		g_pResourceDialog->ShowWindow(SW_HIDE);
		m_bResource = false;
		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pEffectDialog->ShowWindow(SW_HIDE);
		m_bEffect = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;
		this->UpdateData(false);
	}
	else
	{
		g_pCoverDialog->ShowWindow(SW_HIDE);
	}
	this->SetFocus();
}

void CArchitectDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}


void CArchitectDlg::OnButtonDelcover() 
{
	m_nMouseOperate = _MOUSE_OPT_DELCOVER;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_POINT));
}

void CArchitectDlg::OnButtonSavedmap() 
{
	this->OnSaveDMap();
}

void CArchitectDlg::OnButtonDelterrain() 
{
	m_nMouseOperate = _MOUSE_OPT_DELTERRAIN;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_POINT));
}

void CArchitectDlg::OnButtonAddlayer() 
{
    CSceneLayer* pLayer = CSceneLayer::CreateNew();
	MYASSERT(pLayer);
    g_objGameMap.AddLayer(pLayer);
    this->FlashLayer();
}

void CArchitectDlg::OnButtonDellayer() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex < 0)
		return;
	g_objGameMap.DelLayer(nIndex);
    this->FlashLayer();
}

void CArchitectDlg::OnButtonLayerUp() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex < 0)
		return;
	g_objGameMap.LayerUp(nIndex);
    this->FlashLayer();
	this->m_ctrlList.SetCurSel(nIndex - 1);
}

void CArchitectDlg::OnButtonLayerDown() 
{
	int nIndex = this->m_ctrlList.GetCurSel();
	if(nIndex < 0)
		return;
	g_objGameMap.LayerDn(nIndex);
    this->FlashLayer();
	this->m_ctrlList.SetCurSel(nIndex + 1);
}

void CArchitectDlg::OnButtonNew() 
{
	CDialogNew dialogNew;
	if(IDOK == dialogNew.DoModal())	
	{
		static TCHAR strFileName[MAX_PATH] = TEXT("");
		static TCHAR strPath[MAX_PATH] = TEXT("");
		
		OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
			TEXT("拼图文件\0*.pul\0所有文件\0*.*\0\0"), NULL,
			0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
			TEXT("打开拼图文件"),
			OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
			0, 0,
			TEXT(".pul"), 0, NULL, NULL };
		
		try
		{
			if( TRUE != GetOpenFileName( &ofn ) )
			{
				return;
			}
		}
		catch(...)
		{
			
		}
		g_objGameMap.CreateMapByPuzzle(strFileName);
	}
	else
	{
	}
}

void CArchitectDlg::OnButtonLoadtmap() 
{
	this->OnOpenTMap();
}

void CArchitectDlg::OnButtonSavetmap() 
{
	this->OnSaveTMap();
}

void CArchitectDlg::OnCheckSound() 
{
	this->UpdateData(true);
	if(m_bSound)
	{
		g_pSoundDialog->ShowWindow(SW_SHOW);

		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pEffectDialog->ShowWindow(SW_HIDE);
		m_bEffect = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;
		this->UpdateData(false);
	}
	else
	{
		g_pSoundDialog->ShowWindow(SW_HIDE);
	}
	this->SetFocus();
}

void CArchitectDlg::OnCheckEffect() 
{
	this->UpdateData(true);
	if(m_bEffect)
	{
		g_pEffectDialog->ShowWindow(SW_SHOW);

		g_pResourceDialog->ShowWindow(SW_HIDE);
		m_bResource = false;
		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;

		this->UpdateData(false);
	}
	else
	{
		g_pEffectDialog->ShowWindow(SW_HIDE);
	}
	this->SetFocus();
}

void CArchitectDlg::OnCheckResource() 
{
	this->UpdateData(true);
	if(m_bResource)
	{
		g_pResourceDialog->ShowWindow(SW_SHOW);

		g_pEffectDialog->ShowWindow (SW_HIDE);
		m_bEffect = false;
		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;
		
		this->UpdateData(false);
	}
	else
	{
		g_pResourceDialog->ShowWindow(SW_HIDE);
	}	
}

void CArchitectDlg::OnButtonWorldLocate() 
{
	CMyPos posView;
	posView.x = atoi(this->m_strLocateX);
	posView.y = atoi(this->m_strLocateY);
	posView.x -= _SCR_WIDTH/2;
	posView.y -= _SCR_HEIGHT/2;
	g_objGameMap.SetViewPos(posView);
}

void CArchitectDlg::OnCheckScale2() 
{
	this->UpdateData(true);

	if(m_bScale2)
	{
		m_bScale16	=	false;
		m_bScale4	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(128);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
}

void CArchitectDlg::OnCheckScale4() 
{
	this->UpdateData(true);
	if(m_bScale4)
	{
		m_bScale16	=	false;
		m_bScale2	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(64);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
}

void CArchitectDlg::OnCheckScale8() 
{
	this->UpdateData(true);
	if(m_bScale8)
	{
		m_bScale16	=	false;
		m_bScale4	=	false;
		m_bScale2	=	false;
		g_objGameMap.SetScale(32);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
}

void CArchitectDlg::OnCheckScale16() 
{
	this->UpdateData(true);
	if(m_bScale16)
	{
		m_bScale2	=	false;
		m_bScale4	=	false;
		m_bScale8	=	false;
		g_objGameMap.SetScale(16);
	}
	else
	{
		g_objGameMap.SetScale(256);
	}
	this->UpdateData(false);
}

void CArchitectDlg::OnCheckRegion() 
{
	this->UpdateData(true);
	if(m_bRegion)
	{
		g_pRegionDialog->ShowWindow(SW_SHOW);

		g_pResourceDialog->ShowWindow(SW_HIDE);
		m_bResource = false;		
		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pSetViewDialog->ShowWindow(SW_HIDE);
		m_bViewSet = false;
		g_pEffectDialog->ShowWindow(SW_HIDE);
		m_bEffect = false;

		this->UpdateData(false);
	}
	else
	{
		g_pRegionDialog->ShowWindow(SW_HIDE);
	}
}

void CArchitectDlg::OnCheckViewset() 
{
	this->UpdateData(true);
	if(m_bViewSet)
	{
		g_pSetViewDialog->ShowWindow(SW_SHOW);

		g_pResourceDialog->ShowWindow(SW_HIDE);
		m_bResource = false;
		g_pTerrainDialog->ShowWindow(SW_HIDE);
		m_bTerrain = false;
		g_pCoverDialog->ShowWindow(SW_HIDE);
		m_bCover = false;
		g_pSoundDialog->ShowWindow(SW_HIDE);
		m_bSound = false;
		g_pRegionDialog->ShowWindow(SW_HIDE);
		m_bRegion = false;
		g_pEffectDialog->ShowWindow(SW_HIDE);
		m_bEffect = false;

		this->UpdateData(false);
	}
	else
	{
		g_pSetViewDialog->ShowWindow(SW_HIDE);
	}
	this->SetFocus();
	
}


void CArchitectDlg::OnButtonIndexcounter() 
{
	DWORD dwCounter = g_objGameMap.CellIndexCounter();
	char szTemp[256];
	sprintf(szTemp, "统计结果：不同的Cell共有%u个。", dwCounter);
	this->MessageBox(szTemp);
}

void CArchitectDlg::OnButtonRle() 
{
	DWORD dwSame, dwDif;
	char szTemp[256];
	g_objGameMap.CellIndexUniteCounter(dwSame, dwDif);
	sprintf(szTemp, "压缩统计结果：不同的Cell Set共有 %u个, 相同的Cell Set共有 %u个。", dwDif, dwSame);
	this->MessageBox(szTemp);
}

void CArchitectDlg::OnButton256() 
{
}

void CArchitectDlg::OnButton128() 
{
}

BOOL CArchitectDlg::OnIdle( LONG )
{
	return false;
}

void CArchitectDlg::ClearMapCoverObjSet()
{
	int nAmount = m_setMapCoverObj.size();
	for(int i = 0; i < nAmount; i ++)
	{
		C2DMapCoverObj* pObj = m_setMapCoverObj[i];
		SAFE_DELETE(pObj);
	}
	m_setMapCoverObj.clear();
	m_setMapCoverObjPos.clear();
}

void CArchitectDlg::OnButtonCopycover() 
{
	m_nMouseOperate = _MOUSE_OPT_COPYCOVER;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_SETAREA));
	this->ClearMapCoverObjSet();
	m_strMouseOperate = "当前鼠标操作:拷贝遮罩";
	this->UpdateData(false);

}

void CArchitectDlg::OnButtonPastcover() 
{
	m_nMouseOperate = _MOUSE_OPT_PASTCOVER;
	::SetCursor(AfxGetApp()->LoadCursor(IDC_CURSOR_SETAREA));
	m_strMouseOperate = "当前鼠标操作:粘贴遮罩";
	this->UpdateData(false);
}

void CArchitectDlg::OnSysKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (-1 == m_iAltMouseCount) m_iAltMouseCount = 0;

	CDialog::OnSysKeyDown(nChar, nRepCnt, nFlags);
}

void CArchitectDlg::OnSysKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	m_iAltMouseCount = -1;

	for (int i = 0; i < 4; i++)
	{
		m_arrLengthOfLine[i] = 0;
	}

	CDialog::OnSysKeyUp(nChar, nRepCnt, nFlags);
}

void CArchitectDlg::OnButtonAll() 
{
	char szMsg[128]="";
	char szOption[64]="";
	switch(m_nMouseOperate) 
	{
	case _MOUSE_OPT_SETRESOURCE:
		strcpy(szOption,"添加资源");
		break;
	case _MOUSE_OPT_DELRESOURCE:
		strcpy(szOption,"删除资源");
		break;
	case _MOUSE_OPT_SETMASK:
		strcpy(szOption,"设置掩码");
		break;
	case _MOUSE_OPT_CLEARMASK:
		strcpy(szOption,"清除掩码");
		break;
	case _MOUSE_OPT_SETAREA:
		strcpy(szOption,"设置地形");
		break;
	case _MOUSE_OPT_SETALTITUDE:
		strcpy(szOption,"设置高度");
		break;
	default:
		return;
		break;
	}
	sprintf(szMsg,"你真的要进行 [%s] 的全局操作吗???",szOption);
	if(MessageBox(szMsg,"警告!", MB_OKCANCEL|MB_ICONWARNING) != IDOK)
		return;		
	CMySize	szMap;

	g_objGameMap.GetMapSize(szMap);

	for (int x = 0; x <szMap.iWidth; x++)
	{
		for (int y = 0; y < szMap.iHeight; y++)
		{
			CellInfo* pInfo = g_objGameMap.GetCell(x, y);
			if(pInfo)
			{
				switch(m_nMouseOperate)
				{
				case _MOUSE_OPT_SETRESOURCE:
					g_objGameMap.PutCellRes (x,y,g_pResourceDialog->m_idResTmp);
					break;
				case _MOUSE_OPT_DELRESOURCE:
					g_objGameMap.DelCellRes (x,y);
					break;
				
				case _MOUSE_OPT_SETMASK:
					{
						pInfo->m_infoLayer.usMask = 1;
					}
					break;
				case _MOUSE_OPT_CLEARMASK:
					{
						pInfo->m_infoLayer.usMask = 0;
					}
					break;
				case _MOUSE_OPT_SETAREA:
					{
						pInfo->m_infoLayer.usTerrain = this->m_ctrlAreaList.GetCurSel();
					}
					break;
				case _MOUSE_OPT_SETALTITUDE:
					{
						pInfo->m_infoLayer.sAltitude = m_nAititude;
					}
					break;
				}
			}
		}
	}
}

BOOL CArchitectDlg::PreTranslateMessage(MSG* pMsg) 
{
	if (WM_SYSKEYDOWN == pMsg->message ||
		WM_SYSKEYUP == pMsg->message)
	{
		pMsg->hwnd = this->m_hWnd;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CArchitectDlg::ShowStar(CMyPos posShow)
{
	CMySize sizeFont;

	CMyBitmap::GetFontSize(sizeFont);
	g_objGameMap.Cell2Screen(posShow.x, posShow.y, posShow.x, posShow.y);
	g_objGameMap.MapScaleShowPos(posShow.x, posShow.y);
	posShow.x	-= sizeFont.iWidth / 2;
	posShow.y	-= sizeFont.iHeight / 2;
	CMyBitmap::ShowString(posShow.x, posShow.y, 0xffff00, "★");
}

void CArchitectDlg::SelectOperator()
{
	for (int x = m_iLeft; x <= m_iRight; x++)
	{
		for (int y = m_arrCellTop[x - m_iLeft]; y <= m_arrCellBottom[x - m_iLeft]; y++)
		{
			CellInfo* pInfo = g_objGameMap.GetCell(x, y);
			if(pInfo)
			{
				switch(m_nMouseOperate)
				{
				case _MOUSE_OPT_SETRESOURCE:
					g_objGameMap.PutCellRes (x,y,g_pResourceDialog->m_idResTmp);
					break;
				case _MOUSE_OPT_DELRESOURCE:
					g_objGameMap.DelCellRes (x,y);
					break;
				
				case _MOUSE_OPT_SETMASK:
					{
						pInfo->m_infoLayer.usMask = 1;
					}
					break;
				case _MOUSE_OPT_CLEARMASK:
					{
						pInfo->m_infoLayer.usMask = 0;
					}
					break;
				case _MOUSE_OPT_SETAREA:
					{
						pInfo->m_infoLayer.usTerrain = this->m_ctrlAreaList.GetCurSel();
					}
					break;
				case _MOUSE_OPT_SETALTITUDE:
					{
						pInfo->m_infoLayer.sAltitude = m_nAititude;
					}
					break;
				}
			}
		}
	}
}

void CArchitectDlg::SetAltLineCell(int iNumber)
{
	if (iNumber < 1)
	{
		return;
	}

	CMyPos	cellBegin;
	CMyPos	cellEnd;

	g_objGameMap.Mouse2Cell(m_arrAltMousePos[iNumber - 1].x,
							m_arrAltMousePos[iNumber - 1].y,
							cellBegin.x,
							cellBegin.y);
	g_objGameMap.Mouse2Cell(m_arrAltMousePos[iNumber % 4].x,
							m_arrAltMousePos[iNumber % 4].y,
							cellEnd.x,
							cellEnd.y);

	iNumber %= 4;

	if (abs(cellBegin.x - cellEnd.x) > abs(cellBegin.y - cellEnd.y))
	{
		int		iStepX		= cellEnd.x > cellBegin.x ? 1 : -1;
		float	fStepY		= ((float)cellEnd.y - cellBegin.y) / (abs(cellBegin.x - cellEnd.x) + 1);
		float	fCurrentY	= cellBegin.y;

		m_arrLengthOfLine[iNumber]	= abs(cellBegin.x - cellEnd.x) + 1;

		if (m_arrCellLine[iNumber].size() < m_arrLengthOfLine[iNumber])
		{
			m_arrCellLine[iNumber].resize(m_arrLengthOfLine[iNumber]);
		}

		for (int x = cellBegin.x, i = 0; x != cellEnd.x; x += iStepX, i++)
		{
			cellBegin.y = (int)(fCurrentY += fStepY);
			m_arrCellLine[iNumber][i].x = x;
			m_arrCellLine[iNumber][i].y = cellBegin.y;
		}

		m_arrCellLine[iNumber][i].x = cellEnd.x;
		m_arrCellLine[iNumber][i].y = cellEnd.y;
	}

	else
	{
		int		iStepY		= cellEnd.y > cellBegin.y ? 1 : -1;
		float	fStepX		= ((float)cellEnd.x - cellBegin.x) / (abs(cellBegin.y - cellEnd.y) + 1);
		float	fCurrentX	= cellBegin.x;

		m_arrLengthOfLine[iNumber]	= abs(cellBegin.y - cellEnd.y) + 1;

		if (m_arrCellLine[iNumber].size() < m_arrLengthOfLine[iNumber])
		{
			m_arrCellLine[iNumber].resize(m_arrLengthOfLine[iNumber]);
		}

		for (int y = cellBegin.y, i = 0; y != cellEnd.y; y += iStepY, i++)
		{
			cellBegin.x = (int)(fCurrentX += fStepX);
			m_arrCellLine[iNumber][i].x = cellBegin.x;
			m_arrCellLine[iNumber][i].y = y;
		}

		m_arrCellLine[iNumber][i].x = cellEnd.x;
		m_arrCellLine[iNumber][i].y = cellEnd.y;
	}

	if (3 == iNumber)
	{
		SetAltLineCell(4);
	}
}

void CArchitectDlg::ShowAltLine()
{
	if (0 == m_iAltMouseCount)
	{
		CMyPos cellFirst;
		g_objGameMap.Mouse2Cell(m_arrAltMousePos[0].x,
								m_arrAltMousePos[0].y,
								cellFirst.x,
								cellFirst.y);
		ShowStar(cellFirst);
	}

	else
	{
		int	iLineNum = (3 == m_iAltMouseCount ? 4 : m_iAltMouseCount);

		for (int i = 1, n = 1; i <= iLineNum; i++, n = i % 4)
		{
			for (int j = 0; j < m_arrLengthOfLine[n]; j++)
			{
				ShowStar(m_arrCellLine[n][j]);
			}
		}
	}
}

void CArchitectDlg::ShowAltRage()
{
	g_objGameMap.Mouse2Cell(m_arrAltMousePos[0].x,
							m_arrAltMousePos[0].y,
							m_arrAltMousePos[0].x,
							m_arrAltMousePos[0].y);
	g_objGameMap.Mouse2Cell(m_arrAltMousePos[1].x,
							m_arrAltMousePos[1].y,
							m_arrAltMousePos[1].x,
							m_arrAltMousePos[1].y);
	g_objGameMap.Mouse2Cell(m_arrAltMousePos[2].x,
							m_arrAltMousePos[2].y,
							m_arrAltMousePos[2].x,
							m_arrAltMousePos[2].y);
	g_objGameMap.Mouse2Cell(m_arrAltMousePos[3].x,
							m_arrAltMousePos[3].y,
							m_arrAltMousePos[3].x,
							m_arrAltMousePos[3].y);

	m_iLeft		= m_arrAltMousePos[0].x;
	m_iRight	= m_arrAltMousePos[0].x;
	if (m_arrAltMousePos[1].x < m_iLeft)	m_iLeft		= m_arrAltMousePos[1].x;
	if (m_arrAltMousePos[1].x > m_iRight)	m_iRight	= m_arrAltMousePos[1].x;
	if (m_arrAltMousePos[2].x < m_iLeft)	m_iLeft		= m_arrAltMousePos[2].x;
	if (m_arrAltMousePos[2].x > m_iRight)	m_iRight	= m_arrAltMousePos[2].x;
	if (m_arrAltMousePos[3].x < m_iLeft)	m_iLeft		= m_arrAltMousePos[3].x;
	if (m_arrAltMousePos[3].x > m_iRight)	m_iRight	= m_arrAltMousePos[3].x;

	if (m_arrCellTop.size() < m_iRight - m_iLeft + 1)
	{
		m_arrCellTop.resize(m_iRight - m_iLeft + 1);
		m_arrCellBottom.resize(m_iRight - m_iLeft + 1);
	}

		for (int i = 0; i <= m_iRight - m_iLeft; i++)
		{
			m_arrCellTop[i]		= 0x7FFFFFFF;
			m_arrCellBottom[i]	= 0x80000000;
		}

		for (i = 0; i < 4; i++)
		{
			for (int j = 0; j < m_arrLengthOfLine[i]; j++)
			{
				if (m_arrCellLine[i][j].y < m_arrCellTop[m_arrCellLine[i][j].x - m_iLeft])
				{
					m_arrCellTop[m_arrCellLine[i][j].x - m_iLeft] = m_arrCellLine[i][j].y;
				}
				if (m_arrCellLine[i][j].y > m_arrCellBottom[m_arrCellLine[i][j].x - m_iLeft])
				{
					m_arrCellBottom[m_arrCellLine[i][j].x - m_iLeft] = m_arrCellLine[i][j].y;
				}
			}
		}

		SelectOperator();

		for (i = 0; i < 4; i++)
		{
			m_arrLengthOfLine[i] = 0;
		}

		m_iAltMouseCount = -1;
}


void CArchitectDlg::ResetAltData()
{
	for (int i = 0; i < 4; i++)
	{
		m_arrLengthOfLine[i] = 0;
	}

	m_arrCellLine[0].clear ();
	m_arrCellLine[1].clear ();
	m_arrCellLine[2].clear ();
	m_arrCellLine[3].clear ();
	m_arrCellTop.clear ();
	m_arrCellBottom.clear () ;
	
}