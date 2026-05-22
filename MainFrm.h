#pragma once

#include "LogoBar.h"
#include "ToolBar.h"
#include "ImageView.h"
#include "InfoView.h"

class CMainFrame : public CFrameWnd
{
public:
    CMainFrame();
    virtual ~CMainFrame();

    void UpdateImageInfo();
    CImageView* GetImageView() { return m_pImageView; }
    CInfoView* GetInfoView() { return m_pInfoView; }

    void OnLogoBarMaximize();
    void OnLogoBarClose();

protected:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
    afx_msg LRESULT OnNcHitTest(CPoint point);
    afx_msg void OnImageLoad();
    afx_msg void OnImageExit();
    afx_msg void OnProfileLine();
    afx_msg void OnProfileRect();
    afx_msg void OnFilterMean();
    afx_msg void OnFilterMin();
    afx_msg void OnFilterMax();

    CLogoBar m_wndLogoBar;
    CImageKToolBar m_wndToolBar;
    CSplitterWnd m_wndSplitter;
    CImageView* m_pImageView;
    CInfoView* m_pInfoView;

    cv::Mat m_currentImage;

    DECLARE_MESSAGE_MAP()
};
