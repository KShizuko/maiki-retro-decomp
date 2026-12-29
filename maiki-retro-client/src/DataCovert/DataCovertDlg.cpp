#include "stdafx.h"
#include "DataCovert.h"
#include "DataCovertDlg.h"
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

CDataCovertDlg::CDataCovertDlg(CWnd* pParent )
	: CDialog(CDataCovertDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDataCovertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MSG, m_ctrlListBox);
}

BEGIN_MESSAGE_MAP(CDataCovertDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_COMMAND(ID_MENUITEM_EXIT, OnMenuitemExit)
	ON_WM_KEYDOWN()
	ON_WM_CLOSE()
	ON_COMMAND(ID_MENUITEM_ABOUT, OnMenuitemAbout)
	ON_COMMAND(ID_MENUITEM_ITEMTYPE, OnMenuitemItemtype)
	ON_COMMAND(ID_MENUITEM_SHOPCOVERT, OnMenuitemShopcovert)
	ON_COMMAND(ID_MENUITEM_AUTOALLOT, OnMenuitemAutoallot)
	ON_COMMAND(ID_MENUITEM_CREATE_AUTO_ALLOT, OnMenuitemCreateAutoAllot)
	ON_COMMAND(ID_MENUITEM_LEVELEXP, OnMenuitemLevelexp)
	ON_COMMAND(ID_MENUITEM_ACTION, OnMenuitemAction)
	ON_COMMAND(ID_MENUITEM_USERHELPINFO_C, OnMenuitemUserhelpinfoC)
	ON_COMMAND(ID_MENUITEM_TIPS_C, OnMenuitemTipsC)
	ON_COMMAND(ID_MENUITEM_PETC, OnMenuitemPetc)
	ON_COMMAND(ID_MENUITEM_NAMELIST_C, OnMenuitemNamelistC)
END_MESSAGE_MAP()

BOOL CDataCovertDlg::OnInitDialog()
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
	return TRUE;
}

void CDataCovertDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else if((nID & 0xFFF0) ==  SC_CLOSE)
	{
		return;
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

void CDataCovertDlg::OnPaint() 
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

HCURSOR CDataCovertDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CDataCovertDlg::OnMenuitemExit() 
{
	this->EndDialog(0);	
}

void CDataCovertDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CDataCovertDlg::OnClose() 
{
	this->EndDialog(0);
	CDialog::OnClose();
}

void CDataCovertDlg::OnCancel() 
{
	CDialog::OnCancel();
}

void CDataCovertDlg::AddMsg(char* pszMsg)
{
	const int nMaxLines = 25;
	if(!pszMsg)
		return;
	if(m_ctrlListBox.GetCount() > nMaxLines)
		m_ctrlListBox.DeleteString(0);
	m_ctrlListBox.AddString(pszMsg);
}
void CDataCovertDlg::OnMenuitemAbout() 
{
	this->AddMsg("####游戏数据转换工具(1.0) 如有任何操作疑问或错误请和黄宇航联系！####");
}
#include "ItemData.h"
void CDataCovertDlg::OnMenuitemItemtype() 
{
	char szFile[]="ini/itemtype.ini";
	this->AddMsg("开始转换ItemType数据！");
	FILE* fp = fopen(szFile, "r");
	char szMsg[1024];
	if(!fp)
	{
		sprintf(szMsg, "打开文件：%s出错，操作停止。请确认文件是否存在或被锁定！", szFile);
		this->AddMsg(szMsg);
		return;
	}

	unsigned int uRecordAmount;
	int nReturn = fscanf(fp, "Amount=%u\n", &uRecordAmount);
	if(nReturn <= 0)
	{
		this->AddMsg("读取记录数量失败，操作停止！");
		fclose(fp);
		return;
	}
	ItemTypeInfo* pInfo = new ItemTypeInfo[uRecordAmount];
	if(!pInfo)
	{
		this->AddMsg("分配记录临时内存失败，操作停止！");
		fclose(fp);
		return;
	}

	DWORD i = 0;
	
	for(i = 0; i < uRecordAmount; i++)
	{
		int	nData[50] = {0};
		char	szName[16] = "";
		char	szDesc[128] = "";
		nReturn = fscanf(fp, "%u %s %u %u %u %u %u %u %u %u %u %u %u %u %u %d %d %d %d %d %d %u %u %u %u %u %u %u %u %u %u %u %u %d %u %s\n",
			&nData[0],
			szName,
			&nData[1],
			&nData[2],
			&nData[3],
			&nData[4],
			&nData[5],
			&nData[6],
			&nData[7],
			&nData[8],
			&nData[9],
			&nData[10],
			&nData[11],
			&nData[12],
			&nData[13],
			&nData[14],
			&nData[15],
			&nData[16],
			&nData[17],
			&nData[18],
			&nData[19],
			&nData[20],
			&nData[21],
			&nData[22],
			&nData[23],
			&nData[24],
			&nData[25],
			&nData[26],
			&nData[27],
			&nData[28],
			&nData[29],
			&nData[30],
			&nData[31],
			&nData[32],
			&nData[33],
			szDesc
			);

		if (nReturn != 36)
		{
			sprintf(szMsg, "读取第%u条记录出错，操作停止！", i);
			this->AddMsg(szMsg);
			fclose(fp);
			delete[] pInfo;
			return;
		}

		ItemTypeInfo* pMyInfo = pInfo + i;
		pMyInfo->uID						=	(DWORD)nData[0];
		strcpy(pMyInfo->szName, szName);
		pMyInfo->ucRequiredProfession		=	(unsigned char)nData[1];
		pMyInfo->ucRequiredWeaponSkill		=	(unsigned char)nData[2];
		pMyInfo->ucRequiredLevel			=	(unsigned char)nData[3];
		pMyInfo->ucRequiredSex				=	(unsigned char)nData[4];
		pMyInfo->usRequiredForce			=	(unsigned short)nData[5];
		pMyInfo->usRequiredSpeed			=	(unsigned short)nData[6];
		pMyInfo->usRequiredHealth 			=	(unsigned short)nData[7];
		pMyInfo->usRequiredSoul 			=	(unsigned short)nData[8];
		pMyInfo->ucMonopoly					=	(unsigned char)nData[9];
		pMyInfo->usWeight					=	(unsigned short)nData[10];
		pMyInfo->uPrice						=	nData[11];
		pMyInfo->uLuck						=	nData[12];
		pMyInfo->usMaxAttack				=	(short)nData[13];
		pMyInfo->usMinAttack				=	(short)nData[14];
		pMyInfo->usDefense					=	(short)nData[15];
		pMyInfo->usDexterity				=	(short)nData[16];
		pMyInfo->usDodge					=	(short)nData[17];
		pMyInfo->sLife						=	(short)nData[18];
		pMyInfo->sMana						=	(short)nData[19];
		pMyInfo->usAmount					=	(unsigned short)nData[20];
		pMyInfo->usAmountLimit				=	(unsigned short)nData[21];
		pMyInfo->ucStatus					=	(unsigned char)nData[22];
		pMyInfo->ucGem1						=	(unsigned char)nData[23];
		pMyInfo->ucGem2						=	(unsigned char)nData[24];
		pMyInfo->ucMagic1					=	(unsigned char)nData[25];
		pMyInfo->ucMagic2					=	(unsigned char)nData[26];
		pMyInfo->ucMagic3					=	(unsigned char)nData[27];
		pMyInfo->usMagicAttack				=	(unsigned short)nData[28];
		pMyInfo->usMagicDefence				=	(unsigned short)nData[29];
		pMyInfo->usRange					=	(unsigned short)nData[30];
		pMyInfo->usAttackSpeed				=	(unsigned short)nData[31];
		pMyInfo->usHitarte					=	nData[32];
		pMyInfo->usTarget					=   (unsigned short)nData[33];
		strcpy(pMyInfo->szDesc, szDesc);
	}	
	fclose(fp);
	
	char szDFile[]="ini/itemtype.dat";
	fp = fopen(szDFile, "wb");
	if(!fp)
	{
		sprintf(szMsg, "打开文件：%s出错，操作停止。请确认文件是否被锁定！", szDFile);
		this->AddMsg(szMsg);
		delete[] pInfo;
		return;
	}

	fwrite(&uRecordAmount, sizeof(unsigned int), 1, fp);
	for(i = 0; i < uRecordAmount; i++)
	{
		ItemTypeInfo* pMyInfo = pInfo + i;
		fwrite(&pMyInfo->uID, sizeof(unsigned int), 1, fp);
	}
	fwrite(pInfo, sizeof(ItemTypeInfo), uRecordAmount, fp);

	sprintf(szMsg, "ItemType数据转换成功，文件写入%s，共有%u个记录。", szDFile, uRecordAmount);
	this->AddMsg(szMsg);
	fclose(fp);
	delete[] pInfo;
}

void CDataCovertDlg::OnMenuitemShopcovert() 
{
	char szFile[]="ini/Shop.ini";
	char szDFile[]="ini/Shop.dat";
	char szMsg[128];
	FILE* fp = fopen(szDFile, "wb");
	if(!fp)
	{
		sprintf(szMsg, "打开文件：%s出错，操作停止。请确认文件是否被锁定！", szDFile);
		this->AddMsg(szMsg);
		return;
	}
	this->AddMsg("开始转换Shop数据！");	

	char szTitle[64];
	char szSubTitle[64];
	int nData = 0;

	int nItemTotel = 0;
	DWORD dwShopAmount;
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "Amount");
	if(!::IniDataGet(szFile, szTitle, szSubTitle, nData))
	{
		this->AddMsg("取商店数量出错，操作停止！");
		fclose(fp);
		return;
	}
	dwShopAmount = nData;
	fwrite(&dwShopAmount, sizeof(DWORD), 1, fp);
	for(DWORD i = 0; i < dwShopAmount; i ++)
	{
		sprintf(szTitle, "Shop%d", i);
		strcpy(szSubTitle, "ID");
		if(!::IniDataGet(szFile, szTitle, szSubTitle, nData))
		{
			sprintf(szMsg, "取商店%d ID出错，操作停止。", i);
			this->AddMsg(szMsg);
			fclose(fp);
			return;
		}
		OBJID idShop = nData;
		fwrite(&idShop, sizeof(OBJID), 1, fp);

		char szShopName[_MAX_NAMESIZE];
		strcpy(szSubTitle, "Name");
		if(!::IniStrGet(szFile, szTitle, szSubTitle, szShopName))
		{
			sprintf(szMsg, "取商店%d Name出错，操作停止。", i);
			this->AddMsg(szMsg);
			fclose(fp);
			return;
		}
		fwrite(szShopName, sizeof(char), _MAX_NAMESIZE, fp);

		strcpy(szSubTitle, "Type");
		if(!::IniDataGet(szFile, szTitle, szSubTitle, nData))
		{
			sprintf(szMsg, "取商店%d TYPE出错，操作停止。", i);
			this->AddMsg(szMsg);
			fclose(fp);
			return;
		}
		fwrite(&nData, sizeof(int), 1, fp);

		strcpy(szSubTitle, "ItemAmount");
		if(!::IniDataGet(szFile, szTitle, szSubTitle, nData))
		{
			sprintf(szMsg, "取商店%d ItemAmount出错，操作停止。", i);
			this->AddMsg(szMsg);
			fclose(fp);
			return;
		}
		DWORD dwItemAmount = nData;
		fwrite(&dwItemAmount, sizeof(DWORD), 1, fp);

		for(DWORD dwItemCounter = 0; dwItemCounter < dwItemAmount; dwItemCounter ++)
		{
			sprintf(szSubTitle, "Item%d", dwItemCounter);
			if(!::IniDataGet(szFile, szTitle, szSubTitle, nData))
			{
				sprintf(szMsg, "取商店%d Item%d出错，操作停止。", i, dwItemCounter);
				this->AddMsg(szMsg);
				fclose(fp);
				return;
			}
			OBJID idItem = nData;
			
			fwrite(&idItem, sizeof(OBJID), 1, fp);
			nItemTotel ++;
		}
	}
	sprintf(szMsg, "转换操作完成，一共有%d个商店，%d种物品！", dwShopAmount, nItemTotel);
	this->AddMsg(szMsg);
	sprintf(szMsg, "生成文件存储于%s！", szDFile);
	this->AddMsg(szMsg);
	return;
}

void CDataCovertDlg::OnMenuitemAutoallot() 
{
	char szMsg[128];
	char szIniFile[]="ini/AutoAllot.ini";
	char szDataFile[]="ini/AutoAllot.dat";
	FILE* fpIni = fopen(szIniFile, "r");
	if(!fpIni)
	{
		sprintf(szMsg, "打开文件%s失败！请确认文件存在并不被锁定！", szIniFile);
		this->AddMsg(szMsg);
		return;
	}
	FILE* fpData = fopen(szDataFile, "wb");
	if(!fpData)
	{
		sprintf(szMsg, "打开文件%s失败！请确认文件不被锁定！", szDataFile);
		fclose(fpIni);
		this->AddMsg(szMsg);
		return;
	}

	char szTitle[64]="Header";
	char szSubTitle[256];
	strcpy(szSubTitle, "ProfessionAmount");
	int nData;
	if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
	{
		fclose(fpIni);
		fclose(fpData);
		this->AddMsg("取职业数量失败，请检查Ini格式！");
		return;
	}
	DWORD dwProfessionAmount = (DWORD)nData;

	strcpy(szSubTitle, "LevelAmount");
	if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
	{
		fclose(fpIni);
		fclose(fpData);
		this->AddMsg("取等级数量失败，请检查Ini格式！");
		return;
	}
	DWORD dwLevelAmount = (DWORD)nData;
	fwrite(&dwProfessionAmount, sizeof(DWORD), 1, fpData);
	fwrite(&dwLevelAmount, sizeof(DWORD), 1, fpData);

	int i, j;
	for(i = 0; i < (int)dwProfessionAmount; i ++)
	{
		sprintf(szTitle, "Profession%d", i);
		strcpy(szSubTitle, "ProfessionType");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			sprintf(szMsg, "取%s职业类型出错！", szTitle);
			this->AddMsg(szMsg);
			fclose(fpIni);
			fclose(fpData);
			return;
		}
		DWORD dwData = nData;
		fwrite(&dwData, sizeof(DWORD), 1, fpData);
	}
	
	for(i = 0; i < (int)dwProfessionAmount; i++)
	{
		sprintf(szTitle, "[Profession%d]", i);
		while(true)
		{
			char szLine[512];
			if(EOF == fscanf(fpIni, "%s\n", szLine))
			{
				sprintf(szMsg, "定位职业%d出错！", i);
				this->AddMsg(szMsg);
				fclose(fpIni);
				fclose(fpData);
				return;
			}
			if(strcmp(szLine, szTitle) == 0)
			{
				fscanf(fpIni, "%s\n", szLine);
				break;
			}
		}

		for(j = 0; j < (int)dwLevelAmount; j++)
		{
			int nMyData[4];
			int nNum = fscanf(fpIni, "%d %d %d %d %d\n", &nMyData[0], &nMyData[1], &nMyData[2], &nMyData[3], &nMyData[4]);
			if(nNum != 5 || nMyData[0] != j+1)
			{
				sprintf(szMsg, "定位职业%d, 等级%d出错！", i, j+1);
				this->AddMsg(szMsg);
				fclose(fpIni);
				fclose(fpData);
				return;
			}
			DWORD dwData;
			for(int k = 0; k < 4; k ++)
			{
				dwData = (DWORD)nMyData[k+1];
				fwrite(&dwData, sizeof(DWORD), 1, fpData);
			}
		}
	}
	sprintf(szMsg, "完成数据转换，数据存储于%s中！", szDataFile);
	this->AddMsg(szMsg);
	
	fclose(fpIni);
	fclose(fpData);
}

void CDataCovertDlg::OnMenuitemCreateAutoAllot() 
{
	char szIniFile[]="ini/Test.ini";
	FILE* fp = fopen(szIniFile, "w");		
	if(!fp)
		return;
	fprintf(fp, "%s\n", "[Header]");
	fprintf(fp, "%s\n", "ProfessionAmount=31");
	fprintf(fp, "%s\n", "LevelAmount=120");

	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "\n");

	for(int i = 0; i < 31; i ++)
	{

		fprintf(fp, "[Profession%d]\n", i);
		fprintf(fp, "ProfessionType=%d\n", i+1);

		for(int j = 0; j < 120; j ++)
		{
			fprintf(fp, "%d %d %d %d %d\n", j+1, j+1, j+2, j+3, 0+4);
					
		}
		fprintf(fp, "\n");
	}
	
	fclose(fp);
}

void CDataCovertDlg::OnMenuitemLevelexp() 
{
	const int nMaxLevel = 200;
	DWORD dwExp[nMaxLevel];

	const char szPass[]="★就这样被你蒸熟★";
	char szAniFile[]="ini/LevelExp.ini";
	char szMsg[128];

	FILE* fp = fopen(szAniFile, "r");
	if(!fp)
	{
		sprintf(szMsg, "打开文件%s失败！请确认文件存在并不被锁定！", szAniFile);
		this->AddMsg(szMsg);
		return;
	}

	int nPasswordLength = strlen(szPass);
	for(int i = 0; i < nMaxLevel; i++)
	{
		DWORD nLev = 0;
		if (EOF == fscanf(fp, "%u %u\n",&nLev,&dwExp[i]))
		{
			sprintf(szMsg, "读取第%d行出错, 请检查相关文件！", i);
			this->AddMsg(szMsg);
			return;
		}

		dwExp[i] = dwExp[i]^szPass[i%nPasswordLength];		
	}
	fclose(fp);

	char szDataFile[]="ini/LevelExp.dat";
	fp = fopen(szDataFile, "wb");
	if(!fp)
	{
		sprintf(szMsg, "打开文件%s失败！请确认文件不被锁定！", szDataFile);
		this->AddMsg(szMsg);
		return;
	}

	fwrite(dwExp, sizeof(DWORD), nMaxLevel, fp);
	fclose(fp);

	sprintf(szMsg, "LevelExp转换成功，存储于%s。", szDataFile);
	this->AddMsg(szMsg);
}


void CDataCovertDlg::OnOK() 
{
	CDialog::OnOK();
}

void CDataCovertDlg::OnMenuitemAction() 
{
	char szIniFile[]="ini/Action.ini";
	char szMsg[256];
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		sprintf(szMsg, "打开%s错误，程序退出！", szIniFile);
		this->AddMsg(szMsg);
		return;
	}
	DWORD dwAmount=0;
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		OBJID id = ID_NONE;
		DWORD dwData;
		if (2 == sscanf(szLine, "%u=%u", &id, &dwData))
		{
			dwAmount ++;	
		}
	}
	fclose(fp);

	char szDataFile[]="ini/Action.dat";
	FILE* fpData = fopen(szDataFile, "wb");
	if(!fp)
	{
		sprintf("打开%s错误，程序退出！", szDataFile);
		this->AddMsg(szMsg);
		return;
	}
	fwrite(&dwAmount, sizeof(DWORD), 1, fpData);

	struct 
	{
		DWORD	dwCheck1;
		DWORD	dwActionIndex;
		DWORD	dwCheck2;
		DWORD	dwTimeInterval;
		DWORD	dwCheck3;
	}ActionFileImage;


	fp = fopen(szIniFile, "r");
	if (!fp)
	{
		sprintf("打开%s错误，程序退出！", szIniFile);
		this->AddMsg(szMsg);
		return;
	}
	DWORD dwCounter = 0;
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		DWORD dwIndex;
		DWORD dwTimeInterval;
		if (2 == sscanf(szLine, "%u=%u", &dwIndex, &dwTimeInterval))
		{
			DWORD dwCheck1 = dwIndex * 2 + dwTimeInterval + dwCounter;
			DWORD dwCheck2 = dwCounter*dwCheck1 + dwIndex*dwTimeInterval - dwCounter;
			DWORD dwCheck3 = dwCheck1*dwIndex + dwCheck2*7 + dwTimeInterval*dwCounter;
			ActionFileImage.dwActionIndex = dwIndex;
			ActionFileImage.dwTimeInterval = dwTimeInterval;
			ActionFileImage.dwCheck1 = dwCheck1;
			ActionFileImage.dwCheck2 = dwCheck2;
			ActionFileImage.dwCheck3 = dwCheck3;
			fwrite(&ActionFileImage, sizeof(ActionFileImage), 1, fpData);
			dwCounter ++;
		}
	}
	fclose(fp);

	fclose(fpData);

	sprintf(szMsg, "成功转换%s，共有动作%d个,生成文件位于%s！", szIniFile, dwAmount, szDataFile);
	this->AddMsg(szMsg);
}


void CDataCovertDlg::OnMenuitemUserhelpinfoC() 
{
	this->AddMsg("UserHelpInfo.ini>>>>UserHelpInfo.dat");
	const char szIniFile[] = "ini/UserHelpInfo.ini";
	char	szTitle[64];
	char	szSubTitle[64];
	char	szStr[512];
	int		nData;
	int		i;
	string	str;
	DWORD dwInfoAmount = 0;
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "HelpInfoAmount");
	::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
	dwInfoAmount = nData;

	UserHelpInfo* pInfo = new UserHelpInfo;
	MYASSERT(pInfo);
	DWORD dwStrAmount = 0;
	strcpy(szTitle, "DefaultInfo");
	strcpy(szSubTitle, "HelpLineAmount");
	::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
	dwStrAmount = nData;
	for(i = 0; i < dwStrAmount; i ++)
	{
		sprintf(szSubTitle, "Line%d", i);
		::IniStrGet(szIniFile, szTitle, szSubTitle, szStr);
		str = szStr;
		pInfo->m_setStr.push_back(str);
	}
	m_setUserHelpInfo.push_back(pInfo);

	for(i = 0; i < dwInfoAmount; i ++)
	{
		UserHelpInfo* pInfo = new UserHelpInfo;
		MYASSERT(pInfo);

		sprintf(szTitle, "HelpInfo%d", i);

		strcpy(szSubTitle, "Profession");
		::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
		pInfo->nProfession = nData;

		strcpy(szSubTitle, "MinLevel");
		::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
		pInfo->nMinLevel = nData;

		strcpy(szSubTitle, "MaxLevel");
		::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
		pInfo->nMaxLevel = nData;

		strcpy(szSubTitle,"Sex");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nSex = nData;
		
		strcpy(szSubTitle,"MapId");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nMapId = nData;

		strcpy(szSubTitle,"Status");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nStatus = nData;

		strcpy(szSubTitle,"StatusLevel");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nStatusLevel = nData;

		strcpy(szSubTitle,"ItemTypeId");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nItemType = nData;

		strcpy(szSubTitle,"MagicId");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nMagicId = nData;

		strcpy(szSubTitle,"MagicLevel");
		::IniDataGet(szIniFile,szTitle,szSubTitle,nData);
		pInfo->nMagicLevel = nData;

		strcpy(szSubTitle, "HelpLineAmount");
		::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
		dwStrAmount = nData;

		for(int j = 0; j < dwStrAmount; j ++)
		{
			sprintf(szSubTitle, "Line%d", j);
			::IniStrGet(szIniFile, szTitle, szSubTitle, szStr);
			str = szStr;
			pInfo->m_setStr.push_back(str);
		}
		m_setUserHelpInfo.push_back(pInfo);
	}
	
	const char szDataFile[] = "ini/UserHelpInfo.dat";
	FILE* fp = fopen(szDataFile, "wb");
	if(!fp)
		this->AddMsg("打开文件 ini/UserHelpInfo.dat 写错误");
	char szHeader[32]="UserHelpInfo";
	fwrite(szHeader, sizeof(char), 32, fp);
	DWORD dwVersion = 1000;
	fwrite(&dwVersion, sizeof(DWORD), 1, fp);
	DWORD dwRecordAmount = m_setUserHelpInfo.size();
	fwrite(&dwRecordAmount, sizeof(DWORD), 1, fp);
	for(DWORD dwCounter = 0; dwCounter < dwRecordAmount; dwCounter++)
	{
		UserHelpInfo* pInfo = m_setUserHelpInfo[dwCounter];
		if(pInfo)
		{
			fwrite(&pInfo->nMaxLevel, sizeof(int), 1, fp);
			fwrite(&pInfo->nMinLevel, sizeof(int), 1, fp);
			fwrite(&pInfo->nProfession, sizeof(int), 1, fp);
			fwrite(&pInfo->nSex,sizeof(int),1,fp);
			fwrite(&pInfo->nMapId,sizeof(int),1,fp);
			fwrite(&pInfo->nStatus,sizeof(int),1,fp);
			fwrite(&pInfo->nStatusLevel,sizeof(int),1,fp);
			fwrite(&pInfo->nItemType,sizeof(int),1,fp);
			fwrite(&pInfo->nMagicId,sizeof(int),1,fp);
			fwrite(&pInfo->nMagicLevel,sizeof(int),1,fp);
			
			DWORD dwStrAmount = pInfo->m_setStr.size();
			fwrite(&dwStrAmount, sizeof(DWORD), 1, fp);
			for(DWORD dwStrCounter = 0; dwStrCounter < dwStrAmount; dwStrCounter++)
			{
				DWORD dwLength = pInfo->m_setStr[dwStrCounter].length()+1;
				fwrite(&dwLength, sizeof(DWORD), 1, fp);

				fwrite(pInfo->m_setStr[dwStrCounter].c_str(), sizeof(char), dwLength, fp);
			}
		}
		SAFE_DELETE(pInfo);
	}
	m_setUserHelpInfo.clear();
	this->AddMsg("完成 ini/UserHelpInfo.dat");
	fclose(fp);
}

void CDataCovertDlg::OnMenuitemTipsC() 
{
	this->AddMsg("Tips.ini>>>>Tips.dat");
	const char szIniFile[] = "ini/Tips.ini";
	char	szTitle[64];
	char	szSubTitle[64];
	char	szStr[512];
	int		nData;
	int		i;
	string	str;

	DWORD dwInfoAmount = 0;
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "Amount");
	::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
	dwInfoAmount = nData;

	for(i = 0; i < dwInfoAmount; i ++)
	{
		TipInfo* pInfo = new TipInfo;
		MYASSERT(pInfo);
		sprintf(szTitle, "Tip%d", i);
		sprintf(szSubTitle, "Amount");
		::IniDataGet(szIniFile, szTitle, szSubTitle, nData);
		for(int j = 0; j < nData; j ++)
		{
			sprintf(szSubTitle, "Line%d", j);
			::IniStrGet(szIniFile, szTitle, szSubTitle, szStr);
			pInfo->m_setStr.push_back(string(szStr));
		}
		m_setTipInfo.push_back(pInfo);
	}
	
	const char szDataFile[] = "ini/Tips.dat";
	FILE* fp = fopen(szDataFile, "wb");
	if(!fp)
		this->AddMsg("打开文件 ini/Tips.dat 写错误");
	char szHeader[32]="Tips";
	fwrite(szHeader, sizeof(char), 32, fp);
	DWORD dwVersion = 1000;
	fwrite(&dwVersion, sizeof(DWORD), 1, fp);
	DWORD dwRecordAmount = m_setTipInfo.size();
	fwrite(&dwRecordAmount, sizeof(DWORD), 1, fp);

	for(DWORD dwCounter = 0; dwCounter < dwRecordAmount; dwCounter++)
	{
		TipInfo* pInfo = m_setTipInfo[dwCounter];
		if(pInfo)
		{
			DWORD dwStrAmount = pInfo->m_setStr.size();
			fwrite(&dwStrAmount, sizeof(DWORD), 1, fp);
			for(DWORD dwStrCounter = 0; dwStrCounter < dwStrAmount; dwStrCounter++)
			{
				DWORD dwLength = pInfo->m_setStr[dwStrCounter].length()+1;
				fwrite(&dwLength, sizeof(DWORD), 1, fp);

				fwrite(pInfo->m_setStr[dwStrCounter].c_str(), sizeof(char), dwLength, fp);
			}
		}
		SAFE_DELETE(pInfo);
	}
	m_setTipInfo.clear();
	this->AddMsg("完成 ini/Tips.dat");
	fclose(fp);	
}

void CDataCovertDlg::OnMenuitemPetc() 
{
	this->AddMsg("Pet.ini>>>>Pet.dat");
	const char szIniFile[] = "ini/Pet.Ini";
	
	vector<PetInfo> setPetInfo;
	
	char szTitle[256];
	char szSubTitle[256];
	int i, j;
	int nAmount = 0;
	strcpy(szTitle, "Header");
	strcpy(szSubTitle, "Amount");
	if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nAmount))
	{
		this->AddMsg("Header错误");
		return;
	}

	for(i = 0; i < nAmount; i ++)	
	{
		PetInfo infoPet;
		sprintf(szTitle, "Type%d", i);
		strcpy(szSubTitle, "LocateTargetMethodAmount");
		int nLocateTargetMethodAmount = 0;
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nLocateTargetMethodAmount))
		{
			this->AddMsg("LocateTargetMethodAmount错误");
			return;
		}
		for(j = 0; j < nLocateTargetMethodAmount; j ++)
		{
			int nData;
			sprintf(szSubTitle, "LocateTargetMethod%d", j);
			if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
			{
				this->AddMsg("LocateTargetMethod错误");
				return;
			}
			infoPet.setLocateTargetMethod.push_back(nData);
		}
		int nData;
		strcpy(szSubTitle, "EnvMethod");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			this->AddMsg("EnvMethod错误");
			return;
		}
		infoPet.nEnvMethod = nData;

		strcpy(szSubTitle, "Scale");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			this->AddMsg("Scale错误");
			return;
		}
		infoPet.nScale = nData;

		strcpy(szSubTitle, "AttackRange");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			this->AddMsg("AttackRange错误");
			return;
		}
		infoPet.nAttackRange = nData;

		strcpy(szSubTitle, "AttackInterval");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			this->AddMsg("AttackInterval错误");
			return;
		}
		infoPet.dwAttackInterval = nData;

		strcpy(szSubTitle, "AddSize");
		if(!::IniDataGet(szIniFile, szTitle, szSubTitle, nData))
		{
			this->AddMsg("AddSize错误");
			return;
		}
		infoPet.nAddSize = nData;

		setPetInfo.push_back(infoPet);
		infoPet.setLocateTargetMethod.clear();
	}
	

	const char szDataFile[] = "ini/Pet.Dat";
	FILE* fData = fopen(szDataFile, "wb");
	if(!fData)
	{
		this->AddMsg("打开Pet.Dat错误");
		return;
	}

	nAmount = setPetInfo.size();
	fwrite(&nAmount, sizeof(int), 1, fData);
	for(i = 0; i < nAmount; i ++)
	{
		DWORD dwCheck = 0;
		int nData;
		PetInfo infoPet = setPetInfo[i];
		
		DWORD dwSize = infoPet.setLocateTargetMethod.size();
		fwrite(&dwSize, sizeof(int), 1, fData);
		
		for(j = 0; j < infoPet.setLocateTargetMethod.size(); j++)
		{
			int nMethod = infoPet.setLocateTargetMethod[j];
			fwrite(&nMethod, sizeof(int), 1, fData);
			dwCheck += nMethod;
		}

		fwrite(&infoPet.nEnvMethod, sizeof(int), 1, fData);	
		fwrite(&infoPet.nAddSize, sizeof(int), 1, fData);	
		fwrite(&infoPet.nScale, sizeof(int), 1, fData);	
		fwrite(&infoPet.nAttackRange, sizeof(int), 1, fData);	
		fwrite(&infoPet.dwAttackInterval, sizeof(DWORD), 1, fData);	
		dwCheck = dwSize*dwCheck;
		dwCheck += infoPet.nEnvMethod + infoPet.setLocateTargetMethod.size() * 2 
						+ infoPet.nAddSize + infoPet.nAttackRange * infoPet.dwAttackInterval;
		fwrite(&dwCheck, sizeof(DWORD), 1, fData);	
	}
	fclose(fData);
	this->AddMsg("完成");
}

void CDataCovertDlg::OnMenuitemNamelistC() 
{
	char szFile[]="ini/itemtype.ini";
	this->AddMsg("开始生成ItemNameList.ini数据！");
	FILE* fp = fopen(szFile, "r");
	char szMsg[1024];
	if(!fp)
	{
		sprintf(szMsg, "打开文件：%s出错，操作停止。请确认文件是否存在或被锁定！", szFile);
		this->AddMsg(szMsg);
		return;
	}

	unsigned int uRecordAmount;
	int nReturn = fscanf(fp, "Amount=%u\n", &uRecordAmount);
	if(nReturn <= 0)
	{
		this->AddMsg("读取记录数量失败，操作停止！");
		fclose(fp);
		return;
	}
	ItemTypeInfo* pInfo = new ItemTypeInfo[uRecordAmount];
	if(!pInfo)
	{
		this->AddMsg("分配记录临时内存失败，操作停止！");
		fclose(fp);
		return;
	}

	DWORD i = 0;
	
	for(i = 0; i < uRecordAmount; i++)
	{
		int	nData[50] = {0};
		char	szName[16] = "";
		char	szDesc[128] = "";
		nReturn = fscanf(fp, "%u %s %u %u %u %u %u %u %u %u %u %u %u %u %u %d %d %d %d %d %d %u %u %u %u %u %u %u %u %u %u %u %u %d %u %s\n",
			&nData[0],
			szName,
			&nData[1],
			&nData[2],
			&nData[3],
			&nData[4],
			&nData[5],
			&nData[6],
			&nData[7],
			&nData[8],
			&nData[9],
			&nData[10],
			&nData[11],
			&nData[12],
			&nData[13],
			&nData[14],
			&nData[15],
			&nData[16],
			&nData[17],
			&nData[18],
			&nData[19],
			&nData[20],
			&nData[21],
			&nData[22],
			&nData[23],
			&nData[24],
			&nData[25],
			&nData[26],
			&nData[27],
			&nData[28],
			&nData[29],
			&nData[30],
			&nData[31],
			&nData[32],
			&nData[33],
			szDesc
			);

		if (nReturn != 36)
		{
			sprintf(szMsg, "读取第%u条记录出错，操作停止！", i);
			this->AddMsg(szMsg);
			fclose(fp);
			delete[] pInfo;
			return;
		}
		
		ItemTypeInfo* pMyInfo = pInfo + i;
		pMyInfo->uID						=	(DWORD)nData[0];
		strcpy(pMyInfo->szName, szName);
		pMyInfo->ucRequiredProfession		=	(unsigned char)nData[1];
		pMyInfo->ucRequiredWeaponSkill		=	(unsigned char)nData[2];
		pMyInfo->ucRequiredLevel			=	(unsigned char)nData[3];
		pMyInfo->ucRequiredSex				=	(unsigned char)nData[4];
		pMyInfo->usRequiredForce			=	(unsigned short)nData[5];
		pMyInfo->usRequiredSpeed			=	(unsigned short)nData[6];
		pMyInfo->usRequiredHealth 			=	(unsigned short)nData[7];
		pMyInfo->usRequiredSoul 			=	(unsigned short)nData[8];
		pMyInfo->ucMonopoly					=	(unsigned char)nData[9];
		pMyInfo->usWeight					=	(unsigned short)nData[10];
		pMyInfo->uPrice						=	nData[11];
		pMyInfo->uLuck						=	nData[12];
		pMyInfo->usMaxAttack				=	(short)nData[13];
		pMyInfo->usMinAttack				=	(short)nData[14];
		pMyInfo->usDefense					=	(short)nData[15];
		pMyInfo->usDexterity				=	(short)nData[16];
		pMyInfo->usDodge					=	(short)nData[17];
		pMyInfo->sLife						=	(short)nData[18];
		pMyInfo->sMana						=	(short)nData[19];
		pMyInfo->usAmount					=	(unsigned short)nData[20];
		pMyInfo->usAmountLimit				=	(unsigned short)nData[21];
		pMyInfo->ucStatus					=	(unsigned char)nData[22];
		pMyInfo->ucGem1						=	(unsigned char)nData[23];
		pMyInfo->ucGem2						=	(unsigned char)nData[24];
		pMyInfo->ucMagic1					=	(unsigned char)nData[25];
		pMyInfo->ucMagic2					=	(unsigned char)nData[26];
		pMyInfo->ucMagic3					=	(unsigned char)nData[27];
		pMyInfo->usMagicAttack				=	(unsigned short)nData[28];
		pMyInfo->usMagicDefence				=	(unsigned short)nData[29];
		pMyInfo->usRange					=	(unsigned short)nData[30];
		pMyInfo->usAttackSpeed				=	(unsigned short)nData[31];
		pMyInfo->usHitarte					=	nData[32];
		pMyInfo->usTarget					=   (unsigned short)nData[33];
		strcpy(pMyInfo->szDesc, szDesc);
	}	
	fclose(fp);
	
	char szDFile[]="ini/itemnamelist.ini";
	fp = fopen(szDFile, "wb");
	if(!fp)
	{
		sprintf(szMsg, "打开文件：%s出错，操作停止。请确认文件是否被锁定！", szDFile);
		this->AddMsg(szMsg);
		delete[] pInfo;
		return;
	}

	int nSaveAmount = 0;
	for(i = 0; i < uRecordAmount; i++)
	{

		ItemTypeInfo* pMyInfo = pInfo + i;
		BOOL bNoName = true;
		for(int j = 0;j < i;j++)
		{
			ItemTypeInfo* pCheckInfo = pInfo + j;
			if (pInfo && strcmp(pCheckInfo->szName,pMyInfo->szName) == 0) 
			{
				bNoName = false;
				break;
			}
		}
		if ( !bNoName ) 
			continue;		
		fprintf(fp,"%s\n", pMyInfo->szName);
		nSaveAmount++;
	}

	sprintf(szMsg, "ItemNameList.ini数据生成成功，文件写入%s，共有%u个记录。", szDFile, nSaveAmount);
	this->AddMsg(szMsg);
	fclose(fp);
	delete[] pInfo;
}
