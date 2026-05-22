#include "stdafx.h"
#include "LogoBar.h"

BEGIN_MESSAGE_MAP(CLogoBar, CWnd)
    ON_WM_PAINT()
    ON_WM_TIMER()
    ON_WM_LBUTTONDOWN()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CLogoBar::CLogoBar()
{
    m_strTime = _T("00:00:00");
}

CLogoBar::~CLogoBar()
{
    if (m_fontLogo.GetSafeHandle())
        m_fontLogo.DeleteObject();
    if (m_fontTime.GetSafeHandle())
        m_fontTime.DeleteObject();
}

BOOL CLogoBar::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID)
{
    if (!CWnd::Create(NULL, _T(""), dwStyle, rect, pParentWnd, nID))
        return FALSE;

    SetTimer(IDC_TIMER_CLOCK, 1000, NULL);

    return TRUE;
}

BOOL CLogoBar::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(45, 45, 48));
    return TRUE;
}

void CLogoBar::OnPaint()
{
    CPaintDC dc(this);
    CRect rc;
    GetClientRect(&rc);

    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap memBmp;
    memBmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

    memDC.FillSolidRect(&rc, RGB(45, 45, 48));

    CFont* pOldFont = nullptr;
    if (!m_fontLogo.GetSafeHandle())
    {
        LOGFONT lf = { 0 };
        lf.lfHeight = 32;
        lf.lfWeight = FW_BOLD;
        lf.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lf.lfFaceName, L"Arial");
        m_fontLogo.CreateFontIndirect(&lf);
    }
    pOldFont = memDC.SelectObject(&m_fontLogo);
    memDC.SetTextColor(RGB(255, 255, 255));
    memDC.SetBkMode(TRANSPARENT);

    CRect rcLogo(20, 0, 300, rc.Height());
    memDC.DrawText(_T("Image K"), &rcLogo, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    if (!m_fontTime.GetSafeHandle())
    {
        LOGFONT lf = { 0 };
        lf.lfHeight = 28;
        lf.lfWeight = FW_NORMAL;
        lf.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lf.lfFaceName, L"Consolas");
        m_fontTime.CreateFontIndirect(&lf);
    }
    memDC.SelectObject(&m_fontTime);
    memDC.SetTextColor(RGB(200, 200, 200));

    CRect rcTime(0, 0, rc.Width(), rc.Height());
    memDC.DrawText(m_strTime, &rcTime, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    int btnWidth = 50;
    int btnHeight = 50;
    int btnY = (rc.Height() - btnHeight) / 2;

    m_rcMaximize = CRect(rc.Width() - btnWidth * 2 - 30, btnY,
        rc.Width() - btnWidth - 30, btnY + btnHeight);
    m_rcClose = CRect(rc.Width() - btnWidth - 10, btnY,
        rc.Width() - 10, btnY + btnHeight);

    memDC.FillSolidRect(&m_rcMaximize, RGB(55, 55, 58));
    memDC.Draw3dRect(&m_rcMaximize, RGB(80, 80, 85), RGB(30, 30, 33));

    {
        CFont btnFont;
        LOGFONT lfBtn = { 0 };
        lfBtn.lfHeight = 20;
        lfBtn.lfWeight = FW_NORMAL;
        lfBtn.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lfBtn.lfFaceName, L"Arial");
        btnFont.CreateFontIndirect(&lfBtn);
        memDC.SelectObject(&btnFont);
        memDC.SetTextColor(RGB(255, 255, 255));
        memDC.SetBkMode(TRANSPARENT);

        CRect rcMaxText = m_rcMaximize;
        rcMaxText.DeflateRect(8, 8, 8, 8);
        memDC.DrawText(_T("\u25A1"), &rcMaxText, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    memDC.FillSolidRect(&m_rcClose, RGB(180, 40, 40));
    memDC.Draw3dRect(&m_rcClose, RGB(200, 60, 60), RGB(140, 20, 20));

    {
        CFont btnFont;
        LOGFONT lfBtn = { 0 };
        lfBtn.lfHeight = 24;
        lfBtn.lfWeight = FW_BOLD;
        lfBtn.lfCharSet = DEFAULT_CHARSET;
        wcscpy_s(lfBtn.lfFaceName, L"Arial");
        btnFont.CreateFontIndirect(&lfBtn);
        memDC.SelectObject(&btnFont);
        memDC.SetTextColor(RGB(255, 255, 255));
        memDC.SetBkMode(TRANSPARENT);

        CRect rcCloseText = m_rcClose;
        rcCloseText.DeflateRect(8, 8, 8, 8);
        memDC.DrawText(_T("\u2715"), &rcCloseText, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    if (pOldFont)
        memDC.SelectObject(pOldFont);

    dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOldBmp);
}

void CLogoBar::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == IDC_TIMER_CLOCK)
    {
        SYSTEMTIME st;
        GetLocalTime(&st);
        m_strTime.Format(_T("%02d:%02d:%02d"), st.wHour, st.wMinute, st.wSecond);
        Invalidate(FALSE);
    }
    CWnd::OnTimer(nIDEvent);
}

void CLogoBar::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_rcMaximize.PtInRect(point))
    {
        GetParent()->PostMessage(WM_COMMAND, ID_LOGOBAR_MAXIMIZE, 0);
    }
    else if (m_rcClose.PtInRect(point))
    {
        GetParent()->PostMessage(WM_COMMAND, ID_LOGOBAR_CLOSE, 0);
    }
    CWnd::OnLButtonDown(nFlags, point);
}
