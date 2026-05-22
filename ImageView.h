#pragma once

#include "HistogramDlg.h"

class CMainFrame;

class CImageView : public CScrollView
{
    DECLARE_DYNCREATE(CImageView)

public:
    CImageView();
    virtual ~CImageView();

    void SetImage(const cv::Mat& img);
    cv::Mat GetImage() const { return m_image; }
    void SetDrawMode(int mode);
    int GetDrawMode() const { return m_nDrawMode; }
    void ResetView();

    void ApplyFilter(int filterType);

protected:
    virtual void OnDraw(CDC* pDC);
    virtual void OnInitialUpdate();
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

    CPoint DeviceToLogical(CPoint pt);
    void UpdateScrollSizes();

    void ComputeLineHistogram(CPoint start, CPoint end, HistogramData& data);
    void ComputeRectHistogram(CRect rect, HistogramData& data);

    cv::Mat m_image;
    double m_dZoom;
    CPoint m_ptOffset;

    int m_nDrawMode;
    bool m_bDrawing;
    CPoint m_ptDrawStart;
    CPoint m_ptDrawEnd;

    DECLARE_MESSAGE_MAP()
};
