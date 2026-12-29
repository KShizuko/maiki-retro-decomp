#if !defined(AFX_ARCHITECTDLG_H__5CD7480E_FA1C_4CA7_B497_6A496B4C7EF0__INCLUDED_)
#define AFX_ARCHITECTDLG_H__5CD7480E_FA1C_4CA7_B497_6A496B4C7EF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "2DMapCoverObj.h"
#include "2DMapTerrainObj.h"
#include "MapSound.h"
#include "3DMapEffect.h"

class CArchitectDlg : public CDialog
{
public:
	CArchitectDlg(CWnd* pParent = NULL);

	enum { IDD = IDD_ARCHITECT_DIALOG };
	CListBox	m_ctrlList;
	CComboBox	m_ctrlAreaList;
	CSliderCtrl	m_ctrlSliderMouse;
	CStatic	m_ctrlPicMain;
	CString	m_strMouseScrPos;
	CString	m_strMouseOperate;
	CString	m_strAltitude;
	CString	m_strPassage;
	CString	m_strLocateX;
	CString	m_strLocateY;
	BOOL	m_bCover;
	BOOL	m_bTerrain;
	BOOL	m_bScrInfo;
	BOOL	m_bSound;
	BOOL	m_bEffect;
	BOOL	m_bScale2;
	BOOL	m_bScale16;
	BOOL	m_bScale4;
	BOOL	m_bScale8;
	BOOL	m_bRegion;
	BOOL	m_bViewSet;
	BOOL	m_bResource;
	int		m_iLeft;
	int		m_iRight;
	DWORD	m_dwWidth;
	DWORD	m_dwHeight;
	bool	m_bCoverMasked;
	CString	m_StringBuffer;
	int		m_iRange;
	int		m_iVolume;
	unsigned int m_uInterval;
	float	m_fAngleX;
	float	m_fAngleY;
	float	m_fAngleZ;
	float	m_fScaleX;
	float	m_fScaleY;
	float	m_fScaleZ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

public:
	HICON m_hIcon;

	virtual BOOL OnInitDialog();
	virtual BOOL OnIdle( LONG );
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnClose();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnButtonSetmask();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnButtonClrmouse();
	afx_msg void OnButtonClearMask();
	afx_msg void OnButtonLoaddmap();
	afx_msg void OnCheckMinmap();
	afx_msg void OnCheckMask();
	afx_msg void OnButtonInitmask();
	afx_msg void OnButtonSetarea();
	afx_msg void OnButtonSetaltitude();
	afx_msg void OnChangeEditAltitude();
	afx_msg void OnButtonDelexit();
	afx_msg void OnButtonAddexit();
	afx_msg void OnChangeEditLocateX();
	afx_msg void OnChangeEditLocateY();
	afx_msg void OnButtonLocate();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnButtonDelcover();
	afx_msg void OnButtonSavedmap();
	afx_msg void OnButtonDelterrain();
	afx_msg void OnButtonAddlayer();
	afx_msg void OnButtonDellayer();
	afx_msg void OnButtonLayerUp();
	afx_msg void OnButtonLayerDown();
	afx_msg void OnButtonNew();
	afx_msg void OnButtonLoadtmap();
	afx_msg void OnButtonSavetmap();
	afx_msg void OnCheckSound();
	afx_msg void OnCheckEffect();
	afx_msg void OnButtonWorldLocate();
	afx_msg void OnCheckScale2();
	afx_msg void OnCheckScale4();
	afx_msg void OnCheckScale8();
	afx_msg void OnCheckScale16();
	afx_msg void OnCheckRegion();
	afx_msg void OnCheckViewset();
	afx_msg void OnCheckTerrain();
	afx_msg void OnCheckCover();
	afx_msg void OnButtonIndexcounter();
	afx_msg void OnButtonRle();
	afx_msg void OnButton256();
	afx_msg void OnButton128();
	afx_msg void OnButtonCopycover();
	afx_msg void OnButtonPastcover();
	afx_msg void OnCheckResource();
	afx_msg void OnCheckCoverList();	
	afx_msg void OnSysKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSysKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnButtonAll();
	DECLARE_MESSAGE_MAP()
public:
enum
{
	_MOUSE_OPT_NONE				=	0,
	_MOUSE_OPT_SETMASK			=	1,
	_MOUSE_OPT_CLEARMASK		=	2,
	_MOUSE_OPT_SETAREA			=	3,
	_MOUSE_OPT_SETALTITUDE		=	4,
	_MOUSE_OPT_ADDEXIT			=	5,
	_MOUSE_OPT_DELEXIT			=	6,
	_MOUSE_OPT_PUTCOVER			=	7,
	_MOUSE_OPT_DELCOVER			=	8,
	_MOUSE_OPT_PUTTERRAIN		=	9,
	_MOUSE_OPT_DELTERRAIN		=	10,
	_MOUSE_OPT_ADDSOUNDOBJ		=	11,
	_MOUSE_OPT_DELSOUNDOBJ		=	12,
	_MOUSE_OPT_GETSOUNDOBJ		=	13,
	_MOUSE_OPT_ADD3DEFFECT		=   14,
	_MOUSE_OPT_DEL3DEFFECT		=	15,
	_MOUSE_OPT_SELECTREGION		=	16,
	_MOUSE_OPT_ADDREGION		=	17,
	_MOUSE_OPT_DELREGION		=	18,
	_MOUSE_OPT_COPYCOVER		=	19,
	_MOUSE_OPT_PASTCOVER		=	20,
	_MOUSE_OPT_SETRESOURCE		=   21,
	_MOUSE_OPT_DELRESOURCE		=   22,
	_MOUSE_OPT_MODIFY3DEFFECT	=	23,
};
public:
	bool	m_bInMainScr;
	int		m_nMouseOperate;
	int		m_nViewOffsetX;
	int		m_nViewOffsetY;

	CMyPos	m_posMouseStart;
	BOOL	m_bMouseGrideBegin;

	BOOL	m_bLeftButtonDown;
	int		m_nAititude;

	int		m_iAltMouseCount;
	CMyPos	m_arrAltMousePos[4];
	vector<CMyPos>	m_arrCellLine[4];
	int		m_arrLengthOfLine[4];
	vector<int>	m_arrCellTop;
	vector<int>	m_arrCellBottom;
	
	C2DMapCoverObj* m_p2DMapCoverObj;
	vector<C2DMapCoverObj*> m_setMapCoverObj;
	vector<CMyPos> m_setMapCoverObjPos;

	C2DMapTerrainObj* m_p2DMapTerrainObj;
	CMapSound* m_pMapSound;
	C3DMapEffect* m_p3DMapEffect;
	
public:
	void ClearMapCoverObjSet();
	void MyInit();
	void Loop();
	void LoopCover();
	void Destroy();
	void OnOpenDMap();
	void OnSaveDMap();
	void ProcessViewPos();
	void ShowMiniMap();
	BOOL ProcessMiniMap();
	void ProcessMouseGride();
	void ShowMouseGride();
	void EndMouseGride();
	void ProcessTerrain();
	void LoadAreaList();
	void ShowMouseInfo();
	void FlashLayer();
	void OnOpenTMap();
	void OnSaveTMap();
	void ShowStar(CMyPos posShow);
	void SelectOperator();
	void SetAltLineCell(int iNumber);
	void ShowAltLine();
	void ShowAltRage();
	void ResetAltData();
};

#endif
