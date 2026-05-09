#ifndef fspFt2TextFont_h
#define fspFt2TextFont_h

#include <fspTextFontFile.h>

#include <freetype/freetype.h>

class fspFt2TextFont : public fspTextFontFile
{
public:
	fspFt2TextFont(uint);
	fspFt2TextFont(const fspFontDescription& desc, uint);
	virtual ~fspFt2TextFont();

public:
	bool GetFontInfo(fspFontDescription*);

protected:
	virtual fspFontSizePtr MakeFontSize(
		float fPoints,
		float fResInX,
		float fResInY
	);

	virtual bool LoadFontImpl(const char*, int);

private:
	FT_Face m_Face; // 112, 14
	uint m_Style; // 120, 30
};

#endif