#include "stdafx.h"
#include "3DSimpleObserver.h"
#include "3DSimpleObserverDlg.h"
#include "Nd_bitmap.h"
#include "GameDataSet.h"
#include "3DRoleData.h"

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

CMy3DSimpleObserverDlg::CMy3DSimpleObserverDlg(CWnd* pParent )
	: CDialog(CMy3DSimpleObserverDlg::IDD, pParent)
{
	m_bHair = FALSE;
	m_bRW = FALSE;
	m_bLW = FALSE;
	m_bSingleAction = FALSE;
	m_strFI = _T("");
	m_strLook = _T("");
	m_bLoop = FALSE;
	m_bMantel = FALSE;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	g_objGameDataSet.Init();
	g_obj3DRoleData.Init();
	m_nZoom = 100;
}

void CMy3DSimpleObserverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_ACTION, m_ctrlAction);
	DDX_Control(pDX, IDC_PIC_MAIN, m_ctrlPic);
	DDX_Check(pDX, IDC_CHECK_HAIR, m_bHair);
	DDX_Check(pDX, IDC_CHECK_RW, m_bRW);
	DDX_Check(pDX, IDC_CHECK_LW, m_bLW);
	DDX_Check(pDX, IDC_CHECK_SINGLE_ACTION, m_bSingleAction);
	DDX_Text(pDX, IDC_EDIT_FI, m_strFI);
	DDX_Text(pDX, IDC_EDIT_LOOK, m_strLook);
	DDX_Check(pDX, IDC_CHECK_LOOP, m_bLoop);
	DDX_Check(pDX, IDC_CHECKMANTEL, m_bMantel);
}

BEGIN_MESSAGE_MAP(CMy3DSimpleObserverDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_EXIT, OnButtonExit)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHECK_HAIR, OnCheckHair)
	ON_BN_CLICKED(IDC_CHECK_RW, OnCheckRw)
	ON_BN_CLICKED(IDC_CHECK_LW, OnCheckLw)
	ON_WM_MOUSEWHEEL()
	ON_CBN_SETFOCUS(IDC_COMBO_ACTION, OnSetfocusComboAction)
	ON_CBN_SELCHANGE(IDC_COMBO_ACTION, OnSelchangeComboAction)
	ON_BN_CLICKED(IDC_CHECK_SINGLE_ACTION, OnCheckSingleAction)
	ON_BN_CLICKED(IDC_BUTTON_RELOAD_ACTION, OnButtonReloadAction)
	ON_BN_CLICKED(IDC_BUTTON_SETLOOK, OnButtonSetlook)
	ON_BN_CLICKED(IDC_RADIO1, OnRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnRadio3)
	ON_BN_CLICKED(IDC_RADIO4, OnRadio4)
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_BN_CLICKED(IDC_BUTTON3, OnButton3)
	ON_BN_CLICKED(IDC_BUTTON4, OnButton4)
	ON_BN_CLICKED(IDC_BUTTON5, OnButton5)
	ON_BN_CLICKED(IDC_BUTTON_IN, OnButtonIn)
	ON_BN_CLICKED(IDC_BUTTON_OUT, OnButtonOut)
	ON_BN_CLICKED(IDC_BUTTON_OUT2, OnButtonOut2)
	ON_BN_CLICKED(IDC_CHECKMANTEL, OnCheckmantel)
END_MESSAGE_MAP()

BOOL CMy3DSimpleObserverDlg::OnInitDialog()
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
	
	extern BOOL GameInit(HWND hWnd);
	GameInit(this->m_ctrlPic.GetSafeHwnd());
	CMyBitmap::GameCameraCreate();
	this->UpdateData(true);

	m_p3DMotion = new C3DMotion;
	m_pBmp = new CMyBitmap;
	MYASSERT(m_p3DMotion);
	MYASSERT(m_pBmp);
	m_p3DMotion->Create("动作/1.c3");
	m_pBmp->Load("背景.BMP");

	this->CreateActionInfo();
	m_obj3DRole.SetLook(2);
	m_obj3DRole.SetArmor(2000000);
	m_nDir = 0;

	m_bRW = true;
	m_obj3DRole.SetRWeapon(50000);
	m_bLW = true;
	m_obj3DRole.SetLWeapon(500000);
	m_bMantel = false;
	
	m_obj3DRole.SetAction(_ACTION_STANDBY);

	m_dwTimeBegin = ::TimeGet();
	this->m_ctrlAction.SetCurSel(0);
	MyActionInfo* pInfo = this->GetActionInfoByIndex(0);
	if(pInfo)
	{
		m_nCurrentAction = pInfo->nActionIndex;
		m_nCurrentAction = pInfo->nActionIndex;
		m_nFrameAmount = m_obj3DRole.SetAction(m_nCurrentAction);
	}
	
	strcpy(m_szCurrentAction, "ERROR");
	m_strFI="33";
	m_strLook="2";
	this->UpdateData(false);
	this->SetTimer(WM_TIMER, 30, NULL);
	m_dwFrameIndex = 0;
	m_dwFrameTime = ::TimeGet();
	m_bPlay = true;
	m_bSlowPlay = false;
	return TRUE;
}

void CMy3DSimpleObserverDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CMy3DSimpleObserverDlg::OnPaint() 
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

HCURSOR CMy3DSimpleObserverDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CMy3DSimpleObserverDlg::OnButtonExit() 
{
	SAFE_DELETE(m_pBmp);
	SAFE_DELETE(m_p3DMotion);
	CMyBitmap::GameFontDestroy();
	g_objGameDataSet.Destroy();
	this->DestroyActionInfo();
	this->EndDialog(0);
}

void CMy3DSimpleObserverDlg::Main()
{
	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer (true, true, D3DCOLOR_XRGB(0, 0, 0xff));

	CMySize sizeScr;
	sizeScr.iWidth = _SCR_WIDTH;
	sizeScr.iHeight = _SCR_HEIGHT;
	CMyBitmap::GameCameraBuild(sizeScr);
	CMyBitmap::GameCameraSet(_SCR_WIDTH/2, _SCR_HEIGHT/2);
	
	this->UpdateData();
	m_pBmp->Show(0, 0);
	this->ProcessAction();
	float fScale = 1.0f*m_nZoom/100.0f;
	int nRotate	= -45*m_nDir-45;
	m_obj3DRole.SetPos(_SCR_WIDTH/2, _SCR_HEIGHT/2+100, 0, nRotate, fScale);
	m_obj3DRole.SetLightOffset(2, 300, -300, -1000, 0.8f, 0.1f, 0.1f, 0.1f);
	
	m_obj3DRole.Draw(_SCR_WIDTH/2, _SCR_HEIGHT/2);
	this->ShowInfo();
	CMyBitmap::End3D ();
	CMyBitmap::Flip ();

	g_objGameDataSet.Process();
	::MouseProcess();
}
BOOL GameInit(HWND hWnd)
{
	if (!CMyBitmap::Init3DEx (	hWnd,
								_SCR_WIDTH,
								_SCR_HEIGHT,
								1,
								1))
		return false;				                  
	
	MYASSERT (CMyBitmap::GameFontCreate());
	return true;
}
void CMy3DSimpleObserverDlg::OnTimer(UINT nIDEvent) 
{
	Main();
	CDialog::OnTimer(nIDEvent);
}
void CMy3DSimpleObserverDlg::CreateActionInfo()
{
	this->DestroyActionInfo();
	char szIniFile[]="ini/Action.ini";
	char szTitle[64], szSubTitle[64];

	int nAmount;
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "Amount");
	MYASSERT(::IniDataGet(szIniFile, szTitle, szSubTitle, nAmount));
	
	int nData;

	char szInfo[128];
	for(int i = 0; i < nAmount; i++)
	{
		MyActionInfo* pInfo = new MyActionInfo;
		MYASSERT(pInfo);

		sprintf(szTitle, "Action%d", i);
		sprintf(szSubTitle, "Index");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubTitle, pInfo->nActionIndex));

		sprintf(szSubTitle, "TimeInterval");
		MYASSERT(::IniDataGet(szIniFile, szTitle, szSubTitle, nData));
		pInfo->dwTimeInterval = nData;

		sprintf(szSubTitle, "Name");
		MYASSERT(::IniStrGet(szIniFile, szTitle, szSubTitle, pInfo->szActionName));
		sprintf(szInfo, "%03u (%s)", pInfo->nActionIndex, pInfo->szActionName);
		this->m_ctrlAction.InsertString(i, szInfo);
		m_setActionInfo.push_back(pInfo);
	}
}
MyActionInfo* CMy3DSimpleObserverDlg::GetActionInfo(int nAction)
{
	int nAmount = m_setActionInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MyActionInfo* pInfo = m_setActionInfo[i];
		if(pInfo)
		{
			if(pInfo->nActionIndex == nAction)
				return pInfo;
		}
	}
	return NULL;
}
MyActionInfo* CMy3DSimpleObserverDlg::GetActionInfoByIndex(int nIndex)
{
	if((nIndex >= 0) && (nIndex < m_setActionInfo.size()))
	{
		return m_setActionInfo[nIndex];
	}
	return NULL;
}
void CMy3DSimpleObserverDlg::DestroyActionInfo()
{
	int nAmount = m_setActionInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MyActionInfo* pInfo = m_setActionInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setActionInfo.clear();
}
int	CMy3DSimpleObserverDlg::GetNextAction(int nAction)
{
 	int nIndex = this->m_ctrlAction.GetCurSel();
	nIndex ++;
	if(nIndex >= m_setActionInfo.size())
		nIndex = 0;

	MyActionInfo* pInfo = this->GetActionInfoByIndex(nIndex);
	if(pInfo)
	{
		this->m_ctrlAction.SetCurSel(nIndex);
		return pInfo->nActionIndex;
		strcpy(m_szCurrentAction, pInfo->szActionName);
	}
	this->m_ctrlAction.SetCurSel(0);
	strcpy(m_szCurrentAction, "ERROR");
	return 100;
}
void CMy3DSimpleObserverDlg::OnCheckHair() 
{
	this->UpdateData(true);
	if(this->m_bHair)
		m_obj3DRole.SetArmet(2119310);
	else
		SAFE_DELETE(m_obj3DRole.m_pArmet);
}

void CMy3DSimpleObserverDlg::OnCheckRw() 
{
	this->UpdateData(true);
}

void CMy3DSimpleObserverDlg::OnCheckLw() 
{
	this->UpdateData(true);
}

BOOL CMy3DSimpleObserverDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) 
{
	if(zDelta > 0)
		m_nDir ++;
	if(zDelta < 0)
		m_nDir --;
	if(m_nDir < 0)
		m_nDir = 7;
	m_nDir = m_nDir % 8;
	return CDialog::OnMouseWheel(nFlags, zDelta, pt);
}

void CMy3DSimpleObserverDlg::OnSetfocusComboAction() 
{
	this->SetFocus();
}

void CMy3DSimpleObserverDlg::ProcessAction()
{
	DWORD dwTimePass =  ::TimeGet() - m_dwTimeBegin;
	DWORD dwFI = 1;
	MyActionInfo* pInfo = this->GetActionInfo(m_nCurrentAction);
	if(pInfo)
	{
		dwFI = pInfo->dwTimeInterval;
	}
	if(m_bSingleAction && m_p3DMotion)
	{
		dwFI = atoi(m_strFI);
	}
	m_dwCurrentFI = dwFI;
	if(dwFI == 0)
		dwFI = 1;
	if(m_bSlowPlay)
		dwFI *= 3;
	if(::TimeGet() - m_dwFrameTime > dwFI  && m_bPlay)
	{
		m_dwFrameIndex ++;
		m_dwFrameTime = ::TimeGet();
	}
	int nFrameIndex = dwTimePass/dwFI;

	if(nFrameIndex >= m_nFrameAmount)
	{
		if(m_bSingleAction && m_p3DMotion)
		{
			m_obj3DRole.m_pArmor->SetMotion(m_p3DMotion);
			m_nFrameAmount = m_p3DMotion->GetFrameAmount();
		}
		else
		{
			if(m_bLoop)
			{
				m_nCurrentAction = this->GetNextAction(m_nCurrentAction);
				{
					int nAmount = m_setActionInfo.size();
					for(int i = 0; i < nAmount; i++)
					{
						MyActionInfo* pInfo = m_setActionInfo[i];
						if(pInfo && pInfo->nActionIndex == m_nCurrentAction)
						{
							strcpy(m_szCurrentAction, pInfo->szActionName);
							break;
						}
					}
				}
				m_nFrameAmount = m_obj3DRole.SetAction(m_nCurrentAction);
				m_dwTimeBegin = ::TimeGet();
				nFrameIndex = 1;
			}
			else
			{
				m_nFrameAmount = m_obj3DRole.SetAction(m_nCurrentAction);
				m_dwTimeBegin = ::TimeGet();
				nFrameIndex = 1;
			}
		}
	}

	m_nCurrentFrameIndex = nFrameIndex;
	m_obj3DRole.SetFrame(m_dwFrameIndex);
}
void CMy3DSimpleObserverDlg::OnSelchangeComboAction() 
{
	int nIndex = this->m_ctrlAction.GetCurSel();
	if(nIndex >= 0)
	{
		MyActionInfo* pInfo = this->GetActionInfoByIndex(nIndex);
		if(pInfo)
		{
			m_dwTimeBegin = ::TimeGet();
			m_nCurrentAction = pInfo->nActionIndex;
			strcpy(m_szCurrentAction, pInfo->szActionName);
			m_nFrameAmount = m_obj3DRole.SetAction(m_nCurrentAction);
		}
	}
}
void CMy3DSimpleObserverDlg::ShowInfo()
{
	static char szMsg[1024] = "";
	
	CMyBitmap::ShowBlock(0, 0, _SCR_WIDTH, 60, 0xff0000ff);
	float fFI = m_dwCurrentFI*1.0/1000;
	float fCost = m_nFrameAmount*m_dwCurrentFI*1.0/1000;
	sprintf(szMsg, "当前动作：名称%s 编号%04d 总祯数%04d 当前祯%04d 祯间隔%04f秒 总耗时%04f秒",
			m_szCurrentAction, m_nCurrentAction, m_nFrameAmount, 
			m_nCurrentFrameIndex, fFI, fCost);
	CMyBitmap::ShowString(10, 10, 0xffff00, szMsg);

	sprintf(szMsg, "当前方向：%d （请使用鼠标滚轮来改变角色的朝向）", m_nDir);
	CMyBitmap::ShowString(10, 30, 0xffff00, szMsg);
}
void CMy3DSimpleObserverDlg::OnCheckSingleAction() 
{
	if(m_bSingleAction && m_p3DMotion)
	{
		m_dwTimeBegin = ::TimeGet();
		m_obj3DRole.m_pArmor->SetMotion(m_p3DMotion);
		m_nFrameAmount = m_p3DMotion->GetFrameAmount();
	}
	else
	{
		m_nFrameAmount = m_obj3DRole.SetAction(m_nCurrentAction);
		m_dwTimeBegin = ::TimeGet();
	}
}

void CMy3DSimpleObserverDlg::OnButtonReloadAction() 
{
	SAFE_DELETE(m_p3DMotion);
	m_p3DMotion = new C3DMotion;
	MYASSERT(m_p3DMotion);
	m_p3DMotion->Create("动作/1.c3");
	if(m_bSingleAction && m_p3DMotion)
	{
		m_dwTimeBegin = ::TimeGet();
		m_obj3DRole.m_pArmor->SetMotion(m_p3DMotion);
		m_nFrameAmount = m_p3DMotion->GetFrameAmount();
	}
}

void CMy3DSimpleObserverDlg::OnButtonSetlook() 
{
	int nLook = atoi(m_strLook);
}

void CMy3DSimpleObserverDlg::OnRadio1() 
{
	m_obj3DRole.SetLook(1);
}

void CMy3DSimpleObserverDlg::OnRadio2() 
{
	m_obj3DRole.SetLook(2);
}

void CMy3DSimpleObserverDlg::OnRadio3() 
{
	m_obj3DRole.SetLook(3);
	
}

void CMy3DSimpleObserverDlg::OnRadio4() 
{
	m_obj3DRole.SetLook(4);
}

void CMy3DSimpleObserverDlg::OnButton1() 
{
	m_bPlay = true;
}

void CMy3DSimpleObserverDlg::OnButton2() 
{
	m_bPlay = false;
}

void CMy3DSimpleObserverDlg::OnButton3() 
{
	m_dwFrameIndex ++;
}

void CMy3DSimpleObserverDlg::OnButton4() 
{
	m_dwFrameIndex --;
}

void CMy3DSimpleObserverDlg::OnButton5() 
{
	m_bSlowPlay = !m_bSlowPlay;
}

void CMy3DSimpleObserverDlg::OnButtonIn() 
{
	if(m_nZoom < 300)
		m_nZoom += 10;
}

void CMy3DSimpleObserverDlg::OnButtonOut() 
{
	if(m_nZoom > 50)
		m_nZoom -= 10;
}

void CMy3DSimpleObserverDlg::OnButtonOut2() 
{
	m_nZoom = 100;
}

void CMy3DSimpleObserverDlg::OnCheckmantel() 
{
	this->UpdateData(true);
	if(this->m_bMantel)
		m_obj3DRole.SetMantle(1);
	else
		SAFE_DELETE(m_obj3DRole.m_pMantle);
}
