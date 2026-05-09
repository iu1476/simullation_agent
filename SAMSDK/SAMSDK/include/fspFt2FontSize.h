#ifndef fspFt2FontSize_h
#define fspFt2FontSize_h

#include <fspFontSize.h>
#include <freetype/freetype.h>

class fspFt2FontSize : public fspFontSize
{
public:
	fspFt2FontSize(FT_Face, uint, const fspFontDescription& desc, float points, float resX, float resY);
	virtual ~fspFt2FontSize();

protected:
	virtual fspBitmapPtr LoadBitmapInFsp(uint c);
	virtual fspOutlinePtr LoadOutline(uint c);
private:
	fspBitmapPtr MakeBitmap(FT_GlyphSlot glyph, const FT_Bitmap&);
	fspOutlinePtr MakeOutline(FT_GlyphSlot glyph);

private:
	FT_Face m_Face; // 552, 69
	int m_Style; // 560, 140
};

#endif