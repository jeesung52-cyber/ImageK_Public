#pragma once

class CInfoView : public CView
{
    DECLARE_DYNCREATE(CInfoView)

public:
    CInfoView();
    virtual ~CInfoView();

    void UpdateInfo(const cv::Mat& img);

protected:
    virtual void OnDraw(CDC* pDC);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);

    CString m_strImageSize;
    CString m_strColorType;

    DECLARE_MESSAGE_MAP()
};
