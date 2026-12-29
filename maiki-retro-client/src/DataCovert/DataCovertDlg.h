#if !defined(AFX_DATACOVERTDLG_H__24F32939_1761_45CF_9E6A_397660B093C7__INCLUDED_)
#define AFX_DATACOVERTDLG_H__24F32939_1761_45CF_9E6A_397660B093C7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include <VECTOR>
#include <STRING>
using namespace std;

class CDataCovertDlg : public CDialog
{
public:
	CDataCovertDlg(CWnd* pParent = NULL);

	enum { IDD = IDD_DATACOVERT_DIALOG };
	CListBox	m_ctrlListBox;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	HICON m_hIcon;

	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnMenuitemExit();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnClose();
	virtual void OnCancel();
	afx_msg void OnMenuitemAbout();
	afx_msg void OnMenuitemItemtype();
	afx_msg void OnMenuitemShopcovert();
	afx_msg void OnMenuitemAutoallot();
	afx_msg void OnMenuitemCreateAutoAllot();
	afx_msg void OnMenuitemLevelexp();
	virtual void OnOK();
	afx_msg void OnMenuitemAction();
	afx_msg void OnMenuitemUserhelpinfoC();
	afx_msg void OnMenuitemTipsC();
	afx_msg void OnMenuitemPetc();
	afx_msg void OnMenuitemNamelistC();
	DECLARE_MESSAGE_MAP()
public:
	void AddMsg(char* pszMsg);
	typedef struct 
	{
		int		nProfession;
		int		nMinLevel;
		int		nMaxLevel;
		
		int		nSex;
		int		nMapId;
		int     nStatus;
		int     nStatusLevel;
		int		nItemType;
		int     nMagicId;
		int		nMagicLevel;
		vector<string>m_setStr;
	}UserHelpInfo;
	typedef struct 
	{
		vector<string>m_setStr;
	}TipInfo;

	typedef struct
	{
		vector<int> setLocateTargetMethod;
		int			nEnvMethod;
		int			nScale;
		int			nAttackRange;
		int			nAddSize;
		DWORD		dwAttackInterval;
	}PetInfo;

	vector<UserHelpInfo*> m_setUserHelpInfo;
	vector<TipInfo*> m_setTipInfo;
};

#endif
