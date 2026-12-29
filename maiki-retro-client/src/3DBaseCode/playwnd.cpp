//------------------------------------------------------------------------------
// File: PlayWnd.cpp
//
// Desc: DirectShow sample code - a simple audio/video media file player
//       application.  Pause, stop, mute, and fullscreen mode toggle can
//       be performed via keyboard commands.
//
// Copyright (c) 1996-2001 Microsoft Corporation.  All rights reserved.
// Modify by Longee 
//------------------------------------------------------------------------------

#include <dshow.h>
#include <stdio.h>
#include <tchar.h>
#include <atlbase.h>
#include "playwnd.h"
#define REGISTER_FILTERGRAPH
CDXPlayer g_objMediaPlayer;
CDXPlayer::CDXPlayer()
{
	m_pGraphBuilder		= NULL;
	m_pMediaControl		= NULL;
	m_pMediaEventEx		= NULL;
	m_pVideoWindow		= NULL;
	m_pBaseAudio		= NULL;
	m_pBaseVidio		= NULL;
	m_pMediaSeeking		= NULL;
	m_pMediaPosition	= NULL;
	m_pVideoFrameStep	= NULL;

	m_bAudioOnly		= FALSE;
	m_bFullscreen		= FALSE;
	m_bRepeat			= TRUE;
	m_lVolume			= VOLUME_FULL;
	m_dwGraphRegister	= 0;
	m_psCurrent			= _STOPPED;
	m_PlaybackRate		= 1.0;
	m_hWnd				= NULL;
}
CDXPlayer::~CDXPlayer()
{
}
HRESULT CDXPlayer::PlayMovieInWindow(LPTSTR szFile)
{
    USES_CONVERSION;
    WCHAR wFile[MAX_PATH];
    HRESULT hr;

    UpdateWindow(m_hWnd);

    wcscpy(wFile, T2W(szFile));

    JIF(CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, 
                         IID_IGraphBuilder, (void **)&m_pGraphBuilder));

    if(SUCCEEDED(hr))
    {
        JIF(m_pGraphBuilder->RenderFile(wFile, NULL));

        JIF(m_pGraphBuilder->QueryInterface(IID_IMediaControl, (void **)&m_pMediaControl));
        JIF(m_pGraphBuilder->QueryInterface(IID_IMediaEventEx, (void **)&m_pMediaEventEx));
        JIF(m_pGraphBuilder->QueryInterface(IID_IMediaSeeking, (void **)&m_pMediaSeeking));
        JIF(m_pGraphBuilder->QueryInterface(IID_IMediaPosition, (void **)&m_pMediaPosition));

        JIF(m_pGraphBuilder->QueryInterface(IID_IVideoWindow, (void **)&m_pVideoWindow));
        JIF(m_pGraphBuilder->QueryInterface(IID_IBasicVideo, (void **)&m_pBaseVidio));

        JIF(m_pGraphBuilder->QueryInterface(IID_IBasicAudio, (void **)&m_pBaseAudio));

        CheckVisibility();

        JIF(m_pMediaEventEx->SetNotifyWindow((OAHWND)m_hWnd, WM_GRAPHNOTIFY, 0));

        if (!m_bAudioOnly)
        {
            JIF(m_pVideoWindow->put_Owner((OAHWND)m_hWnd));
            JIF(m_pVideoWindow->put_WindowStyle(WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN));

            JIF(InitVideoWindow(1, 1));
            GetFrameStepInterface();
        }

        m_PlaybackRate = 1.0;

#ifdef REGISTER_FILTERGRAPH
        hr = AddGraphToRot(m_pGraphBuilder, &m_dwGraphRegister);
        if (FAILED(hr))
        {
            Msg(TEXT("Failed to register filter graph with ROT!  hr=0x%x"), hr);
            m_dwGraphRegister = 0;
        }
#endif

        JIF(m_pMediaControl->Run());
        m_psCurrent = _RUNNING;
    }

    return hr;
}
HRESULT CDXPlayer::InitVideoWindow(int nMultiplier, int nDivider)
{
    LONG lHeight, lWidth;
    HRESULT hr = S_OK;
    RECT rect;

    if (!m_pBaseVidio)
        return S_OK;

    hr = m_pBaseVidio->GetVideoSize(&lWidth, &lHeight);
    if (hr == E_NOINTERFACE)
        return S_OK;

    lWidth  = lWidth  * nMultiplier / nDivider;
    lHeight = lHeight * nMultiplier / nDivider;

    int nTitleHeight  = GetSystemMetrics(SM_CYCAPTION);
    int nBorderWidth  = GetSystemMetrics(SM_CXBORDER);
    int nBorderHeight = GetSystemMetrics(SM_CYBORDER);

    GetClientRect(m_hWnd, &rect);
    JIF(m_pVideoWindow->SetWindowPosition(rect.left, rect.top, rect.right, rect.bottom));

    return hr;
}
void CDXPlayer::MoveVideoWindow(HWND hWnd)
{
    HRESULT hr;
    if(m_pVideoWindow)
    {
        RECT client;

        GetClientRect(hWnd, &client);
        hr = m_pVideoWindow->SetWindowPosition(client.left, client.top,
                                    client.right, client.bottom);
    }
}
void CDXPlayer::CheckVisibility(void)
{
    long lVisible;
    HRESULT hr;

    if ((!m_pVideoWindow) || (!m_pBaseVidio))
    {
        m_bAudioOnly = TRUE;
        return;
    }
    else
    {
        m_bAudioOnly = FALSE;
    }

    hr = m_pVideoWindow->get_Visible(&lVisible);
    if (FAILED(hr))
    {
        if (hr == E_NOINTERFACE)
        {
            m_bAudioOnly = TRUE;
        }
        else
        {
            Msg(TEXT("Failed(%08lx) in m_pVideoWindow->get_Visible()!\r\n"), hr);
        }
    }
}
void CDXPlayer::PauseClip(void)
{
    if (!m_pMediaControl)
        return;

    if((m_psCurrent == _PAUSED) || (m_psCurrent == _STOPPED))
    {
        if (SUCCEEDED(m_pMediaControl->Run()))
            m_psCurrent = _RUNNING;
    }
    else
    {
        if (SUCCEEDED(m_pMediaControl->Pause()))
            m_psCurrent = _PAUSED;
    }

    UpdateMainTitle();
}
void CDXPlayer::StopClip(void)
{
    HRESULT hr;

    if ((!m_pMediaControl) || (!m_pMediaSeeking))
        return;

    if((m_psCurrent == _PAUSED) || (m_psCurrent == _RUNNING))
    {
        LONGLONG pos = 0;
        hr = m_pMediaControl->Stop();
        m_psCurrent = _STOPPED;

        hr = m_pMediaSeeking->SetPositions(&pos, AM_SEEKING_AbsolutePositioning ,
            NULL, AM_SEEKING_NoPositioning);

        hr = m_pMediaControl->Pause();
    }

    UpdateMainTitle();
}
void CDXPlayer::OpenClip(TCHAR* pszFileName)
{
    HRESULT hr;
    m_psCurrent = _STOPPED;
    m_lVolume = VOLUME_FULL;

    hr = PlayMovieInWindow(pszFileName);

    if (FAILED(hr))
        CloseClip();
}
void CDXPlayer::CloseClip()
{
    HRESULT hr;

    if(m_pMediaControl)
        hr = m_pMediaControl->Stop();

    m_psCurrent = _STOPPED;
    m_bAudioOnly = TRUE;
    m_bFullscreen = FALSE;

    CloseInterfaces();

    m_psCurrent = _INIT;

    RECT rect;
    GetClientRect(m_hWnd, &rect);
    InvalidateRect(m_hWnd, &rect, TRUE);

    UpdateMainTitle();
}

void CDXPlayer::CloseInterfaces(void)
{
    HRESULT hr;

    if(m_pVideoWindow)
    {
        hr = m_pVideoWindow->put_Visible(OAFALSE);
        hr = m_pVideoWindow->put_Owner(NULL);
    }

    if (m_pMediaEventEx)
        hr = m_pMediaEventEx->SetNotifyWindow((OAHWND)NULL, 0, 0);

#ifdef REGISTER_FILTERGRAPH
    if (m_dwGraphRegister)
    {
        RemoveGraphFromRot(m_dwGraphRegister);
        m_dwGraphRegister = 0;
    }
#endif

    SAFE_RELEASE(m_pMediaEventEx);
    SAFE_RELEASE(m_pMediaSeeking);
    SAFE_RELEASE(m_pMediaPosition);
    SAFE_RELEASE(m_pMediaControl);
    SAFE_RELEASE(m_pBaseAudio);
    SAFE_RELEASE(m_pBaseVidio);
    SAFE_RELEASE(m_pVideoWindow);
    SAFE_RELEASE(m_pVideoFrameStep);
    SAFE_RELEASE(m_pGraphBuilder);
}

#ifdef REGISTER_FILTERGRAPH
HRESULT CDXPlayer::AddGraphToRot(IUnknown *pUnkGraph, DWORD *pdwRegister) 
{
    IMoniker * pMoniker;
    IRunningObjectTable *pROT;
    if (FAILED(GetRunningObjectTable(0, &pROT))) 
    {
        return E_FAIL;
    }

    WCHAR wsz[128];
    wsprintfW(wsz, L"FilterGraph %08x pid %08x", (DWORD_PTR)pUnkGraph, 
              GetCurrentProcessId());

    HRESULT hr = CreateItemMoniker(L"!", wsz, &pMoniker);
    if (SUCCEEDED(hr)) 
    {
        hr = pROT->Register(0, pUnkGraph, pMoniker, pdwRegister);
        pMoniker->Release();
    }

    pROT->Release();
    return hr;
}
void CDXPlayer::RemoveGraphFromRot(DWORD pdwRegister)
{
    IRunningObjectTable *pROT;

    if (SUCCEEDED(GetRunningObjectTable(0, &pROT))) 
    {
        pROT->Revoke(pdwRegister);
        pROT->Release();
    }
}
#endif

void CDXPlayer::Msg(TCHAR *szFormat, ...)
{
    TCHAR szBuffer[512];

    va_list pArgs;
    va_start(pArgs, szFormat);
    _vstprintf(szBuffer, szFormat, pArgs);
    va_end(pArgs);

    MessageBox(NULL, szBuffer, TEXT("PlayWnd Sample"), MB_OK);
}

HRESULT CDXPlayer::ToggleMute(void)
{
    HRESULT hr=S_OK;

    if ((!m_pGraphBuilder) || (!m_pBaseAudio))
        return S_OK;

    hr = m_pBaseAudio->get_Volume(&m_lVolume);
    if (hr == E_NOTIMPL)
    {
        return S_OK;
    }
    else if (FAILED(hr))
    {
        Msg(TEXT("Failed to read audio volume!  hr=0x%x\r\n"), hr);
        return hr;
    }

    if (m_lVolume == VOLUME_FULL)
        m_lVolume = VOLUME_SILENCE;
    else
        m_lVolume = VOLUME_FULL;

    JIF(m_pBaseAudio->put_Volume(m_lVolume));

    UpdateMainTitle();
    return hr;
}
void CDXPlayer::UpdateMainTitle(void)
{
}

void CDXPlayer::GetFilename(TCHAR *pszFull, TCHAR *pszFile)
{
    int nLength;
    TCHAR szPath[MAX_PATH]={0};
    BOOL bSetFilename=FALSE;

    _tcscpy(szPath, pszFull);
    nLength = (int) _tcslen(szPath);

    for (int i=nLength-1; i>=0; i--)
    {
        if ((szPath[i] == '\\') || (szPath[i] == '/'))
        {
            szPath[i] = '\0';
            lstrcpy(pszFile, &szPath[i+1]);
            bSetFilename = TRUE;
            break;
        }
    }

    if (!bSetFilename)
        _tcscpy(pszFile, pszFull);
}

HRESULT CDXPlayer::ToggleFullScreen(HWND hWnd)
{
    HRESULT hr=S_OK;
    return hr;
}
BOOL CDXPlayer::GetFrameStepInterface(void)
{
    HRESULT hr;
    IVideoFrameStep *pFSTest = NULL;

    hr = m_pGraphBuilder->QueryInterface(__uuidof(IVideoFrameStep), (PVOID *)&pFSTest);
    if (FAILED(hr))
        return FALSE;

    hr = pFSTest->CanStep(0L, NULL);

    if (hr == S_OK)
    {
        m_pVideoFrameStep = pFSTest;
        return TRUE;
    }
    else
    {
        pFSTest->Release();
        return FALSE;
    }
}

HRESULT CDXPlayer::StepOneFrame(void)
{
    HRESULT hr=S_OK;

    if (m_pVideoFrameStep)
    {
        if (m_psCurrent != State_Paused)
            PauseClip();

        hr = m_pVideoFrameStep->Step(1, NULL);
    }

    return hr;
}
HRESULT CDXPlayer::StepFrames(int nFramesToStep)
{
    HRESULT hr=S_OK;

    if (m_pVideoFrameStep)
    {
        if ((hr = m_pVideoFrameStep->CanStep(nFramesToStep, NULL)) == S_OK)
        {
            if (m_psCurrent != State_Paused)
                PauseClip();

            hr = m_pVideoFrameStep->Step(nFramesToStep, NULL);
        }
    }

    return hr;
}
HRESULT CDXPlayer::ModifyRate(double dRateAdjust)
{
    HRESULT hr=S_OK;
    double dRate;

    if ((m_pMediaPosition) && (dRateAdjust != 0))
    {
		if ((hr = m_pMediaPosition->get_Rate(&dRate)) == S_OK)
		{
            double dNewRate = dRate + dRateAdjust;
			hr = m_pMediaPosition->put_Rate(dNewRate);

            if (SUCCEEDED(hr))
            {
                m_PlaybackRate = dNewRate;
                UpdateMainTitle();
            }
		}
    }

    return hr;
}
HRESULT CDXPlayer::SetRate(double dRate)
{
    HRESULT hr=S_OK;

    if (m_pMediaPosition)
    {
	    hr = m_pMediaPosition->put_Rate(dRate);

        if (SUCCEEDED(hr))
        {
            m_PlaybackRate = dRate;
            UpdateMainTitle();
        }
    }

    return hr;
}
HRESULT CDXPlayer::HandleGraphEvent(void)
{
    LONG evCode, evParam1, evParam2;
    HRESULT hr=S_OK;

    if (!m_pMediaEventEx)
	    return S_OK;

    while(SUCCEEDED(m_pMediaEventEx->GetEvent(&evCode, (LONG_PTR *) &evParam1,
                    (LONG_PTR *) &evParam2, 0)))
    {
        hr = m_pMediaEventEx->FreeEventParams(evCode, evParam1, evParam2);

        if(EC_COMPLETE == evCode)
        {
            LONGLONG pos=0;

            hr = m_pMediaSeeking->SetPositions(&pos, AM_SEEKING_AbsolutePositioning ,
                                   NULL, AM_SEEKING_NoPositioning);
            if (FAILED(hr))
            {
                if (FAILED(hr = m_pMediaControl->Stop()))
                {
                    Msg(TEXT("Failed(0x%08lx) to stop media clip!\r\n"), hr);
                    break;
                }

                if (FAILED(hr = m_pMediaControl->Run()))
                {
                    Msg(TEXT("Failed(0x%08lx) to reset media clip!\r\n"), hr);
                    break;
                }
            }
        }
    }

    return hr;
}
void CDXPlayer::SetPlayerWindow(HWND hWnd)
{
	m_hWnd = hWnd;
}
