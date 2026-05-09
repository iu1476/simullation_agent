#ifndef fspFontFactoryWindows_h
#define fspFontFactoryWindows_h

#include <fspFontFactory.h>

#ifdef _WINDOWS
#include <qt_windows.h>

class fspFontFactoryWindows : public fspFontFactory
{
public:
	fspFontFactoryWindows(const LOGFONTA*);
    virtual ~fspFontFactoryWindows();

public:
    virtual fspTextFont* NewFont(const fspFontDescription& desc);

    virtual QString Description();

private:
    LOGFONTA* m_LogFont; // 8, 1
};
#endif

#endif