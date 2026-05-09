// -*- Mode: C++ -*-
#ifndef fspFontDescription_h
#define fspFontDescription_h
// Begin local includes
#include <QString>
#include <cowList.h>

enum fspFontWeight 
{
    fsp_WEIGHT_DONTCARE,
    fsp_WEIGHT_THIN,
    fsp_WEIGHT_ULTRALIGHT,
    fsp_WEIGHT_EXTRALIGHT = fsp_WEIGHT_ULTRALIGHT,
    fsp_WEIGHT_LIGHT,
    fsp_WEIGHT_MEDIUM,
    fsp_WEIGHT_NORMAL = fsp_WEIGHT_MEDIUM,
    fsp_WEIGHT_BOOK = fsp_WEIGHT_MEDIUM,
    fsp_WEIGHT_SEMIBOLD,
    fsp_WEIGHT_DEMIBOLD = fsp_WEIGHT_SEMIBOLD,
    fsp_WEIGHT_BOLD,
    fsp_WEIGHT_ULTRABOLD,
    fsp_WEIGHT_EXTRABOLD = fsp_WEIGHT_ULTRABOLD,
    fsp_WEIGHT_HEAVY,
    fsp_WEIGHT_BLACK
};

enum fspFontSlant
{
    fsp_SLANT_DONTCARE,
    fsp_SLANT_NORMAL,
    fsp_SLANT_ROMAN = fsp_SLANT_NORMAL,
    fsp_SLANT_ITALIC,
    fsp_SLANT_OBLIQUE = fsp_SLANT_ITALIC
};

enum fspFontWidth 
{
    fsp_WIDTH_DONTCARE,
    fsp_WIDTH_NARROW,
    fsp_WIDTH_CONDENSED,
    fsp_WIDTH_SEMICONDENSED,
    fsp_WIDTH_NORMAL,
    fsp_WIDTH_EXTENDED,
    fsp_WIDTH_DOUBLEWIDTH
};

enum fspFontPitch 
{
    fsp_PITCH_DONTCARE,
    fsp_PITCH_MONOSPACE,
    fsp_PITCH_PROPORTIONAL
};

class fspFontDescription
{
public:
    // Creates a font description.
    fspFontDescription(
        const QString &familyName = QString(),
        int weight = fsp_WEIGHT_NORMAL,
        int slant = fsp_SLANT_NORMAL,
        int width = fsp_WIDTH_NORMAL,
        int pitch = fsp_PITCH_DONTCARE,
        bool scalable = true
        );

    QString ToString() const;

    // Family name, such as "Courier New", "Helvetica", etc.
    const QString& FamilyName() const { return m_FamilyName; }

    // Distinguishing font attributes
    int Weight() const { return m_Weight; }
    int Slant() const { return m_Slant; }
    int Width() const { return m_Width; }
    int Pitch() const { return m_Pitch; }

    // Additional font information
    bool IsScalable() const { return m_Scalable; }

    // Mutating operations
    void SetFamilyName( const QString &familyName );
    void SetWeight( int weight ) { m_Weight = weight; }
    void SetSlant( int slant ) { m_Slant = slant; }
    void SetWidth( int width ) { m_Width = width; }
    void SetPitch( int pitch ) { m_Pitch = pitch; }
    void SetScalable( bool scalable ) { m_Scalable = scalable; }

    // Utilities

    // Composes a X11 font name from this font description and the given point size.
    QString GetX11Name( float pointSize ) const;

    // Parses the X11 font name into this font description and returns the point size.
    // If no point size is given, returns 0. In case of an error returns -1.
    float ParseX11Name( const QString &x11name, float resY );

private:
    QString m_FamilyName; // 0, 0; 8, 1
    int m_Weight; // 16, 4
    int m_Slant; // 20, 5
    int m_Width; // 24, 6
    int m_Pitch; // 28, 7
    bool m_Scalable; // 32
};

int BtreeCompare(const fspFontDescription& key1, const fspFontDescription& key2);

inline bool operator == (const fspFontDescription &key1, const fspFontDescription &key2)
{
    return BtreeCompare(key1, key2) == 0;
}

COWLIST_DECL(fspFontDescription, fspListFontDescription);

#endif
