#include "stdafx.h"
#include "Puzzle.h"
#include "PuzzleDlg.h"
#include "Nd_Bitmap.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "NewPuzzle.h"
#include "DialogExit.h"
#include "DataAniModule.h"
#include "3DroleData.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	enum { IDD = IDD_ABOUTBOX };
	CEdit	m_ctrlTest;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	virtual void OnOK();
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_TEST, m_ctrlTest);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

DWORD atoH(LPCTSTR strHex)
{
	char * p = (char*)strHex;
	if(p[0]!='0'||(p[1]!='x'&&p[1]!='X'))
		return 0;
	p +=2;
	DWORD Value=0;
	while(*p)
	{
		Value =Value<<4;
		if(*p>=0x31&&*p<=0x39)
			Value = (Value|(*p-0x30));
		else if(*p>=0x41&&*p<=0x46)
				Value = (Value|(*p-0x37));
		else if(*p>=0x61&&*p<=0x66)
				Value = (Value|(*p-0x57));
		p++;
	}
	return Value;
}

CPuzzleDlg::CPuzzleDlg(CWnd* pParent )
	: CDialog(CPuzzleDlg::IDD, pParent)
{
	m_ctrlMiniMap = FALSE;
	m_ctrlGrid = FALSE;
	m_ctrlPos = FALSE;
	m_ctrlMiniPic = FALSE;
	m_ctrlFollow = FALSE;
	m_strAni = _T("");
	m_strSpeedX = _T("");
	m_strSpeedY = _T("");
	m_strV1Color = _T("0x80FFFFFF");
	m_strV2Color = _T("0x80FFFFFF");
	m_strV3Color = _T("0x80FFFFFF");
	m_strV4Color = _T("0x80FFFFFF");
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	g_objGameDataSet.Init();
	g_obj3DRoleData.Init();
	m_dwColor = 0xffff0000;
	m_iCurLayer =0;
}

void CPuzzleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTONMODE, m_ctlMode);
	DDX_Control(pDX, IDC_COMBO_SIZE, m_ctrlSize);
	DDX_Control(pDX, IDC_BUTTON_ROLL, m_ctlRoll);
	DDX_Control(pDX, IDC_LIST_LAYER, m_ctrlLayer);
	DDX_Control(pDX, IDC_LIST_PIC, m_ctrlPic);
	DDX_Control(pDX, IDC_SLIDER_MOUSESPEED, m_ctrlSlider);
	DDX_Control(pDX, IDC_MAIN_PIC, m_picMain);
	DDX_Check(pDX, IDC_CHECK_MINIMAP, m_ctrlMiniMap);
	DDX_Check(pDX, IDC_CHECK_GRID, m_ctrlGrid);
	DDX_Check(pDX, IDC_CHECK_POS, m_ctrlPos);
	DDX_Check(pDX, IDC_CHECK_PIC, m_ctrlMiniPic);
	DDX_Check(pDX, IDC_CHECK_FOLLOW, m_ctrlFollow);
	DDX_Text(pDX, IDC_EDIT_ANI, m_strAni);
	DDX_Text(pDX, IDC_EDIT_ROLLSPEEDX, m_strSpeedX);
	DDX_Text(pDX, IDC_EDIT_ROLLSPEEDY, m_strSpeedY);
	DDX_Text(pDX, IDC_EDIT_V1, m_strV1Color);
	DDX_Text(pDX, IDC_EDIT_V2, m_strV2Color);
	DDX_Text(pDX, IDC_EDIT_V3, m_strV3Color);
	DDX_Text(pDX, IDC_EDIT_V4, m_strV4Color);
}

BEGIN_MESSAGE_MAP(CPuzzleDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_COMMAND(ID_MENUITEM_EXIT, OnMenuitemExit)
	ON_WM_TIMER()
	ON_COMMAND(ID_MENUITEM_OPEN, OnMenuitemOpen)
	ON_BN_CLICKED(IDC_BUTTON_EXIT, OnButtonExit)
	ON_BN_CLICKED(IDC_BUTTON_OPEN, OnButtonOpen)
	ON_WM_CLOSE()
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_LBN_SETFOCUS(IDC_LIST_PIC, OnSetfocusListPic)
	ON_LBN_SELCHANGE(IDC_LIST_PIC, OnSelchangeListPic)
	ON_BN_CLICKED(IDC_BUTTON_PICK, OnButtonPick)
	ON_BN_CLICKED(IDC_BUTTON_FILL, OnButtonFill)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, OnButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_ADD_LAYER, OnButtonAddLayer)
	ON_BN_CLICKED(IDC_BUTTON_DELLAYER, OnButtonDellayer)
	ON_BN_CLICKED(IDC_BUTTON_SETLAYER, OnButtonSetlayer)
	ON_BN_CLICKED(IDC_BUTTON_COMBIN_LAYER, OnButtonCombinLayer)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_NEW, OnButtonNew)
	ON_BN_CLICKED(IDC_BUTTON_SET_ANI, OnButtonSetAni)
	ON_BN_CLICKED(IDC_BUTTON_SETROLLSPEED, OnButtonSetrollspeed)
	ON_BN_CLICKED(IDC_BUTTON_ROLL, OnButtonRoll)
	ON_BN_CLICKED(IDC_BUTTON_BGCOLOR, OnButtonBgcolor)
	ON_LBN_SETFOCUS(IDC_LIST_LAYER, OnSetfocusListLayer)
	ON_CBN_EDITCHANGE(IDC_COMBO_SIZE, OnEditchangeComboSize)
	ON_BN_CLICKED(IDC_BUTTON_COUNT, OnButtonCount)
	ON_BN_CLICKED(IDC_BUTTONMODE, OnButtonmode)
	ON_BN_CLICKED(IDC_RADIO_FIRSTLAYER, OnRadioFirstlayer)
	ON_BN_CLICKED(IDC_RADIO_SECONDLAYER, OnRadioSecondlayer)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, OnButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_MODIFY, OnButtonModify)
END_MESSAGE_MAP()

BOOL CPuzzleDlg::OnInitDialog()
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
	
	RECT rect;
	m_picMain.GetWindowRect(&rect);
	_SCR_WIDTH = rect.right -rect.left;
	_SCR_HEIGHT =rect.bottom -rect.top;
	
	extern BOOL GameInit(HWND hWnd);
	GameInit(this->m_picMain.GetSafeHwnd());
	this->SetTimer(WM_TIMER, 30, NULL);
	CMyBitmap::GameCameraCreate();
	this->m_ctrlSlider.SetPos(16);
	this->UpdateData(true);
	m_bShowMiniMap = false;
	m_nMouseOperate = _MOUSE_FILL;
	m_nCurrentIndex = 65535;
	m_bmpPuzzle.SetRoll(false);
	m_bRoll = false;
	this->m_ctrlSize.InsertString(0, "256*256");
	this->m_ctrlSize.InsertString(0, "128*128");
	this->m_ctrlSize.SetCurSel(0);
	this->m_ctrlLayer.SetHorizontalExtent(1024);
	m_bSelectMode = false;
	if(m_iCurLayer ==0)
		((CButton*)(GetDlgItem(IDC_RADIO_FIRSTLAYER)))->SetCheck(TRUE);
	else
		((CButton*)(GetDlgItem(IDC_RADIO_SECONDLAYER)))->SetCheck(FALSE);

	return TRUE;
}

void CPuzzleDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CPuzzleDlg::OnPaint() 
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

HCURSOR CPuzzleDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CPuzzleDlg::OnCancel() 
{
	CDialogExit dialogExit;
	if(IDOK == dialogExit.DoModal())	
	{
		this->EndDialog(0);
	}
	else
	{
		return;
	}
	g_objGameDataSet.Destroy();
	CDialog::OnCancel();
}

void CPuzzleDlg::OnMenuitemExit() 
{
	this->EndDialog(0);
}

void CPuzzleDlg::PuzzleMain()
{
	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer (true, true, m_dwColor);

	CMySize sizeScr;
	sizeScr.iWidth = _SCR_WIDTH;
	sizeScr.iHeight = _SCR_HEIGHT;

	CMyBitmap::GameCameraBuild(sizeScr);

	CMyPos posShow;
	posShow.x = -(m_posView.x - _SCR_WIDTH/2);
	posShow.y = -(m_posView.y - _SCR_HEIGHT/2);
	
	m_bmpPuzzle.Show(posShow.x, posShow.y, this->m_ctrlGrid, this->m_ctrlPos);
	this->ShowMouseOperate();
	this->ShowLayers();
	this->ShowMiniMap();
	this->ShowListPic();

	CMyBitmap::GameCameraSet(_SCR_WIDTH/2, _SCR_HEIGHT/2);

	CMyBitmap::End3D ();
	CMyBitmap::Flip ();
	
	if(IsDlgButtonChecked(IDC_RADIO0)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(1);
	if(IsDlgButtonChecked(IDC_RADIO1)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(2);
	if(IsDlgButtonChecked(IDC_RADIO2)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(4);
	if(IsDlgButtonChecked(IDC_RADIO3)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(8);
	if(IsDlgButtonChecked(IDC_RADIO4)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(16);
	if(IsDlgButtonChecked(IDC_RADIO5)    == BST_CHECKED)
		m_bmpPuzzle.SetZoomInNum(32);

	int nAmount = m_setPuzzle.size();
	for(int i = 0; i < nAmount; i ++)
	{
		LayerInfo* pInfo = m_setPuzzle[i];
		if(pInfo)
			pInfo->bmpPuzzle.SetZoomInNum(m_bmpPuzzle.GetZoomInNum());
	}

	g_objGameDataSet.Process();
	this->Process();
	::MouseProcess();
}

void CPuzzleDlg::OnTimer(UINT nIDEvent) 
{
	this->UpdateData(true);
	PuzzleMain();
	CDialog::OnTimer(nIDEvent);
}

void CPuzzleDlg::OnMenuitemOpen() 
{
}

void CPuzzleDlg::OnButtonExit() 
{
	CDialogExit dialogExit;
	if(IDOK == dialogExit.DoModal())	
	{
		this->EndDialog(0);
	}
	else
	{
		return;
	}
	g_objGameDataSet.Destroy();
	this->EndDialog(0);
}

void CPuzzleDlg::OnOpenPuzzleFile()
{
	
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("拼图文件\0*.pul\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开Puzzle文件"),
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
	m_bmpPuzzle.Load(strFileName);
	this->m_strAni = m_bmpPuzzle.GetAniFile();
	char szTemp[256];
	sprintf(szTemp, "%d", m_bmpPuzzle.GetRoolSpeedX());
	this->m_strSpeedX = szTemp;
	sprintf(szTemp, "%d", m_bmpPuzzle.GetRoolSpeedY());
	this->m_strSpeedY = szTemp;

	this->UpdateData(false);
	this->FlashList();
	this->Reset();
}

void CPuzzleDlg::OnButtonOpen() 
{
	this->OnOpenPuzzleFile();
}

void CPuzzleDlg::OnClose() 
{
	CMyBitmap::GameCameraDestroy();
	this->ClearPuzzleSet();
	CDialog::OnClose();
}

void CPuzzleDlg::Reset()
{
	m_posView.x = _SCR_WIDTH/2;
	m_posView.y = _SCR_HEIGHT/2;
}

void CPuzzleDlg::Process()
{
	if(m_bRoll)
		return;
	if(this->m_ctrlMiniMap)
	{
		if(ProcessMiniMap())
			::MouseProcess();
	}
	this->ProcessOperate();
	CMySize sizePuzzle;
	m_bmpPuzzle.GetSize(sizePuzzle);

	CMyPos posMouse;
	::MouseCheck(posMouse.x, posMouse.y);
	int nOffset = m_ctrlSlider.GetPos();
	if(GetKeyState( VK_LSHIFT ) >> 12 && this == GetActiveWindow())
	{
		if(posMouse.x < 200)
			m_posView.x -= nOffset;
		if(posMouse.x > 600)
			m_posView.x += nOffset;
		if(posMouse.y < 150)
			m_posView.y -= nOffset;
		if(posMouse.y > 450)
			m_posView.y += nOffset;
	}

	if(m_posView.x > sizePuzzle.iWidth - _SCR_WIDTH/2)
		m_posView.x = sizePuzzle.iWidth - _SCR_WIDTH/2;
	if(m_posView.y > sizePuzzle.iHeight - _SCR_HEIGHT/2)
		m_posView.y = sizePuzzle.iHeight - _SCR_HEIGHT/2;

	if(m_posView.x < _SCR_WIDTH/2)
		m_posView.x = _SCR_WIDTH/2;
	if(m_posView.y < _SCR_HEIGHT/2)
		m_posView.y = _SCR_HEIGHT/2;
}

void CPuzzleDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CPuzzleDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, _MOUSE_CLICK);
	
	m_bShowMiniMap = false;
	CDialog::OnLButtonDown(nFlags, point);
}

void CPuzzleDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;
	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, _MOUSE_RIGHTCLICK);
	
	m_bShowMiniMap = false;
	CDialog::OnRButtonDown(nFlags, point);
}

void CPuzzleDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	int x = point.x; 
	int y = point.y;

	extern void	MouseSet (int x, int y, int event);
	MouseSet(x, y, 0);
	m_bLeftButtonDown = nFlags & MK_LBUTTON;
	CDialog::OnMouseMove(nFlags, point);
}

void CPuzzleDlg::ShowMiniMap()
{
	if(this->m_ctrlMiniMap)
	{
		CMySize sizePuzzle;
		m_bmpPuzzle.GetSize(sizePuzzle);
		
		if(sizePuzzle.iHeight == 0)
			sizePuzzle.iHeight = 1;
		if(sizePuzzle.iWidth == 0)
			sizePuzzle.iWidth = 1;

		CMySize sizeMiniMap = {1, 1};
		if(sizePuzzle.iWidth > sizePuzzle.iHeight)
		{
			sizeMiniMap.iWidth = 256;
			sizeMiniMap.iHeight = 256 * sizePuzzle.iHeight / sizePuzzle.iWidth;
		}
		else
		{
			sizeMiniMap.iHeight = 256;
			sizeMiniMap.iWidth = 256 * sizePuzzle.iWidth / sizePuzzle.iHeight;
		}
		
		CMyBitmap::ShowBlock(_SCR_WIDTH - sizeMiniMap.iWidth, 0, _SCR_WIDTH, sizeMiniMap.iHeight, 0x770000ff);
		CMyBitmap::ShowLine(_SCR_WIDTH - sizeMiniMap.iWidth/2, 0, _SCR_WIDTH - sizeMiniMap.iWidth/2, sizeMiniMap.iHeight, 0xffffff00);
		CMyBitmap::ShowLine(_SCR_WIDTH - sizeMiniMap.iWidth, sizeMiniMap.iHeight/2, _SCR_WIDTH, sizeMiniMap.iHeight/2, 0xffffff00);

		CMyPos posIcon = {1, 1};
		posIcon.x = m_posView.x * sizeMiniMap.iWidth / sizePuzzle.iWidth;
		posIcon.y = m_posView.y * sizeMiniMap.iHeight / sizePuzzle.iHeight;

		CMySize sizeFont;
		CMyBitmap::GetFontSize(sizeFont);
		CMyBitmap::ShowString(_SCR_WIDTH - sizeMiniMap.iWidth + posIcon.x - sizeFont.iWidth,
						posIcon.y - sizeFont.iWidth, 0xffffff, "★");
		m_sizeMiniMap = sizeMiniMap;
	}
}

BOOL CPuzzleDlg::ProcessMiniMap()
{
	CMyPos posMouse;
	int nEvent = ::MouseCheck(posMouse.x, posMouse.y);
	if(posMouse.y == 0)
		posMouse.y = 1;

	if((nEvent != _MOUSE_CLICK) && (!(GetKeyState(VK_LCONTROL) >> 12)))
		return false;
	if((posMouse.x < _SCR_WIDTH - m_sizeMiniMap.iWidth) ||
		(posMouse.x > _SCR_WIDTH) ||
		(posMouse.y < 0) ||
		(posMouse.y > m_sizeMiniMap.iHeight))
		return false;

	CMyPos posView = {1, 1};
	CMySize sizePuzzle;
	m_bmpPuzzle.GetSize(sizePuzzle);
	posView.x = sizePuzzle.iWidth * (posMouse.x - _SCR_WIDTH + m_sizeMiniMap.iWidth)/m_sizeMiniMap.iWidth;
	posView.y = sizePuzzle.iHeight * posMouse.y/m_sizeMiniMap.iHeight;
	m_posView = posView;


	if(m_posView.x > sizePuzzle.iWidth - _SCR_WIDTH/2)
		m_posView.x = sizePuzzle.iWidth - _SCR_WIDTH/2;
	if(m_posView.y > sizePuzzle.iHeight - _SCR_HEIGHT/2)
		m_posView.y = sizePuzzle.iHeight - _SCR_HEIGHT/2;

	if(m_posView.x < _SCR_WIDTH/2)
		m_posView.x = _SCR_WIDTH/2;
	if(m_posView.y < _SCR_HEIGHT/2)
		m_posView.y = _SCR_HEIGHT/2;
	return true;
}

void CPuzzleDlg::FlashList()
{
	::ShowWindow(m_ctrlPic.m_hWnd, SW_HIDE);
	this->m_ctrlPic.ResetContent();
	char szAniFile[256];
	strcpy(szAniFile, m_bmpPuzzle.GetAniFile());
	int nIndex=0;

	if(szAniFile[0]=='\0')
		return;
	FILE* fp = fopen(szAniFile, "r");
	if(!fp)
		return;
	while(true)
	{
		char szLine[1024] = "";
		if(EOF == fscanf(fp, "%s\n", szLine))
		{
			fclose(fp);
			break;
		}
			
		char szTitle[MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;
			
		char* p =strchr(szTitle, ']');
		if (p)
			*p = '\0';
		else
		{
			fclose(fp);
			break;
		}
			
		int nFrameAmount = 0;
		if (1 != fscanf(fp, "FrameAmount=%d\n", &nFrameAmount))
		{
			fclose(fp);
			break;
		}
			
		nFrameAmount %= _MAX_FRAME;
			
		for (int i=0; i<nFrameAmount; i++)
		{
			char szFormat[MAX_PATH] = "";
			sprintf(szFormat, "Frame%d=%s\n", i, "%s");
			
			char szFile[MAX_PATH] = "";
			if (1 != fscanf(fp, szFormat, szFile))
			{
				fclose(fp);
				break;
			}			
		}
		this->m_ctrlPic.InsertString(nIndex, szTitle);
		nIndex ++;

	}
	::ShowWindow(m_ctrlPic.m_hWnd, SW_RESTORE);
}

void CPuzzleDlg::ShowListPic()
{
	if(m_nMouseOperate == _MOUSE_MOVELAYER)
		return;
	if((this->m_ctrlMiniPic) ||
		(GetKeyState(VK_LMENU) >> 12))
	{
		int nIndex = this->m_ctrlPic.GetCurSel();
		if(nIndex < 0)
			return;
		char szTitle[64];
		sprintf(szTitle, "Puzzle%d",nIndex);
		CAni* pAni = g_objGameDataSet.GetDataAni(m_bmpPuzzle.GetAniFile(), szTitle);
		if(pAni)
		{
			if(!this->m_ctrlFollow)
			{				
				pAni->ShowEx(0, 0, 0, NULL, m_bmpPuzzle.GetNormalGrideSize()/m_bmpPuzzle.GetZoomInNum(), 
					m_bmpPuzzle.GetNormalGrideSize()/m_bmpPuzzle.GetZoomInNum(),0xFF);
			}
			else
			{
				CMyPos posMouse, posShow, posWorld, posScr, posGrid;
				
				int nEvent = ::MouseCheck(posMouse.x, posMouse.y);
				
				posShow.x = -(m_posView.x - _SCR_WIDTH/2);
				posShow.y = -(m_posView.y - _SCR_HEIGHT/2);
				
				posWorld.x = 	-posShow.x + posMouse.x;
				posWorld.y = 	-posShow.y + posMouse.y;
				
				m_bmpPuzzle.Bmp2Grid(posWorld, posGrid);
				m_bmpPuzzle.Grid2Bmp(posGrid, posScr);
				posScr.x += posShow.x;
				posScr.y += posShow.y;
				CMySize infosize;
				m_bmpPuzzle.GetSizeByGride(infosize);
				pAni->ShowEx(0, posScr.x-infosize.iWidth/m_bmpPuzzle.GetZoomInNum()/2, 
								posScr.y-infosize.iHeight/m_bmpPuzzle.GetZoomInNum()/2, NULL, infosize.iWidth/m_bmpPuzzle.GetZoomInNum(), 
								infosize.iHeight/m_bmpPuzzle.GetZoomInNum(),0xFF);
			}
		}
	}
}

void CPuzzleDlg::OnSetfocusListPic() 
{
	m_bShowMiniMap = true;
}

void CPuzzleDlg::OnSelchangeListPic() 
{
	m_bShowMiniMap = true;
	if(m_bSelectMode)
	{
		HWND hWnd = ::FindWindow(NULL, "Puzzle 2.0 (Edit)");
		if(hWnd)
		{
			::PostMessage(hWnd, WM_MY_MESSAGE, 9527, m_ctrlPic.GetCurSel());		
		}
	}
}

void CPuzzleDlg::ShowMouseOperate()
{
	return;
}

void CPuzzleDlg::OnButtonPick() 
{
	m_nMouseOperate = _MOUSE_PICK;
}

void CPuzzleDlg::OnButtonFill() 
{
	m_nMouseOperate = _MOUSE_FILL;
}

void CPuzzleDlg::OnButtonClear() 
{
	m_nMouseOperate = _MOUSE_CLEAR;
}
void CPuzzleDlg::ProcessOperate()
{
	CMyPos posMouse, posShow, posWorld;

	int nEvent = ::MouseCheck(posMouse.x, posMouse.y);

	posShow.x = -(m_posView.x - _SCR_WIDTH/2);
	posShow.y = -(m_posView.y - _SCR_HEIGHT/2);

	posWorld.x = 	-posShow.x + posMouse.x;
	posWorld.y = 	-posShow.y + posMouse.y;

	if(nEvent == _MOUSE_CLICK)
	{
		switch(m_nMouseOperate)
		{
		case _MOUSE_FILL:
			{
				int nIndex = this->m_ctrlPic.GetCurSel();
				if(nIndex >= 0)
				{
					m_bmpPuzzle.SetGrid(-posWorld.x, -posWorld.y, nIndex,m_iCurLayer);
					DWORD dwDiffuse[4];
					dwDiffuse[0] = atoH(m_strV1Color);
					dwDiffuse[1] = atoH(m_strV2Color);
					dwDiffuse[2] = atoH(m_strV3Color);
					dwDiffuse[3] = atoH(m_strV4Color);
					m_bmpPuzzle.SetDiffuse(-posWorld.x, -posWorld.y,dwDiffuse);
				}
			}
			break;
		case _MOUSE_PICK:
			{
				CMyPos posShow;
				posShow.x = -posWorld.x;
				posShow.y = -posWorld.y;
				int nIndex = m_bmpPuzzle.GetGrid(posShow,m_iCurLayer);
				if(nIndex != 65535)
				{
					this->m_ctrlPic.SetCurSel(nIndex);		 
				}
				if(m_bSelectMode)
				{
					HWND hWnd = ::FindWindow(NULL, "Puzzle 2.0 (Edit)");
					if(hWnd)
					{
						::PostMessage(hWnd, WM_MY_MESSAGE, 9527, m_ctrlPic.GetCurSel());		
					}
				}
			}
			break;

		case _MOUSE_CLEAR:
			{
				m_bmpPuzzle.SetGrid(-posWorld.x, -posWorld.y, 65535,m_iCurLayer);
			}
			break;
		case _MOUSE_MOVELAYER:
			{
				m_nMovingLayer = -1;
			}
			break;
		}
	}
	else if(m_nMouseOperate == _MOUSE_MOVELAYER)
	{
		if((m_nMovingLayer >= 0) && (m_nMovingLayer < m_setPuzzle.size()))
		{
			LayerInfo* pInfo = m_setPuzzle[m_nMovingLayer];
			CMyPos posGrid;
			m_bmpPuzzle.Bmp2Grid(posWorld, posGrid);
			if(IsDlgButtonChecked(IDC_RADIO_LU))
			{
				pInfo->posPuzzle.x = posGrid.x;
				pInfo->posPuzzle.y = posGrid.y;
			}
			else if(IsDlgButtonChecked(IDC_RADIO_LD))
			{
				CMySize sizeGride;
				pInfo->bmpPuzzle.GetSizeByGride(sizeGride);
				pInfo->posPuzzle.x = posGrid.x;
				pInfo->posPuzzle.y = posGrid.y - sizeGride.iHeight;
			}
			else if(IsDlgButtonChecked(IDC_RADIO_RU))
			{
				CMySize sizeGride;
				pInfo->bmpPuzzle.GetSizeByGride(sizeGride);
				pInfo->posPuzzle.x = posGrid.x - sizeGride.iWidth;
				pInfo->posPuzzle.y = posGrid.y;
			}
			else if(IsDlgButtonChecked(IDC_RADIO_RD))
			{
				CMySize sizeGride;
				pInfo->bmpPuzzle.GetSizeByGride(sizeGride);
				pInfo->posPuzzle.x = posGrid.x - sizeGride.iWidth;
				pInfo->posPuzzle.y = posGrid.y - sizeGride.iHeight;
			}
			else
			{
				pInfo->posPuzzle.x = posGrid.x;
				pInfo->posPuzzle.y = posGrid.y;
			}
		}
	}
}

void CPuzzleDlg::OnButtonAddLayer() 
{
	this->OnAddLayer();
}

void CPuzzleDlg::ClearPuzzleSet()
{
	int nAmount = m_setPuzzle.size();
	for(int i = 0; i < nAmount; i ++)
	{
		LayerInfo* pInfo = m_setPuzzle[i];
		SAFE_DELETE(pInfo);
	}
	m_setPuzzle.clear();
}

void CPuzzleDlg::OnAddLayer() 
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("拼图文件\0*.pul\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开Puzzle文件"),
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

	LayerInfo* pInfo = new LayerInfo;
	MYASSERT(pInfo);
	pInfo->bmpPuzzle.Load(strFileName);
	pInfo->bmpPuzzle.SetAniFile(m_bmpPuzzle.GetAniFile());
	pInfo->posPuzzle.x = 0;
	pInfo->posPuzzle.y = 0;
	m_setPuzzle.push_back(pInfo);
	this->m_ctrlLayer.InsertString(m_ctrlLayer.GetCount(), strFileName);
}

void CPuzzleDlg::ShowLayers()
{
	int nAmount = m_setPuzzle.size();
	for(int i = 0; i < nAmount; i ++)
	{
		LayerInfo* pInfo = m_setPuzzle[i];
		if(pInfo)
		{
			CMyPos posLayerShow, posShow;
			posShow.x = -(m_posView.x - _SCR_WIDTH/2);
			posShow.y = -(m_posView.y - _SCR_HEIGHT/2);
			posLayerShow.x = posShow.x + pInfo->posPuzzle.x*m_bmpPuzzle.GetGrideSize();
			posLayerShow.y = posShow.y + pInfo->posPuzzle.y*m_bmpPuzzle.GetGrideSize();
			pInfo->bmpPuzzle.Show(posLayerShow.x, posLayerShow.y, this->m_ctrlGrid, this->m_ctrlPos);
		}
	}
	
}

void CPuzzleDlg::OnButtonDellayer() 
{
	int nIndex = this->m_ctrlLayer.GetCurSel();
	if(nIndex < 0)
		return;
	int nAmount = m_setPuzzle.size();
	if(nIndex >= nAmount)
		return;

	SAFE_DELETE(m_setPuzzle[nIndex]);
	m_setPuzzle.erase(m_setPuzzle.begin()+nIndex);
	this->m_ctrlLayer.DeleteString(nIndex);
}

void CPuzzleDlg::OnButtonSetlayer() 
{
	m_nMouseOperate = _MOUSE_MOVELAYER;
	m_nMovingLayer = this->m_ctrlLayer.GetCurSel();
}

void CPuzzleDlg::OnButtonCombinLayer() 
{
	int nIndex = this->m_ctrlLayer.GetCurSel();
	if(nIndex < 0)
		return;
	int nAmount = m_setPuzzle.size();
	if(nIndex >= nAmount)
		return;
	LayerInfo* pInfo = m_setPuzzle[nIndex];
	if(pInfo)
	{
		m_bmpPuzzle.Unit(&pInfo->bmpPuzzle, pInfo->posPuzzle);
	}

	SAFE_DELETE(m_setPuzzle[nIndex]);
	m_setPuzzle.erase(m_setPuzzle.begin()+nIndex);
	this->m_ctrlLayer.DeleteString(nIndex);			
}

void CPuzzleDlg::OnButtonSave() 
{
    static TCHAR strFileName[MAX_PATH] = TEXT("");
    static TCHAR strPath[MAX_PATH] = TEXT("");

    OPENFILENAME ofn = { sizeof(OPENFILENAME), this->GetSafeHwnd(), NULL,
                         TEXT("拼图文件\0*.pul\0所有文件\0*.*\0\0"), NULL,
                         0, 1, strFileName, MAX_PATH, NULL, 0, strPath,
                         TEXT("打开Puzzle文件"),
                         OFN_FILEMUSTEXIST|OFN_HIDEREADONLY|OFN_NOCHANGEDIR,
						 0, 0,
                         TEXT(".pul"), 0, NULL, NULL };

	try
	{
		if( TRUE != GetSaveFileName( &ofn ) )
		{
			return;
		}
	}
	catch(...)
	{

	}
	m_bmpPuzzle.Save(strFileName);
	this->Reset();	
}
void CPuzzleDlg::OnButtonNew() 
{
	CNewPuzzle objNewPuzzle;
	if(IDOK == objNewPuzzle.DoModal())
	{
		CMySize sizePuzzle={0,0};
		LPTSTR str = objNewPuzzle.m_strH.GetBuffer(1);
		int n = atoi(str);
		if(n < 1)
			return;
		if(n > 1024 )
			return;
		sizePuzzle.iHeight =n;

		str = objNewPuzzle.m_strW.GetBuffer(1);
		n = atoi(str);
		if(n < 1)
			return;
		if(n > 1024 )
			return;
		sizePuzzle.iWidth =n;
		m_bmpPuzzle.SetSize(sizePuzzle, 2);
	}
}

void CPuzzleDlg::OnButtonSetAni() 
{
	m_bmpPuzzle.SetAniFile(this->m_strAni.GetBuffer(0));
	this->FlashList();

}

void CPuzzleDlg::OnButtonSetrollspeed() 
{
	this->UpdateData(false);
	int nSpeedX = ::atoi(this->m_strSpeedX.GetBuffer(1));
	int nSpeedY = ::atoi(this->m_strSpeedY.GetBuffer(1));
	m_bmpPuzzle.SetRollSpeedX(nSpeedX);
	m_bmpPuzzle.SetRollSpeedY(nSpeedY);
}

void CPuzzleDlg::OnButtonRoll() 
{
	m_bRoll = !m_bRoll;
	m_bmpPuzzle.SetRoll(m_bRoll);
	if(m_bRoll)
	{
		m_ctlRoll.SetWindowText("停止");
	}
	else
	{
		m_ctlRoll.SetWindowText("卷动");
		m_posView.x = m_posView.y = 0;
	}
	this->UpdateData(false);
}

void CAboutDlg::OnOK() 
{
	CDialog::OnOK();
}

void CPuzzleDlg::OnOK() 
{
	CDialog::OnOK();
}

void CPuzzleDlg::OnButtonBgcolor() 
{
	CColorDialog* pDialogColor = new CColorDialog;
	if(pDialogColor)
	{
		if(IDOK == pDialogColor->DoModal())
		{
			DWORD dwColor = pDialogColor->GetColor();
			DWORD dwR =  (dwColor&0x00ff0000) >> 16;
			DWORD dwG =  dwColor&0x0000ff00;
			DWORD dwB =  (dwColor&0x000000ff)<<16;
			
			m_dwColor = dwR + dwG + dwB;
		}
		delete pDialogColor;
	}
}

void CPuzzleDlg::OnSetfocusListLayer() 
{
}

void CPuzzleDlg::OnEditchangeComboSize() 
{
}

void CPuzzleDlg::OnButtonCount() 
{
	DWORD dwPic, dwGride;
	m_bmpPuzzle.ReapetRateCount(dwPic, dwGride);
	char szMsg[256];
	sprintf(szMsg, "%d/%d %f", dwGride, dwPic, 1.0f*dwGride/dwPic);
	::MessageBox(this->m_hWnd, szMsg, 0, 0);
}

void CPuzzleDlg::OnButtonmode() 
{
	m_bSelectMode = !m_bSelectMode;
	if(m_bSelectMode)
	{
		m_ctlMode.SetWindowText("编辑模式");
		this->SetWindowText("Puzzle 2.0 (Select)");
	}
	else
	{
		m_ctlMode.SetWindowText("选择模式");
		this->SetWindowText("Puzzle 2.0 (Edit)");
	}
}

LRESULT CPuzzleDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if(message == WM_MY_MESSAGE)
	{
		if(9527 == wParam)
		{
			if(lParam != 65535)
			{
				this->m_ctrlPic.SetCurSel(lParam);		 
			}		
		}
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

void CPuzzleDlg::OnRadioFirstlayer() 
{
	m_iCurLayer =0;
	((CButton*)(GetDlgItem(IDC_RADIO_FIRSTLAYER)))->SetCheck(TRUE);
	((CButton*)(GetDlgItem(IDC_RADIO_SECONDLAYER)))->SetCheck(FALSE);	
}

void CPuzzleDlg::OnRadioSecondlayer() 
{
	m_iCurLayer =1;
	((CButton*)(GetDlgItem(IDC_RADIO_FIRSTLAYER)))->SetCheck(FALSE);
	((CButton*)(GetDlgItem(IDC_RADIO_SECONDLAYER)))->SetCheck(TRUE);	
	
}

void CPuzzleDlg::OnButtonApply() 
{
	UpdateData();	
}

void CPuzzleDlg::OnButtonModify() 
{
}
