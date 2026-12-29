#if !defined(AFX_DLGENEMY_H__E4498A99_19F7_4CEE_9D80_068A76748954__INCLUDED_)
#define AFX_DLGENEMY_H__E4498A99_19F7_4CEE_9D80_068A76748954__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"
#include "MyCheck.h"
#include "MyList.h"
#include "DlgEnmState.h"
#include "DlgSchoolList.h"

class CDlgEnemy : public CDialog
{
public:
	void Show();
	void SetEnemyState();
	void SetEnemyList ();

	CDlgEnemy(CWnd* pParent = NULL);
	BOOL				m_bShow ;
private:
	int					m_nTsStatus;
	CPoint				m_Pnt ;
	int 				m_nPntX ;
	DWORD				m_dwLastShowTime ;
	float				m_fFrameStep ;
	int					m_nFrameMode ;
public:
	void DeleteFriend();
	void DeleteEnemy();
	void SetTeacherBtn();
	void PopCurListChk();
	void SetTsList();
	int m_iShowMode;
	void SetFriendState();
	void SetFriendList();
	CDlgEnmState		m_DlgEnmState ;
	CDlgSchoolList		m_DlgSchoolList;
	int					m_nCurrentQueryIndex ;

	enum { IDD = IDD_DIALOG_ENEMY };
	CMyButton	m_TeacherBtn;
	CMyButton	m_DelStuBtn;
	CMyCheck	m_TeacherListChk;
	CMyCheck	m_EnemyListChk;
	CMyCheck	m_FriendListChk;
	CMyButton	m_AddBtn;
	CMyList	m_EnemyLstData;
	CMyButton	m_EnemyBtnClose;
	CMyButton	m_BtnHelp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void SetTeacherStatus();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnEnemyBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnEnemyBtnFriend();
	afx_msg void OnEnemyBtnAdd();
	afx_msg void OnEnemyBtnEnemy();
	afx_msg void OnEnemyBtnTeacher();
	afx_msg void OnBtnTeacher();
	afx_msg void OnBtnDelstudent();
	DECLARE_MESSAGE_MAP()
};

#endif
