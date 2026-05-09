/* -*- mode: c++ -*- */
#ifndef sesCViewAnnCTX_h
#define sesCViewAnnCTX_h

#include <sesCCanvasEnums.h>
#include <sesCCmdKeyword.h>
#include <g3dTypes.h>
#include <QString>

//
// Class definition
//
class sesCCommonCTX
{
	friend class sesCViewAnnCTX;

public:
	sesCCommonCTX(bool use,
		bool bBoxUse,
		int xPosition,
		int yPosition,
		QString textColor = sesC_COLOR_WHITE_Kwd,
		sesCBackgroundStyleEnm backgroundStyle = sesC_Graphics_Region_Background_Transparent,
		QString backgroundColor = sesC_COLOR_BLACK_Kwd,
		int numDigitsPrecision = 3,
		sesCLegendNumberFormatEnm numberFormat = sesC_Default_Exponential,
		bool minMaxUse = false,
		bool titleUse = true);
	sesCCommonCTX(const sesCCommonCTX&);
	const sesCCommonCTX& operator=(const sesCCommonCTX& context);
	bool operator==(const sesCCommonCTX&) const;
	bool operator!=(const sesCCommonCTX&) const;

	bool Use() const { return m_Use; }
	bool BBoxUse() const { return m_BBoxUse; }
	int NumDigitsPrecision() const { return m_NumDigitsPrecision; }
	int XPosition() const { return m_XPosition; }
	int YPosition() const { return m_YPosition; }
	const QString& FontName() const { return m_FontName; }
	QString TextColor() const { return m_TextColor; }
	sesCBackgroundStyleEnm BackgroundStyle() const { return m_BackgroundStyle; }
	sesCLegendNumberFormatEnm NumberFormat() const { return m_NumberFormat; }
	QString BackgroundColor() const { return m_BackgroundColor; }
	bool MinMaxUse() const { return m_MinMaxUse; }
	bool UseForXY() const { return m_UseForXY; }
	bool TitleUse() const { return m_TitleUse; }
	void UnsetForXY() { m_UseForXY = false; }

private:
	bool m_Use; // 0
	bool m_BBoxUse; // 1
	int m_NumDigitsPrecision; // 4, 1
	int m_XPosition; // 8, 2
	int m_YPosition; // 12, 3
	QString m_FontName; // 16, 2; 24, 3
	QString m_TextColor; // 32, 4; 40, 5
	sesCBackgroundStyleEnm m_BackgroundStyle; // 48, 12
	sesCLegendNumberFormatEnm m_NumberFormat; // 52, 13
	QString m_BackgroundColor; // 56, 7; 64, 8
	bool m_MinMaxUse; // 72
	bool m_TitleUse; // 73 for legend
	bool m_UseForXY; // 74 for backward compatibility
};

class sesCViewAnnCTX
{
public:
	sesCViewAnnCTX();
	sesCViewAnnCTX(const sesCViewAnnCTX& context);
	~sesCViewAnnCTX();

	const sesCViewAnnCTX& operator=(const sesCViewAnnCTX& context);
	bool operator==(const sesCViewAnnCTX&) const;
	bool operator!=(const sesCViewAnnCTX&) const;

	// These two methods are used to track whether the object has been used
	// to create a plot.
	void SetAccessed() { accessed = true; }
	bool Accessed() const { return accessed; }

	// Get methods
	const sesCCommonCTX& LegendCTX() const { return legendCTX; }
	const sesCCommonCTX& TitleCTX() const { return titleCTX; }
	const sesCCommonCTX& StateCTX() const { return stateCTX; }

	bool AnnotationsUse() const { return annotationsUse; }

	// Set methods
	//
	// methods that modify the object plotted on the screen must
	// update the modifyCount used in generating display lists
	//
	void SetLegendUse(bool value);
	void SetLegendBBoxUse(bool value);
	void SetLegendNumDigitsPrecision(int value);
	void SetLegendXPosition(int value);
	void SetLegendYPosition(int value);
	void SetLegendFontName(const QString& value);
	void SetLegendTextColor(QString value);
	void SetLegendBackgroundStyle(sesCBackgroundStyleEnm value);
	void SetLegendNumberFormat(sesCLegendNumberFormatEnm value);
	void SetLegendBackgroundColor(QString value);
	void SetLegendMinMaxUse(bool value);
	void SetLegendTitleUse(bool value);

	void SetTitleUse(bool value);
	void SetTitleBBoxUse(bool value);
	void SetTitleXPosition(int value);
	void SetTitleYPosition(int value);
	void SetTitleFontName(const QString& value);
	void SetTitleTextColor(QString value);
	void SetTitleBackgroundStyle(sesCBackgroundStyleEnm value);
	void SetTitleBackgroundColor(QString value);

	void SetStateUse(bool value);
	void SetStateBBoxUse(bool value);
	void SetStateXPosition(int value);
	void SetStateYPosition(int value);
	void SetStateFontName(const QString& value);
	void SetStateTextColor(QString value);
	void SetStateBackgroundStyle(sesCBackgroundStyleEnm value);
	void SetStateBackgroundColor(QString value);

	void SetAnnotationsUse(bool value);

	// Method to obtain current count of display group.
	// This is required for generating display lists
	uint ModifyCount() const { return modifyCount; }

private:
	sesCCommonCTX legendCTX; // 0
	sesCCommonCTX titleCTX; // 80
	sesCCommonCTX stateCTX; // 160

	bool annotationsUse; // 240

	bool accessed; // 241

	// count required for display lists
	uint modifyCount; // 244, 61

	// method for updating the modifyCount
	void UpdateModifyCount();
};

//
// SECTION: Inlines
//

inline void
sesCViewAnnCTX::UpdateModifyCount()
{
	modifyCount++;
}

inline void
sesCViewAnnCTX::SetLegendUse(
	bool value
)
{
	if (legendCTX.m_Use != value)
	{
		legendCTX.m_Use = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendBBoxUse(
	bool value
)
{
	if (legendCTX.m_BBoxUse != value)
	{
		legendCTX.m_BBoxUse = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendNumDigitsPrecision(
	int value
)
{
	if (legendCTX.m_NumDigitsPrecision != value)
	{
		legendCTX.m_NumDigitsPrecision = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendXPosition(
	int value
)
{
	if (legendCTX.m_XPosition != value)
	{
		legendCTX.m_XPosition = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendYPosition(
	int value
)
{
	if (legendCTX.m_YPosition != value)
	{
		legendCTX.m_YPosition = value;
		UpdateModifyCount();
	}
}


inline void
sesCViewAnnCTX::SetLegendFontName(
	const QString& value
)
{
	if (legendCTX.m_FontName != value)
	{
		legendCTX.m_FontName = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendTextColor(
	QString value
)
{
	if (legendCTX.m_TextColor != value)
	{
		legendCTX.m_TextColor = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendBackgroundStyle(
	sesCBackgroundStyleEnm value
)
{
	if (legendCTX.m_BackgroundStyle != value)
	{
		legendCTX.m_BackgroundStyle = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendNumberFormat(
	sesCLegendNumberFormatEnm value
)
{
	if (legendCTX.m_NumberFormat != value)
	{
		legendCTX.m_NumberFormat = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendBackgroundColor(
	QString value
)
{
	if (legendCTX.m_BackgroundColor != value)
	{
		legendCTX.m_BackgroundColor = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendMinMaxUse(
	bool value
)
{
	if (legendCTX.m_MinMaxUse != value)
	{
		legendCTX.m_MinMaxUse = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetLegendTitleUse(
	bool value
)
{
	if (legendCTX.m_TitleUse != value)
	{
		legendCTX.m_TitleUse = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleUse(
	bool value
)
{
	if (titleCTX.m_Use != value)
	{
		titleCTX.m_Use = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleBBoxUse(
	bool value
)
{
	if (titleCTX.m_BBoxUse != value)
	{
		titleCTX.m_BBoxUse = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleXPosition(
	int value
)
{
	if (titleCTX.m_XPosition != value)
	{
		titleCTX.m_XPosition = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleYPosition(
	int value)
{
	if (titleCTX.m_YPosition != value)
	{
		titleCTX.m_YPosition = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleFontName(
	const QString& value
)
{
	if (titleCTX.m_FontName != value)
	{
		titleCTX.m_FontName = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleTextColor(
	QString value
)
{
	if (titleCTX.m_TextColor != value)
	{
		titleCTX.m_TextColor = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleBackgroundStyle(
	sesCBackgroundStyleEnm value
)
{
	if (titleCTX.m_BackgroundStyle != value)
	{
		titleCTX.m_BackgroundStyle = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetTitleBackgroundColor(
	QString value)
{
	if (titleCTX.m_BackgroundColor != value)
	{
		titleCTX.m_BackgroundColor = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateUse(
	bool value
)
{
	if (stateCTX.m_Use != value)
	{
		stateCTX.m_Use = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateBBoxUse(
	bool value
)
{
	if (stateCTX.m_BBoxUse != value)
	{
		stateCTX.m_BBoxUse = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateXPosition(
	int value
)
{
	if (stateCTX.m_XPosition != value)
	{
		stateCTX.m_XPosition = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateYPosition(
	int value
)
{
	if (stateCTX.m_YPosition != value)
	{
		stateCTX.m_YPosition = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateFontName(
	const QString& value
)
{
	if (stateCTX.m_FontName != value)
	{
		stateCTX.m_FontName = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateTextColor(
	QString value
)
{
	if (stateCTX.m_TextColor != value)
	{
		stateCTX.m_TextColor = value;
		UpdateModifyCount();
	}
}

inline void
sesCViewAnnCTX::SetStateBackgroundStyle(
	sesCBackgroundStyleEnm value
)
{
	if (stateCTX.m_BackgroundStyle != value)
	{
		stateCTX.m_BackgroundStyle = value;
		UpdateModifyCount();
	}
}

inline void sesCViewAnnCTX::SetStateBackgroundColor(QString value)
{
	if (stateCTX.m_BackgroundColor != value)
	{
		stateCTX.m_BackgroundColor = value;
		UpdateModifyCount();
	}
}

inline void sesCViewAnnCTX::SetAnnotationsUse(bool value)
{
	if (annotationsUse != value)
	{
		annotationsUse = value;
		UpdateModifyCount();
	}
}

#endif /* sesCViewAnnCTX_h */