#ifndef fspWindowsFontSize_h
#define fspWindowsFontSize_h

#include <fspFontSize.h>

#ifdef _WINDOWS
#include <qt_windows.h>
class fspWindowsFontSize : public fspFontSize
{
public:
	fspWindowsFontSize(const LOGFONTA*, const fspFontDescription& desc, float points, float resX, float resY);
	virtual ~fspWindowsFontSize();

protected:
	virtual fspBitmapPtr LoadBitmapInFsp(uint c);
	virtual fspOutlinePtr LoadOutline(uint c);

public:
	bool SelectBitmapFont();
	bool SelectOutlineFont();

private:
	HDC m_hdc; // 552, 69
	LOGFONTA* m_LogFont; // 560, 70
	HFONT m_BitmapFontObject; // 568, 71
	HFONT m_OutlineFontObject; // 576, 72
	uint m_otmEMSquare; // 584, 146
};
#endif
#endif