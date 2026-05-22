#pragma once

struct HistogramData
{
    std::vector<BYTE> profileValues;
    int profileLength;
    double mean;
    double stddev;
    double minVal;
    double maxVal;

    HistogramData()
    {
        profileLength = 0;
        mean = 0.0;
        stddev = 0.0;
        minVal = 0.0;
        maxVal = 0.0;
    }
};

class CHistogramDlg : public CDialog
{
    DECLARE_DYNAMIC(CHistogramDlg)

public:
    CHistogramDlg(CWnd* pParent, const HistogramData& data);
    virtual ~CHistogramDlg();

    enum { IDD = 34000 };

protected:
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);

    void DrawProfile(CDC& dc, CRect& rcGraph);
    void DrawStats(CDC& dc, int yStart);

    HistogramData m_data;

    DECLARE_MESSAGE_MAP()
};
