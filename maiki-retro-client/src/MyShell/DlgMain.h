#if !defined(AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_)
#define AFX_DLGMAIN_H__7BCFAE77_739A_4B63_8203_299C48F01BF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyList.h"
#include "MyProgress.h"
#include "MySlider.h"
#include "MyStatic.h"
#include "MyGrid.h"
#include "MyCheck.h"
#include "MyImage.h"

#include "DlgQuery.h"
#include "DlgEnemy.h"
#include "DlgMpcGoods.h"
#include "DlgTrade.h"
#include "DlgSetup.h"
#include "DlgGroup.h"
#include "DlgTalk.h"
#include "DlgNpcBuy.h"
#include "DlgNpcFace.h"
#include "DlgDepot.h"
#include "DlgListBox.h"
#include "DlgPk.h"
#include "DlgImprove.h"
#include "DlgEmbed.h"
#include "DlgMsgSend.h"
#include "DlgMsgReceive.h"
#include "DlgMpcBooth.h"
#include "DlgNpcBooth.h"
#include "DlgHawk.h"
#include "DlgLog.h"
#include "DlgEffigy.h"
#include "DlgOther.h"
#include "DlgDice.h"
#include "DlgDiceList.h"
#include "DlgInsHelp.h"
#include "DlgMipmap.h"
#include "DlgMsg.h"
#include "DlgProgress.h"
#include "DlgXp.h"
#include "DlgEmotion.h"
#include "DlgMonsterHeads.h"
#include "DlgAucPackage.h"
#include "DlgBidAuction.h"
#include "DlgAddAuction.h"
#include "DlgIdentify.h"
#include "DlgNpcEquip.h"
#include "DlgTboardList.h"
#include "DlgTboardDetial.h"
#include "DlgTeacherboard.h"
#include "DlgTaskUpItem.h"
#include "DlgPlayerTaskView.h"
#include "DlgPlayerTaskGet.h"
#include "DlgPlayerTaskList.h"
#include "DlgBigmap.h"
#include "DlgKnightage.h"
#include "DlgMonster.h"
#include "DlgMonsterHatch.h"
#include "DlgMonsterDepot.h"
#include "DlgMonsterImprove.h"
#include "DlgMonsterNpc.h"
#include "DlgMonsterEvolve.h"
#include "DlgNorMsg.h"

class CDlgMain : public CDialog
{
public:
	void CloseCurDlg ( int nPos = 0 );
	void ShowChildDlg ();
	void Show ();
	CDlgMain(CWnd* pParent = NULL);
	BOOL		m_bNoMana ;
	
	BOOL		m_bLevRead ;

	BOOL		m_bFactionRead ;

	BOOL		m_bReacord;	
private:
	POINT		m_DlgPnt ;
	CPoint		m_ActPnt ;
	BOOL		m_bItemAct ;
	int			m_nActAmount ;
	DWORD		m_dwLastActTime ;

	BOOL		m_bXpAct ;
	DWORD		m_dwLastXpTime ;

	char		m_strOwnerIni[128] ;

	BOOL		m_bUpHide ;
	BOOL		m_bLeftHide ;
public:
	UINT			m_uCurLDlgID;
	UINT			m_uCurRDlgID;
	UINT			m_uCurMDlgID;
	BOOL			m_bCreate ;

	CDlgEmotion		   m_DlgEmotion;
	CDlgMonsterHeads   m_DlgMonsterHeads;
	CDlgAddAuction     m_DlgAddAucItem;
	CDlgAucPackage	   m_DlgAucPackage;
	CDlgBidAuction	   m_DlgBidAuction;
	CDlgIdentify	   m_DlgIdentify;
	CDlgNpcEquip	   m_DlgNpcEquip;
	CDlgMonsterNpc	   m_DlgMonsterNpc;
	CDlgMonsterImprove m_DlgMonsterImprove;
	CDlgMonsterDepot m_DlgMonsterDepot;
	CDlgMonsterEvolve  m_DlgMonsterEvolve;
	CDlgMonsterHatch m_DlgMonsterHatch;
	CDlgTboardDetial m_DlgAnnounceInfo;
	CDlgTboardList	m_DlgAnnounceList;
	CDlgTeacherBoard m_DlgAnnounceUp;
	CDlgTaskUpItem  m_DlgTaskUpItem;
	CDlgPlayerTaskView m_DlgPlayerTaskView;
	CDlgPlayerTaskGet  m_DlgPlayerTaskUp;
	CDlgPlayerTaskList m_DlgPlayerTaskList;
	CDlgBigmap		m_DlgBigmap;
	CDlgKnightage	m_DlgKnightage;
	CDlgMonster		m_DlgMonster;
	CDlgXp			m_DlgXp;	
	CDlgQuery		m_DlgQuery ;
	CDlgEnemy		m_DlgEnemyFriend ;
	CDlgMpcGoods	m_DlgMpcGoods ;
	CDlgTrade		m_DlgTrade ;
	CDlgSetup		m_DlgSetup ;
	CDlgGroup		m_DlgGroup ;
	CDlgTalk		m_DlgTalk ;
	CDlgNpcBuy		m_DlgNpcBuy ;
	CDlgDepot		m_DlgDepot ;
	CDlgPk			m_DlgPk ;
	CDlgImprove		m_DlgImprove ;
	CDlgEmbed		m_DlgEmbed ;
	CDlgMsgSend		m_DlgMsgSend ;
	CDlgMsgReceive	m_DlgMsgReceive ;
	CDlgMpcBooth	m_DlgMpcBooth ;
	CDlgNpcBooth	m_DlgNpcBooth ;
	CDlgNpcFace		m_DlgNpcFace ;
	CDlgHawk		m_DlgHawk ;
	CDlgOther		m_DlgOther ;
	CDlgDice		m_DlgDice ;
	CDlgDiceList	m_DlgDiceList ;
	CDlgInsHelp		m_DlgInsHelp ;
	CDlgMipmap		m_DlgMipmap ;
	CDlgMsg			m_DlgMsg ;
	CDlgProgress	m_DlgProgress ;
	CDlgNorMsg		m_DlgNorMsgDown;
	CDlgNorMsg      m_DlgNorMsgUp;
	
public:
	void OpenEmbed();
	void OpenNpcFace();
	void OpenImprove(int nType);
	void HeroDie();
	void HeroReborn();
	void PlayXp();
	void OnXpFull();
	void SetRecord( const char* strIniFile );
	void OpenDepot( int nNpcType, OBJID idNpc );
	void PlayItemQUse( int nGridIndex );
	void OnShellEnter();
	void OpenNpcShop ( int nNpcType, OBJID idNpc );
	enum { IDD = IDD_MAIN_DIALOG };
	CMyButton	m_BtnUpHide;
	CMyButton	m_MagicBtn;
	CMyButton	m_FactionBtn;
	CMyButton	m_MonsterBtn;
	CMyButton	m_QueryBtn ;
	CMyButton	m_GoodBtn ;
	CMyButton	m_SetupBtn ;
	CMyButton	m_ChatBtn ;
	CMyButton	m_GroupBtn ;
	CMyButton	m_FriendBtn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void OnMainStones();
	void OnMainEquip();
	void OpenIdentifyDlg();
	void OpenAucPackage(OBJID idNpc);
	void OpenBidAuctionDlg(OBJID idNpc);
	void OpenAddAucItemDlg(OBJID idNpc);
	void OpenMonsterImpDlg(int nMode);
	void OpenMonsterDepot(OBJID idNpc);
	void OpenMonsterEvolve(int nMode);
	void OpenHatchDlg(OBJID idNpc);
	void CloseNpcDlg();
	void OpenAnnounceInfo();
	void OpenAnnounceUp();
	void OpenAnnounceList();
	void OpenTaskUpItem(UCHAR idTask);
	void OpenTaskUpDlg();
	void OpenTaskList(int nKind);
	void ResetMsgLines();
	void ReSetDlgRgn(BOOL bUpHide);
	void WriteRecord();
	void OpenDice( BOOL bOpen );
	void OpenLay();
	void OpenEffigy();
	void OpenBooth( BOOL bOwner );

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnMainQuery();
	afx_msg void OnMainGood();
	afx_msg void OnMainSetup();
	afx_msg void OnMainChat();
	afx_msg void OnMainGroup();
	afx_msg void OnMainMagic();
	afx_msg void OnMainFriend();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnUpHide();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMainMonster();
	afx_msg void OnMainFaction();
	DECLARE_MESSAGE_MAP()
};

#endif
