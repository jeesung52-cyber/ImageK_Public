#pragma once

class CImageKApp : public CWinApp
{
public:
    CImageKApp();
    virtual ~CImageKApp();

    virtual BOOL InitInstance();
    virtual int ExitInstance();

    DECLARE_MESSAGE_MAP()
};
