/* -*- mode: c++ -*- */
#ifndef sesCTriadOptions_h
#define sesCTriadOptions_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <sesCCanvasEnums.h>
#include <QString>
#include <g3dColor.h>


#define  sesCShowTriadKwd       "triad"
#define  sesCTriadPositionKwd   "triadPosition"
#define  sesCTriadColorKwd      "triadColor"
#define  sesCTriadLabelsKwd     "triadLabels"
#define  sesCTriadFontKwd       "triadFont"
#define  sesCTriadSizeKwd       "triadSize"


//
// Forward declarations
//

//
// Class definition
//


class sesCTriadOptions
{
public:
    sesCTriadOptions();
    sesCTriadOptions(const sesCTriadOptions& other);
    virtual ~sesCTriadOptions();
    // Guarantee that dynamic resources (QString) are destroyed 

    sesCTriadOptions& operator=(const sesCTriadOptions&);

    bool operator==(const sesCTriadOptions&) const;
    bool operator!=(const sesCTriadOptions&) const;

    void SetLabelsType(sesCTriadLabelsEnm eLabelsType);
    void SetPos(int nPercentViewportPos_X, int nPercentViewportPos_Y);
    void SetColorStr(const QString& clr);
    void SetColor(const g3dColor& clr);
    void SetFont(const QString& strFont);
    void SetLengthRatio(float rTriadToViewportRatio);
    void SetVisibleFlag(bool bShow);

    sesCTriadLabelsEnm GetLabelsType() const;
    int GetPosX() const;
    int GetPosY() const;
    const g3dColor& GetColor() const;
    const QString& GetColorStr() const;
    const QString& GetFont() const;
    float GetLengthRatio() const;
    bool IsVisible() const;

private:
    sesCTriadLabelsEnm  m_eLabelsType; // 8, 2
    // Use numbers or letters
    int  m_nPercentViewportPos_X; // 12, 3
    int  m_nPercentViewportPos_Y; // 16, 4
    // Position as a percentage of viewport width/height 
    QString  m_strColor; // 24, 3; 32, 4
    g3dColor m_g3dColor; // 40
    QString  m_strFont; // 56, 7; 64, 8

    float  m_rTriadToViewportRatio; // 72, 18
    // Size, as a percentage of the viewport width/height

    bool m_bVisible; // 76
};


////////////////////////////////////////
// inlines

inline sesCTriadOptions::~sesCTriadOptions()
{

}

inline void sesCTriadOptions::SetLabelsType(sesCTriadLabelsEnm eLabelsType)
{
    m_eLabelsType = eLabelsType;
}

inline void sesCTriadOptions::SetPos(int nPercentViewportPos_X, int nPercentViewportPos_Y)
{
    m_nPercentViewportPos_X = nPercentViewportPos_X;
    m_nPercentViewportPos_Y = nPercentViewportPos_Y;
}

inline void sesCTriadOptions::SetFont(const QString& strFont)
{
    m_strFont = strFont;
}

inline void sesCTriadOptions::SetVisibleFlag(bool bVisible)
{
    m_bVisible = bVisible;
}

inline sesCTriadLabelsEnm sesCTriadOptions::GetLabelsType() const
{
    return m_eLabelsType;
}

inline int sesCTriadOptions::GetPosX() const
{
    return m_nPercentViewportPos_X;
}

inline int sesCTriadOptions::GetPosY() const
{
    return m_nPercentViewportPos_Y;
}

inline const QString& sesCTriadOptions::GetFont() const
{
    return m_strFont;
}

inline float sesCTriadOptions::GetLengthRatio() const
{
    return m_rTriadToViewportRatio;
}

inline bool sesCTriadOptions::IsVisible() const
{
    return m_bVisible;
}

inline bool sesCTriadOptions::operator!=(const sesCTriadOptions& object) const
{
    return !operator==(object);
}

#endif  // #ifdef sesCTriadOptions_h