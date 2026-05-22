#pragma once

class CImageKToolBar : public CWnd
{
public:
    CImageKToolBar();
    virtual ~CImageKToolBar();

    BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);

protected:
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);

    void ShowImageMenu(CPoint pt);
    void ShowProfileMenu(CPoint pt);
    void ShowFilterMenu(CPoint pt);

    CRect m_rcBtnImage;
    CRect m_rcBtnProfile;
    CRect m_rcBtnFilter;
    int m_nHoverIndex;

    DECLARE_MESSAGE_MAP()
};
