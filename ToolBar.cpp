#include "stdafx.h"
#include "ToolBar.h"

BEGIN_MESSAGE_MAP(CImageKToolBar, CWnd)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CImageKToolBar::CImageKToolBar()
    : m_nHoverIndex(-1)
{
}

CImageKToolBar::~CImageKToolBar()
{
}

BOOL CImageKToolBar::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID)
{
    return CWnd::Create(NULL, _T(""), dwStyle, rect, pParentWnd, nID);
}

BOOL CImageKToolBar::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(60, 60, 65));
    return TRUE;
}

void CImageKToolBar::OnPaint()
{
    CPaintDC dc(this);
    CRect rc;
    GetClientRect(&rc);

    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap memBmp;
    memBmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

    memDC.FillSolidRect(&rc, RGB(60, 60, 65));

    CFont font;
    LOGFONT lf = { 0 };
    lf.lfHeight = 26;
    lf.lfWeight = FW_SEMIBOLD;
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Arial");
    font.CreateFontIndirect(&lf);

    CFont* pOldFont = memDC.SelectObject(&font);
    memDC.SetBkMode(TRANSPARENT);

    int btnWidth = (rc.Width() - 60) / 3;
    int spacing = 20;
    int startX = 20;

    m_rcBtnImage = CRect(startX, 10, startX + btnWidth, rc.Height() - 10);
    m_rcBtnProfile = CRect(startX + btnWidth + spacing, 10, startX + 2 * btnWidth + spacing, rc.Height() - 10);
    m_rcBtnFilter = CRect(startX + 2 * (btnWidth + spacing), 10, startX + 3 * btnWidth + 2 * spacing, rc.Height() - 10);

    struct {
        CRect* rc;
        LPCTSTR text;
        int index;
    } buttons[] = {
        { &m_rcBtnImage, _T("Image \u25BC"), 0 },
        { &m_rcBtnProfile, _T("Profile Tool \u25BC"), 1 },
        { &m_rcBtnFilter, _T("Filter \u25BC"), 2 },
    };

    for (auto& btn : buttons)
    {
        COLORREF bgColor = (m_nHoverIndex == btn.index) ? RGB(90, 90, 100) : RGB(75, 75, 80);
        memDC.FillSolidRect(btn.rc, bgColor);
        memDC.Draw3dRect(btn.rc, RGB(100, 100, 108), RGB(45, 45, 50));

        if (m_nHoverIndex == btn.index)
        {
            memDC.SetTextColor(RGB(255, 255, 255));
        }
        else
        {
            memDC.SetTextColor(RGB(220, 220, 220));
        }
        memDC.DrawText(btn.text, btn.rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    memDC.SelectObject(pOldFont);
    dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOldBmp);
    font.DeleteObject();
}

void CImageKToolBar::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_rcBtnImage.PtInRect(point))
        ShowImageMenu(point);
    else if (m_rcBtnProfile.PtInRect(point))
        ShowProfileMenu(point);
    else if (m_rcBtnFilter.PtInRect(point))
        ShowFilterMenu(point);

    CWnd::OnLButtonDown(nFlags, point);
}

void CImageKToolBar::OnMouseMove(UINT nFlags, CPoint point)
{
    int oldHover = m_nHoverIndex;
    m_nHoverIndex = -1;

    if (m_rcBtnImage.PtInRect(point))
        m_nHoverIndex = 0;
    else if (m_rcBtnProfile.PtInRect(point))
        m_nHoverIndex = 1;
    else if (m_rcBtnFilter.PtInRect(point))
        m_nHoverIndex = 2;

    if (oldHover != m_nHoverIndex)
        Invalidate(FALSE);

    if (m_nHoverIndex == -1)
        SetCursor(LoadCursor(NULL, IDC_ARROW));

    CWnd::OnMouseMove(nFlags, point);
}

void CImageKToolBar::ShowImageMenu(CPoint pt)
{
    CMenu menu;
    menu.CreatePopupMenu();
    menu.AppendMenu(MF_STRING, ID_IMAGE_LOAD, _T("Load"));
    menu.AppendMenu(MF_STRING, ID_IMAGE_EXIT, _T("Exit"));

    ClientToScreen(&pt);
    menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, GetParent());
    menu.DestroyMenu();
}

void CImageKToolBar::ShowProfileMenu(CPoint pt)
{
    CMenu menu;
    menu.CreatePopupMenu();
    menu.AppendMenu(MF_STRING, ID_PROFILE_LINE, _T("Line"));
    menu.AppendMenu(MF_STRING, ID_PROFILE_RECT, _T("Rect"));

    ClientToScreen(&pt);
    menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, GetParent());
    menu.DestroyMenu();
}

void CImageKToolBar::ShowFilterMenu(CPoint pt)
{
    CMenu menu;
    menu.CreatePopupMenu();
    menu.AppendMenu(MF_STRING, ID_FILTER_MEAN, _T("Mean"));
    menu.AppendMenu(MF_STRING, ID_FILTER_MIN, _T("Min"));
    menu.AppendMenu(MF_STRING, ID_FILTER_MAX, _T("Max"));

    ClientToScreen(&pt);
    menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, GetParent());
    menu.DestroyMenu();
}
