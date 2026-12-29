#include "stdafx.h"
#include "Architect.h"
#include "DlgCoverList.h"

#include "3dGamemap.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCoverList::CDlgCoverList(CWnd* pParent )
	: CDialog(CDlgCoverList::IDD, pParent)
{
}


void CDlgCoverList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_COVER, m_CoverList);
}


BEGIN_MESSAGE_MAP(CDlgCoverList, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_RESET, OnButtonReset)
	ON_BN_CLICKED(IDC_BUTTON_LOOKON, OnButtonLookon)
	ON_LBN_DBLCLK(IDC_LIST_COVER, OnDblclkListCover)
END_MESSAGE_MAP()

LRESULT CDlgCoverList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == WM_SHOWWINDOW) 
	{
		if (wParam) 
		{
			SetCoverList();
		}
	}
	else if (message == WM_COMMAND) 
	{
		if (wParam == 1|| wParam == 2) 
			return TRUE;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}


void CDlgCoverList::SetCoverList()
{
	m_CoverList.ResetContent ();
	CInteractiveLayer* pInteractiveLayer = g_objGameMap.GetInteractiveLayer();
	int nIndex = 0;
	if(pInteractiveLayer)
	{
		int nAmount = pInteractiveLayer->GetObjAmount ();
		for(int i=0;i<nAmount;i++)
		{
			CMapObj* pMapObj = pInteractiveLayer->GetObjByIndex (i);
			if (pMapObj) 
			{
				switch(pMapObj->GetObjType ()) 
				{
				case MAP_COVER:
					{
						C2DMapCoverObj* pCoverObj = (C2DMapCoverObj*)pMapObj;
						char szInfo[64]="";
						CMyPos posObj;
						pCoverObj->GetPos (posObj);
						sprintf(szInfo, "%s %d %d",pCoverObj->GetAniTitle (),posObj.x, posObj.y);
						m_CoverList.InsertString (nIndex,szInfo);
						nIndex++;
					}
					break;
				default:
					break;
				}
			}
		}
	}
}
void CDlgCoverList::OnButtonReset() 
{
	CDlgCoverList::SetCoverList ();
}

void CDlgCoverList::OnButtonLookon() 
{
	int nIndex = this->m_CoverList.GetCurSel();
	
	if(nIndex < 0)
		return;
		
	CMyPos posCell={0, 0};
	char strIndex[128];
	m_CoverList.GetText(nIndex, strIndex);	
	
	char szName[64]="";
	sscanf (strIndex,"%s %d %d",&szName,&posCell.x, &posCell.y);

	CMyPos posView;
	g_objGameMap.Cell2World(posCell.x, posCell.y, posView.x, posView.y);
	posView.x -= _SCR_WIDTH/2;
	posView.y -= _SCR_HEIGHT/2;
	g_objGameMap.SetViewPos(posView);
}

void CDlgCoverList::OnDblclkListCover() 
{
	CDlgCoverList::OnButtonLookon();
}
