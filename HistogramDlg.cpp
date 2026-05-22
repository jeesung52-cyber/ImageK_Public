#include "stdafx.h"
#include "HistogramDlg.h"

IMPLEMENT_DYNAMIC(CHistogramDlg, CDialog)

BEGIN_MESSAGE_MAP(CHistogramDlg, CDialog)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

CHistogramDlg::CHistogramDlg(CWnd* pParent, const HistogramData& data)
    : CDialog(IDD, pParent)
    , m_data(data)
{
}

CHistogramDlg::~CHistogramDlg()
{
}

BOOL CHistogramDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    CenterWindow();
    return TRUE;
}

BOOL CHistogramDlg::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(240, 240, 240));
    return TRUE;
}

void CHistogramDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rcClient;
    GetClientRect(&rcClient);

    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap memBmp;
    memBmp.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&memBmp);

    memDC.FillSolidRect(&rcClient, RGB(240, 240, 240));

    const int LEFT_MARGIN = 70;
    const int RIGHT_MARGIN = 30;
    const int TOP_MARGIN = 30;
    const int GRAPH_BOTTOM = rcClient.Height() - 175;

    CRect rcGraph(LEFT_MARGIN, TOP_MARGIN, rcClient.Width() - RIGHT_MARGIN, GRAPH_BOTTOM);
    DrawProfile(memDC, rcGraph);

    DrawStats(memDC, GRAPH_BOTTOM + 20);

    dc.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOldBmp);
}

void CHistogramDlg::DrawProfile(CDC& dc, CRect& rcGraph)
{
    CPen penAxis(PS_SOLID, 2, RGB(10, 10, 10));
    CPen penGrid(PS_SOLID, 1, RGB(180, 180, 180));
    CPen penProfile(PS_SOLID, 1, RGB(10, 10, 10));
    CPen* pOldPen = dc.SelectObject(&penGrid);

    CFont fontAxis;
    LOGFONT lf = { 0 };
    lf.lfHeight = 14;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Arial");
    fontAxis.CreateFontIndirect(&lf);
    CFont* pOldFont = dc.SelectObject(&fontAxis);

    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(RGB(10, 10, 10));

    int graphW = rcGraph.Width();
    int graphH = rcGraph.Height();

    const int Y_MIN = 0;
    const int Y_MAX = 255;

    dc.SelectObject(&penGrid);
    int yTickCount = 6;
    for (int i = 0; i <= yTickCount; i++)
    {
        int gv = Y_MIN + (Y_MAX - Y_MIN) * i / yTickCount;
        int yPos = rcGraph.bottom - (graphH * i / yTickCount);
        dc.MoveTo(rcGraph.left, yPos);
        dc.LineTo(rcGraph.right, yPos);
    }

    dc.SelectObject(&penAxis);
    dc.MoveTo(rcGraph.left, rcGraph.top);
    dc.LineTo(rcGraph.left, rcGraph.bottom);
    dc.LineTo(rcGraph.right, rcGraph.bottom);

    for (int i = 0; i <= yTickCount; i++)
    {
        int gv = Y_MIN + (Y_MAX - Y_MIN) * i / yTickCount;
        int yPos = rcGraph.bottom - (graphH * i / yTickCount);
        dc.MoveTo(rcGraph.left - 5, yPos);
        dc.LineTo(rcGraph.left, yPos);

        CString label;
        label.Format(_T("%d"), gv);
        CRect rcLabel(rcGraph.left - 65, yPos - 10, rcGraph.left - 5, yPos + 10);
        dc.DrawText(label, &rcLabel, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    int xTickCount = 5;
    for (int i = 0; i <= xTickCount; i++)
    {
        int xPos = rcGraph.left + (graphW * i / xTickCount);
        int xVal = m_data.profileLength * i / xTickCount;

        dc.MoveTo(xPos, rcGraph.bottom);
        dc.LineTo(xPos, rcGraph.bottom + 5);

        CString label;
        label.Format(_T("%d"), xVal);
        CRect rcLabel(xPos - 25, rcGraph.bottom + 6, xPos + 25, rcGraph.bottom + 22);
        dc.DrawText(label, &rcLabel, DT_CENTER | DT_TOP | DT_SINGLELINE);
    }

    dc.SelectObject(&penProfile);
    int nPts = m_data.profileLength;
    if (nPts > 0 && nPts == (int)m_data.profileValues.size())
    {
        if (nPts == 1)
        {
            int gv = m_data.profileValues[0];
            if (gv < 0) gv = 0;
            if (gv > 255) gv = 255;
            int x = rcGraph.left + graphW / 2;
            int y = rcGraph.bottom - (int)((double)gv / Y_MAX * graphH);
            dc.MoveTo(x - 2, y - 2);
            dc.LineTo(x + 2, y + 2);
            dc.MoveTo(x + 2, y - 2);
            dc.LineTo(x - 2, y + 2);
        }
        else
        {
            bool bFirst = true;
            for (int i = 0; i < nPts; i++)
            {
                int gv = m_data.profileValues[i];
                if (gv < 0) gv = 0;
                if (gv > 255) gv = 255;

                int x = rcGraph.left + (int)((double)i / (nPts - 1) * graphW);
                int y = rcGraph.bottom - (int)((double)gv / Y_MAX * graphH);

                if (bFirst) { dc.MoveTo(x, y); bFirst = false; }
                else dc.LineTo(x, y);
            }
        }
    }

    dc.SelectObject(pOldFont);
    dc.SelectObject(pOldPen);
    fontAxis.DeleteObject();
}

void CHistogramDlg::DrawStats(CDC& dc, int yStart)
{
    CFont fontStat;
    LOGFONT lf = { 0 };
    lf.lfHeight = 18;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Arial");
    fontStat.CreateFontIndirect(&lf);

    CFont* pOldFont = dc.SelectObject(&fontStat);
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(RGB(10, 10, 10));

    int xLeft = 50;
    int xRight = 400;
    int lineH = 30;

    CString strAvg;
    strAvg.Format(_T("Average GV : %.2f"), m_data.mean);
    dc.TextOut(xLeft, yStart, strAvg);

    CString strStd;
    strStd.Format(_T("Stdev GV : %.2f"), m_data.stddev);
    dc.TextOut(xRight, yStart, strStd);

    CString strMax;
    strMax.Format(_T("Max GV : %.0f"), m_data.maxVal);
    dc.TextOut(xLeft, yStart + lineH, strMax);

    CString strMin;
    strMin.Format(_T("Min GV : %.0f"), m_data.minVal);
    dc.TextOut(xRight, yStart + lineH, strMin);

    dc.SelectObject(pOldFont);
    fontStat.DeleteObject();
}
