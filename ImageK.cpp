#include "stdafx.h"
#include "ImageK.h"
#include "MainFrm.h"

CImageKApp theApp;

CImageKApp::CImageKApp()
{
}

CImageKApp::~CImageKApp()
{
}

BEGIN_MESSAGE_MAP(CImageKApp, CWinApp)
END_MESSAGE_MAP()

BOOL CImageKApp::InitInstance()
{
    CWinApp::InitInstance();

    SetRegistryKey(_T("ImageK"));

    CMainFrame* pFrame = new CMainFrame;
    m_pMainWnd = pFrame;

    CRect rcDefault(0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    if (!pFrame->Create(NULL, _T("ImageK"), WS_POPUP, rcDefault, NULL, NULL))
    {
        AfxMessageBox(_T("Failed to create main window."), MB_OK | MB_ICONERROR);
        return FALSE;
    }

    pFrame->ShowWindow(SW_SHOWMAXIMIZED);
    pFrame->UpdateWindow();

    return TRUE;
}

int CImageKApp::ExitInstance()
{
    return CWinApp::ExitInstance();
}
