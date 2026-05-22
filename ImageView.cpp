#include "stdafx.h"
#include "ImageView.h"
#include "MainFrm.h"

IMPLEMENT_DYNCREATE(CImageView, CScrollView)

BEGIN_MESSAGE_MAP(CImageView, CScrollView)
    ON_WM_MOUSEWHEEL()
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

CImageView::CImageView()
    : m_dZoom(1.0)
    , m_ptOffset(0, 0)
    , m_nDrawMode(0)
    , m_bDrawing(false)
{
}

CImageView::~CImageView()
{
}

void CImageView::OnInitialUpdate()
{
    CScrollView::OnInitialUpdate();
    SetScrollSizes(MM_TEXT, CSize(800, 600));
}

void CImageView::SetImage(const cv::Mat& img)
{
    if (img.empty()) return;
    m_image = img.clone();
    m_dZoom = 1.0;
    m_ptOffset = CPoint(0, 0);
    m_bDrawing = false;
    m_nDrawMode = 0;
    UpdateScrollSizes();
    Invalidate();
}

void CImageView::SetDrawMode(int mode)
{
    m_nDrawMode = mode;
    m_bDrawing = false;
}

void CImageView::ResetView()
{
    m_dZoom = 1.0;
    m_ptOffset = CPoint(0, 0);
    UpdateScrollSizes();
    Invalidate();
}

CPoint CImageView::DeviceToLogical(CPoint pt)
{
    CClientDC dc(this);
    OnPrepareDC(&dc, NULL);
    dc.DPtoLP(&pt);
    pt.x = (int)(pt.x / m_dZoom);
    pt.y = (int)(pt.y / m_dZoom);
    return pt;
}

void CImageView::UpdateScrollSizes()
{
    if (m_image.empty())
    {
        SetScrollSizes(MM_TEXT, CSize(800, 600));
        return;
    }
    int w = (int)(m_image.cols * m_dZoom);
    int h = (int)(m_image.rows * m_dZoom);
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    SetScrollSizes(MM_TEXT, CSize(w, h));
}

BOOL CImageView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    double oldZoom = m_dZoom;
    double zoomStep = (zDelta > 0) ? 0.1 : -0.1;
    m_dZoom += zoomStep;
    if (m_dZoom < 0.05) m_dZoom = 0.05;
    if (m_dZoom > 10.0) m_dZoom = 10.0;

    UpdateScrollSizes();
    Invalidate();
    return TRUE;
}

void CImageView::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_nDrawMode > 0 && !m_image.empty())
    {
        m_bDrawing = true;
        m_ptDrawStart = DeviceToLogical(point);
        m_ptDrawEnd = m_ptDrawStart;
        SetCapture();
    }
    else
    {
        m_ptOffset = point;
        SetCursor(LoadCursor(NULL, IDC_SIZEALL));
        SetCapture();
    }
    CScrollView::OnLButtonDown(nFlags, point);
}

void CImageView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_bDrawing)
    {
        m_ptDrawEnd = DeviceToLogical(point);
        Invalidate(FALSE);
    }
    else if (GetCapture() == this && (nFlags & MK_LBUTTON))
    {
        CPoint delta = m_ptOffset - point;
        CPoint scrollPos = GetDeviceScrollPosition();
        scrollPos += delta;
        ScrollToPosition(scrollPos);
        m_ptOffset = point;
    }
    CScrollView::OnMouseMove(nFlags, point);
}

void CImageView::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_bDrawing)
    {
        m_bDrawing = false;
        m_ptDrawEnd = DeviceToLogical(point);
        ReleaseCapture();

        CMainFrame* pFrame = (CMainFrame*)GetParentFrame();
        if (pFrame)
        {
            HistogramData data;
            if (m_nDrawMode == 1)
                ComputeLineHistogram(m_ptDrawStart, m_ptDrawEnd, data);
            else if (m_nDrawMode == 2)
                ComputeRectHistogram(CRect(m_ptDrawStart, m_ptDrawEnd), data);

            if (data.profileLength > 0)
            {
                CHistogramDlg dlg(pFrame, data);
                dlg.DoModal();
            }
        }
    }
    else if (GetCapture() == this)
    {
        ReleaseCapture();
    }
    CScrollView::OnLButtonUp(nFlags, point);
}

void CImageView::OnDraw(CDC* pDC)
{
    CRect rcClient;
    GetClientRect(&rcClient);

    if (m_image.empty())
    {
        pDC->FillSolidRect(&rcClient, RGB(50, 50, 55));
        return;
    }

    int totalW = (int)(m_image.cols * m_dZoom);
    int totalH = (int)(m_image.rows * m_dZoom);

    int channels = m_image.channels();
    int bpp = channels * 8;
    int bmiSize = sizeof(BITMAPINFOHEADER);
    if (channels == 1)
        bmiSize += 256 * sizeof(RGBQUAD);

    BYTE* pBMIBuffer = new BYTE[bmiSize];
    ZeroMemory(pBMIBuffer, bmiSize);
    BITMAPINFO* pBMI = (BITMAPINFO*)pBMIBuffer;

    pBMI->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    pBMI->bmiHeader.biWidth = m_image.cols;
    pBMI->bmiHeader.biHeight = -(int)m_image.rows;
    pBMI->bmiHeader.biPlanes = 1;
    pBMI->bmiHeader.biBitCount = (WORD)bpp;
    pBMI->bmiHeader.biCompression = BI_RGB;

    if (channels == 1)
    {
        for (int i = 0; i < 256; i++)
        {
            pBMI->bmiColors[i].rgbRed = (BYTE)i;
            pBMI->bmiColors[i].rgbGreen = (BYTE)i;
            pBMI->bmiColors[i].rgbBlue = (BYTE)i;
            pBMI->bmiColors[i].rgbReserved = 0;
        }
    }

    HBITMAP hBmp = nullptr;
    void* pBits = nullptr;
    HDC hDC = pDC->GetSafeHdc();
    hBmp = CreateDIBSection(hDC, pBMI, DIB_RGB_COLORS, &pBits, NULL, 0);

    if (hBmp && pBits)
    {
        int dibRowBytes = ((m_image.cols * bpp + 31) / 32) * 4;
        if (m_image.isContinuous() && (int)m_image.step[0] == m_image.cols * channels)
        {
            memcpy(pBits, m_image.data, (size_t)m_image.cols * channels * m_image.rows);
        }
        else
        {
            for (int y = 0; y < m_image.rows; y++)
                memcpy((BYTE*)pBits + y * dibRowBytes, m_image.ptr(y), m_image.cols * channels);
        }

        CDC dcImage;
        dcImage.CreateCompatibleDC(pDC);
        HBITMAP hOldBmp = (HBITMAP)dcImage.SelectObject(hBmp);

        pDC->SetStretchBltMode(HALFTONE);
        pDC->StretchBlt(0, 0, totalW, totalH,
            &dcImage, 0, 0, m_image.cols, m_image.rows, SRCCOPY);

        if (m_bDrawing || (m_nDrawMode > 0 && m_ptDrawStart != m_ptDrawEnd))
        {
            CPen pen(PS_SOLID, 2, RGB(0, 255, 0));
            CPen* pOldPen = pDC->SelectObject(&pen);
            pDC->SelectStockObject(NULL_BRUSH);

            int sx = (int)(m_ptDrawStart.x * m_dZoom);
            int sy = (int)(m_ptDrawStart.y * m_dZoom);
            int ex = (int)(m_ptDrawEnd.x * m_dZoom);
            int ey = (int)(m_ptDrawEnd.y * m_dZoom);

            if (m_nDrawMode == 1)
            {
                pDC->MoveTo(sx, sy);
                pDC->LineTo(ex, ey);
            }
            else if (m_nDrawMode == 2)
            {
                int rx1 = sx < ex ? sx : ex;
                int ry1 = sy < ey ? sy : ey;
                int rx2 = sx > ex ? sx : ex;
                int ry2 = sy > ey ? sy : ey;
                pDC->Rectangle(rx1, ry1, rx2, ry2);
            }
            pDC->SelectObject(pOldPen);
        }

        dcImage.SelectObject(hOldBmp);
        DeleteObject(hBmp);
    }
    delete[] pBMIBuffer;
}

void CImageView::ComputeLineHistogram(CPoint start, CPoint end, HistogramData& data)
{
    if (m_image.empty()) return;

    cv::Mat gray;
    if (m_image.channels() == 3)
        cv::cvtColor(m_image, gray, cv::COLOR_BGR2GRAY);
    else
        gray = m_image.clone();

    cv::LineIterator it(gray, cv::Point(start.x, start.y), cv::Point(end.x, end.y), 8);
    if (it.count == 0) return;

    data.profileLength = it.count;
    data.profileValues.resize(it.count);
    for (int i = 0; i < it.count; i++, ++it)
        data.profileValues[i] = gray.at<BYTE>(it.pos());

    double sum = 0.0;
    data.minVal = 255;
    data.maxVal = 0;
    for (int i = 0; i < it.count; i++)
    {
        double v = data.profileValues[i];
        sum += v;
        if (v < data.minVal) data.minVal = v;
        if (v > data.maxVal) data.maxVal = v;
    }
    data.mean = sum / it.count;

    double sqSum = 0.0;
    for (int i = 0; i < it.count; i++)
    {
        double diff = data.profileValues[i] - data.mean;
        sqSum += diff * diff;
    }
    data.stddev = sqrt(sqSum / it.count);
}

void CImageView::ComputeRectHistogram(CRect rect, HistogramData& data)
{
    if (m_image.empty()) return;

    cv::Mat gray;
    if (m_image.channels() == 3)
        cv::cvtColor(m_image, gray, cv::COLOR_BGR2GRAY);
    else
        gray = m_image.clone();

    int x1 = rect.left > 0 ? rect.left : 0;
    int y1 = rect.top > 0 ? rect.top : 0;
    int x2 = rect.right < (gray.cols - 1) ? rect.right : (gray.cols - 1);
    int y2 = rect.bottom < (gray.rows - 1) ? rect.bottom : (gray.rows - 1);

    if (x1 > x2 || y1 > y2) return;

    cv::Rect roi(x1, y1, x2 - x1 + 1, y2 - y1 + 1);
    cv::Mat region = gray(roi);

    int cols = region.cols;
    int rows = region.rows;
    data.profileLength = cols;
    data.profileValues.resize(cols);

    for (int x = 0; x < cols; x++)
    {
        double colSum = 0.0;
        for (int y = 0; y < rows; y++)
            colSum += region.at<BYTE>(y, x);
        data.profileValues[x] = (BYTE)(colSum / rows);
    }

    cv::Scalar mean, stddev;
    cv::meanStdDev(region, mean, stddev);
    double minVal, maxVal;
    cv::minMaxLoc(region, &minVal, &maxVal);

    data.mean = mean[0];
    data.stddev = stddev[0];
    data.minVal = minVal;
    data.maxVal = maxVal;
}

void CImageView::ApplyFilter(int filterType)
{
    if (m_image.empty()) return;

    cv::Mat filtered;
    cv::Size kernelSize(51, 51);
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, kernelSize);

    switch (filterType)
    {
    case 0:
        cv::blur(m_image, filtered, kernelSize);
        break;
    case 1:
        cv::erode(m_image, filtered, kernel);
        break;
    case 2:
        cv::dilate(m_image, filtered, kernel);
        break;
    default:
        return;
    }

    m_image = filtered.clone();
    Invalidate();
}
