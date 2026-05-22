#include "stdafx.h"
#include "InfoView.h"

IMPLEMENT_DYNCREATE(CInfoView, CView)

BEGIN_MESSAGE_MAP(CInfoView, CView)
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CInfoView::CInfoView()
{
    m_strImageSize = _T("No Image Loaded");
    m_strColorType = _T("");
}

CInfoView::~CInfoView()
{
}

BOOL CInfoView::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(55, 55, 60));
    return TRUE;
}

void CInfoView::OnDraw(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);

    CDC memDC;
    memDC.CreateCompatibleDC(pDC);
    CBitmap memBmp;
    memBmp.CreateCompatibleBitmap(pDC, rc.Width(), rc.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

    memDC.FillSolidRect(&rc, RGB(55, 55, 60));

    CFont fontTitle, fontInfo;
    LOGFONT lf = { 0 };
    lf.lfHeight = 22;
    lf.lfWeight = FW_BOLD;
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Arial");
    fontTitle.CreateFontIndirect(&lf);

    LOGFONT lfInfo = { 0 };
    lfInfo.lfHeight = 18;
    lfInfo.lfWeight = FW_NORMAL;
    lfInfo.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lfInfo.lfFaceName, L"Arial");
    fontInfo.CreateFontIndirect(&lfInfo);

    int yPos = 20;
    int xMargin = 20;

    memDC.SetBkMode(TRANSPARENT);

    CFont* pOldFont = memDC.SelectObject(&fontTitle);
    memDC.SetTextColor(RGB(100, 180, 255));
    memDC.TextOut(xMargin, yPos, _T("Image Information"));
    yPos += 40;

    memDC.SelectObject(&fontInfo);
    memDC.SetTextColor(RGB(220, 220, 220));

    memDC.TextOut(xMargin, yPos, _T("Image Size:"));
    yPos += 26;
    memDC.SetTextColor(RGB(255, 255, 255));
    memDC.TextOut(xMargin + 20, yPos, m_strImageSize);
    yPos += 36;

    memDC.SelectObject(&fontTitle);
    memDC.SetTextColor(RGB(100, 180, 255));
    memDC.TextOut(xMargin, yPos, _T("Color Type"));
    yPos += 40;

    memDC.SelectObject(&fontInfo);
    memDC.SetTextColor(RGB(255, 255, 255));
    memDC.TextOut(xMargin + 20, yPos, m_strColorType);

    memDC.SelectObject(pOldFont);

    pDC->BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOldBmp);

    fontTitle.DeleteObject();
    fontInfo.DeleteObject();
}

void CInfoView::UpdateInfo(const cv::Mat& img)
{
    if (img.empty())
    {
        m_strImageSize = _T("No Image Loaded");
        m_strColorType = _T("");
    }
    else
    {
        m_strImageSize.Format(_T("%d x %d pixels"), img.cols, img.rows);
        if (img.channels() == 3)
            m_strColorType = _T("Color (24-bit)");
        else if (img.channels() == 1)
            m_strColorType = _T("GrayScale (8-bit)");
        else
            m_strColorType.Format(_T("Unknown (%d channels)"), img.channels());
    }
    if (GetSafeHwnd())
        Invalidate();
}
