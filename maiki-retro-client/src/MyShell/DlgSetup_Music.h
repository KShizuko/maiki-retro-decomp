#if !defined(AFX_DLGSETUP_MUSIC_H__127BD62A_AEFF_4C3F_BCC6_93B34DB77022__INCLUDED_)
#define AFX_DLGSETUP_MUSIC_H__127BD62A_AEFF_4C3F_BCC6_93B34DB77022__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "mybutton.h"
#include "mycheck.h"
#include "mystatic.h"
#include "MySlider.h"

class CDlgSetup_Music : public CDialog
{
public:
	void SetSliderStatic();
	BOOL m_bShow;
	void Show(int x,int y);
	CDlgSetup_Music(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_SETUP_MUSIC };
	CMySlider	m_SliderSound;
	CMySlider	m_SliderMusic;
	CMyStatic	m_StaSound;
	CMyStatic	m_StaMusic;
	CMyCheck	m_SoundChk;
	CMyCheck	m_MusicChk;
	CMyButton	m_SoundRightBtn;
	CMyButton	m_SoundLeftBtn;
	CMyButton	m_MusicRightBtn;
	CMyButton	m_MusicLeftBtn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CPoint m_Pnt;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnChkMusic();
	afx_msg void OnChkSound();
	afx_msg void OnBtnMusicleft();
	afx_msg void OnBtnMusicright();
	afx_msg void OnBtnSoundleft();
	afx_msg void OnBtnSoundright();
	DECLARE_MESSAGE_MAP()
};

#endif
