#pragma once

class CLogoBar : public CWnd
{
public:
    CLogoBar();
    virtual ~CLogoBar();

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);

protected:
    afx_msg void OnPaint();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);

    CString m_strTime;
    CRect m_rcMaximize;
    CRect m_rcClose;
    CFont m_fontLogo;
    CFont m_fontTime;

    DECLARE_MESSAGE_MAP()
};
