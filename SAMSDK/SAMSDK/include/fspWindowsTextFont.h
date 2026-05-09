#ifndef fspWindowsTextFont_h
#define fspWindowsTextFont_h

#include <fspTextFont.h>

#ifdef _WINDOWS
#include <qt_windows.h>
class fspWindowsTextFont : public fspTextFont
{
public:
	fspWindowsTextFont(const fspFontDescription& desc, const LOGFONTA*);
	virtual ~fspWindowsTextFont();

protected:
	virtual fspFontSizePtr MakeFontSize(
		float fPoints,
		float fResInX,
		float fResInY
	);

private:
	LOGFONTA* m_LogFont; // 88, 11
};

#endif
#endif