#if !defined(AFX_TERRAINDIALOG_H__5CEB4EC1_53A6_4C13_9DA5_4E43BF9027DC__INCLUDED_)
#define AFX_TERRAINDIALOG_H__5CEB4EC1_53A6_4C13_9DA5_4E43BF9027DC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

typedef struct
{
	char szDescribe[64];
	char szDataFile[_MAX_PATH];
}TerrainInfo;

#include <vector>
using namespace std;
typedef vector<TerrainInfo*> VECTOR_TERRAIN;

class CTerrainDialog : public CDialog
{
public:
	CTerrainDialog(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TERRAIN };
	CListBox	m_ctrlList;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnButtonHide();
	afx_msg void OnDestroy();
	afx_msg void OnButtonFlash();
	afx_msg void OnButtonAdd();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	VECTOR_TERRAIN m_setTerrain;
	void FlashList();
};

#endif
