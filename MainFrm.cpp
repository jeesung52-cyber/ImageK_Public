#include "stdafx.h"
#include "MainFrm.h"

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_SIZE()
    ON_WM_NCCALCSIZE()
    ON_WM_NCHITTEST()
    ON_COMMAND(ID_IMAGE_LOAD, OnImageLoad)
    ON_COMMAND(ID_IMAGE_EXIT, OnImageExit)
    ON_COMMAND(ID_PROFILE_LINE, OnProfileLine)
    ON_COMMAND(ID_PROFILE_RECT, OnProfileRect)
    ON_COMMAND(ID_FILTER_MEAN, OnFilterMean)
    ON_COMMAND(ID_FILTER_MIN, OnFilterMin)
    ON_COMMAND(ID_FILTER_MAX, OnFilterMax)
    ON_COMMAND(ID_LOGOBAR_MAXIMIZE, OnLogoBarMaximize)
    ON_COMMAND(ID_LOGOBAR_CLOSE, OnLogoBarClose)
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
    : m_pImageView(nullptr)
    , m_pInfoView(nullptr)
{
}

CMainFrame::~CMainFrame()
{
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CFrameWnd::PreCreateWindow(cs))
        return FALSE;

    cs.style = WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;
    cs.dwExStyle = 0;
    cs.x = 0;
    cs.y = 0;
    cs.cx = GetSystemMetrics(SM_CXSCREEN);
    cs.cy = GetSystemMetrics(SM_CYSCREEN);

    return TRUE;
}

BOOL CMainFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
    CRect rc;
    GetClientRect(&rc);

    const int LOGO_HEIGHT = 100;
    const int TOOLBAR_HEIGHT = 100;

    if (!m_wndLogoBar.Create(WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
        CRect(0, 0, rc.Width(), LOGO_HEIGHT), this, IDC_LOGOBAR))
    {
        return FALSE;
    }

    if (!m_wndToolBar.Create(WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
        CRect(0, LOGO_HEIGHT, rc.Width(), LOGO_HEIGHT + TOOLBAR_HEIGHT), this, IDC_TOOLBAR))
    {
        return FALSE;
    }

    int splitterTop = LOGO_HEIGHT + TOOLBAR_HEIGHT;
    if (!m_wndSplitter.CreateStatic(this, 1, 2, WS_CHILD | WS_VISIBLE))
    {
        return FALSE;
    }

    if (!m_wndSplitter.CreateView(0, 0, RUNTIME_CLASS(CImageView), CSize(700, 400), pContext))
        return FALSE;

    if (!m_wndSplitter.CreateView(0, 1, RUNTIME_CLASS(CInfoView), CSize(300, 400), pContext))
        return FALSE;

    m_wndSplitter.MoveWindow(0, splitterTop, rc.Width(), rc.Height() - splitterTop);

    m_wndSplitter.SetColumnInfo(0, rc.Width() * 7 / 10, 200);
    m_wndSplitter.SetColumnInfo(1, rc.Width() * 3 / 10, 100);

    m_wndSplitter.RecalcLayout();

    m_pImageView = (CImageView*)m_wndSplitter.GetPane(0, 0);
    m_pInfoView = (CInfoView*)m_wndSplitter.GetPane(0, 1);

    return TRUE;
}

void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
    CFrameWnd::OnSize(nType, cx, cy);

    if (m_wndLogoBar.GetSafeHwnd())
    {
        const int LOGO_HEIGHT = 100;
        const int TOOLBAR_HEIGHT = 100;

        m_wndLogoBar.MoveWindow(0, 0, cx, LOGO_HEIGHT);
        m_wndToolBar.MoveWindow(0, LOGO_HEIGHT, cx, TOOLBAR_HEIGHT);

        int splitterTop = LOGO_HEIGHT + TOOLBAR_HEIGHT;
        if (m_wndSplitter.GetSafeHwnd())
        {
            m_wndSplitter.MoveWindow(0, splitterTop, cx, cy - splitterTop);
            m_wndSplitter.SetColumnInfo(0, cx * 7 / 10, 200);
            m_wndSplitter.SetColumnInfo(1, cx * 3 / 10, 100);
            m_wndSplitter.RecalcLayout();
        }
    }
}

void CMainFrame::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
    if (bCalcValidRects)
        lpncsp->rgrc[0] = lpncsp->rgrc[0];
    CFrameWnd::OnNcCalcSize(bCalcValidRects, lpncsp);
}

LRESULT CMainFrame::OnNcHitTest(CPoint point)
{
    CRect rcWindow;
    GetWindowRect(&rcWindow);

    const int RESIZE_BORDER = 8;
    LRESULT hit = HTCLIENT;

    if (point.y <= rcWindow.top + RESIZE_BORDER)
    {
        if (point.x <= rcWindow.left + RESIZE_BORDER)
            hit = HTTOPLEFT;
        else if (point.x >= rcWindow.right - RESIZE_BORDER)
            hit = HTTOPRIGHT;
        else
            hit = HTTOP;
    }
    else if (point.y >= rcWindow.bottom - RESIZE_BORDER)
    {
        if (point.x <= rcWindow.left + RESIZE_BORDER)
            hit = HTBOTTOMLEFT;
        else if (point.x >= rcWindow.right - RESIZE_BORDER)
            hit = HTBOTTOMRIGHT;
        else
            hit = HTBOTTOM;
    }
    else if (point.x <= rcWindow.left + RESIZE_BORDER)
        hit = HTLEFT;
    else if (point.x >= rcWindow.right - RESIZE_BORDER)
        hit = HTRIGHT;
    else if (point.y <= rcWindow.top + 100)
        hit = HTCAPTION;

    return hit;
}

void CMainFrame::OnLogoBarMaximize()
{
    if (IsZoomed())
        ShowWindow(SW_RESTORE);
    else
        ShowWindow(SW_MAXIMIZE);
}

void CMainFrame::OnLogoBarClose()
{
    PostMessage(WM_CLOSE);
}

void CMainFrame::OnImageLoad()
{
    CFileDialog dlg(TRUE, _T("bmp"), NULL,
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("Image Files (*.bmp;*.jpg;*.jpeg;*.png;*.tif;*.tiff)|*.bmp;*.jpg;*.jpeg;*.png;*.tif;*.tiff|All Files (*.*)|*.*||"));

    if (dlg.DoModal() == IDOK)
    {
        CString filePath = dlg.GetPathName();
        CT2CA pszPath(filePath);
        std::string strPath(pszPath);

        cv::Mat img = cv::imread(strPath, cv::IMREAD_UNCHANGED);
        if (!img.empty())
        {
            m_currentImage = img.clone();
            if (m_pImageView)
                m_pImageView->SetImage(m_currentImage);
            if (m_pInfoView)
                m_pInfoView->UpdateInfo(m_currentImage);
            AfxMessageBox(_T("Image Load Success"), MB_OK | MB_ICONINFORMATION);
        }
        else
        {
            AfxMessageBox(_T("Failed to load image."), MB_OK | MB_ICONERROR);
        }
    }
}

void CMainFrame::OnImageExit()
{
    PostMessage(WM_CLOSE);
}

void CMainFrame::OnProfileLine()
{
    if (m_pImageView)
        m_pImageView->SetDrawMode(1);
}

void CMainFrame::OnProfileRect()
{
    if (m_pImageView)
        m_pImageView->SetDrawMode(2);
}

void CMainFrame::OnFilterMean()
{
    if (m_currentImage.empty())
    {
        AfxMessageBox(_T("No image loaded."), MB_OK | MB_ICONWARNING);
        return;
    }
    if (m_pImageView)
    {
        m_pImageView->ApplyFilter(0);
        m_currentImage = m_pImageView->GetImage();
    }
    if (m_pInfoView)
        m_pInfoView->UpdateInfo(m_currentImage);
}

void CMainFrame::OnFilterMin()
{
    if (m_currentImage.empty())
    {
        AfxMessageBox(_T("No image loaded."), MB_OK | MB_ICONWARNING);
        return;
    }
    if (m_pImageView)
    {
        m_pImageView->ApplyFilter(1);
        m_currentImage = m_pImageView->GetImage();
    }
    if (m_pInfoView)
        m_pInfoView->UpdateInfo(m_currentImage);
}

void CMainFrame::OnFilterMax()
{
    if (m_currentImage.empty())
    {
        AfxMessageBox(_T("No image loaded."), MB_OK | MB_ICONWARNING);
        return;
    }
    if (m_pImageView)
    {
        m_pImageView->ApplyFilter(2);
        m_currentImage = m_pImageView->GetImage();
    }
    if (m_pInfoView)
        m_pInfoView->UpdateInfo(m_currentImage);
}

void CMainFrame::UpdateImageInfo()
{
    if (m_pInfoView)
        m_pInfoView->UpdateInfo(m_currentImage);
}
