#ifndef g3dColor_h
#define g3dColor_h

//
// SECTION: Includes
//

// begin local includes

#include <g3dTypes.h>

//
// SECTION: Forward declarations
//

class aioostream;
class QString;
struct _HSV;
typedef struct _HSV HSV;

//
// SECTION: Class definition
//


class g3dColor
{
    friend aioostream& operator<<(aioostream&, const g3dColor&);
    // Used by lighting equations
    friend g3dColor operator+(const g3dColor&, const g3dColor&);
    friend g3dColor operator-(const g3dColor&, const g3dColor&);
    friend g3dColor operator*(const g3dColor&, const g3dColor&);

public:

    // Default: r = 0.0, g = 0.0, b = 0.0, a = 1.0 which is black.
    g3dColor() : r(0.0), g(0.0), b(0.0), a(1.0) { }

    g3dColor(float r, float g, float b, float a = 1.0);
    g3dColor(g3dPresetColorEnum enm, float a = 1.0);
    g3dColor(const g3dColor&);

    g3dColor& operator=(const g3dColor&);
    int operator==(const g3dColor&) const;
    int operator!=(const g3dColor&) const;

    // more operators
    g3dColor& operator+=(const g3dColor&);
    g3dColor& operator-=(const g3dColor&);
    g3dColor& operator*=(const g3dColor&);
    g3dColor& operator*=(float);
    // WARNING: the following method does not check the arg for 0.0!
    g3dColor& operator/=(float);

    // Access
    float& R();     const float& GetR() const;
    float& G();     const float& GetG() const;
    float& B();     const float& GetB() const;
    float& A();     const float& GetA() const;

    // Set methods of components via a single call.
    // Array elements correspond as follows: 0->r, 1->g, 2->b, 3->a.
    // The "SetV3" method sets a = 1.0.
    g3dColor& Set(float r, float g, float b, float a = 1.0);
    g3dColor& SetV3(const float*);
    g3dColor& SetV4(const float*);

    // Set according to g3dPresetColorEnum
    g3dColor& Set(g3dPresetColorEnum, float aIn = 1.0);
    // Set according to an existing color and an alpha factor.
    g3dColor& Set(const g3dColor&, float aIn = 1.0);
    // Set from a hex int - 0xRRGGBBAA
    g3dColor& Set(unsigned int);
    // Set from string - "#RRGGBB"
    g3dColor& Set(const QString&, float aIn = 1.0);

    g3dColor& SetBlack(float aIn = 1.0);
    g3dColor& SetRed(float aIn = 1.0);
    g3dColor& SetGreen(float aIn = 1.0);
    g3dColor& SetBlue(float aIn = 1.0);
    g3dColor& SetCyan(float aIn = 1.0);
    g3dColor& SetMagenta(float aIn = 1.0);
    g3dColor& SetYellow(float aIn = 1.0);
    g3dColor& SetWhite(float aIn = 1.0);
    g3dColor& SetGrey10(float aIn = 1.0);
    g3dColor& SetGrey20(float aIn = 1.0);
    g3dColor& SetGrey30(float aIn = 1.0);
    g3dColor& SetGrey40(float aIn = 1.0);
    g3dColor& SetGrey50(float aIn = 1.0);
    g3dColor& SetGrey60(float aIn = 1.0);
    g3dColor& SetGrey70(float aIn = 1.0);
    g3dColor& SetGrey80(float aIn = 1.0);
    g3dColor& SetGrey90(float aIn = 1.0);

    g3dColor& Clamp();
    g3dColor& Invert(const g3dColor& background, float tolerance = 0.3);

    // Returns a color that meets the following conditions:
    // . it is as similar as possible to 'this' (it might be equal)
    // . it is visible against the background color (passed as an argument)
    g3dColor GetContrastingColor(const g3dColor& colorBackground) const;

    // Retrieve the Hue, Saturation, Value representation for
    // this color (H, S and V are all within [0,1])
    HSV GetHSV() const;

    // Set this color to the RGB values corresponding to the
    // specified Hue, Saturation, Value representation
    void SetHSV(HSV);

    // Returns the grey level corresponding to this color
    float GetGreyLevel() const;

    enum colorTone {
        Black = 0,
        Blue,
        Red,
        Magenta,
        Green,
        Cyan,
        Yellow,
        White
    };

    int ColorOctal(float red, float green, float blue);

    unsigned int GetRGBA() const;

private:

    float r; // 0, 0
    float g; // 4, 1
    float b; // 8, 2
    float a; // 12, 3
};


////////////////////////////
// SECTION: required inlines

inline
g3dColor::g3dColor(
    float rin,
    float gin,
    float bin,
    float aIn
)
    : r(rin),
    g(gin),
    b(bin),
    a(aIn)
{}

inline
g3dColor::g3dColor(
    const g3dColor& object
)
    : r(object.r),
    g(object.g),
    b(object.b),
    a(object.a)
{}

inline g3dColor& g3dColor::operator=(const g3dColor& object)
{
    if (&object == this) 
    {
        return *this;
    }

    r = object.r;
    g = object.g;
    b = object.b;
    a = object.a;
    return *this;
}

inline g3dColor&
g3dColor::operator+=(
    const g3dColor& object
    )
{
    r += object.r;
    g += object.g;
    b += object.b;
    return *this;
}

inline g3dColor&
g3dColor::operator-=(
    const g3dColor& object
    )
{
    r -= object.r;
    g -= object.g;
    b -= object.b;
    return *this;
}

inline g3dColor&
g3dColor::operator*=(
    const g3dColor& object
    )
{
    r *= object.r;
    g *= object.g;
    b *= object.b;
    return *this;
}

inline g3dColor&
g3dColor::operator*=(
    float f
    )
{
    r *= f;
    g *= f;
    b *= f;
    return *this;
}

inline g3dColor&
g3dColor::operator/=(
    float f
    )
{
    // DNOTE: WARNING: does not check (f==0.0)
    r /= f;
    g /= f;
    b /= f;
    return *this;
}

inline float& g3dColor::R() { return r; }
inline float& g3dColor::G() { return g; }
inline float& g3dColor::B() { return b; }
inline float& g3dColor::A() { return a; }

inline const float& g3dColor::GetR() const { return r; }
inline const float& g3dColor::GetG() const { return g; }
inline const float& g3dColor::GetB() const { return b; }
inline const float& g3dColor::GetA() const { return a; }

inline
float
g3dColor::GetGreyLevel() const
{
    return
        0.299f * r +
        0.589f * g +
        0.114f * b;
}



inline g3dColor&
g3dColor::Set(
    float rin,
    float gin,
    float bin,
    float aIn
)
{
    r = rin;
    g = gin;
    b = bin;
    a = aIn;
    return *this;
}

inline g3dColor&
g3dColor::SetV3(
    const float* c
)
{
    r = c[0];
    g = c[1];
    b = c[2];
    a = 1.0;
    return *this;
}

inline g3dColor&
g3dColor::SetV4(
    const float* c
)
{
    r = c[0];
    g = c[1];
    b = c[2];
    a = c[3];
    return *this;
}

// 
// Preset colors
//
inline g3dColor& g3dColor::SetBlack(float aIn)
{
    r = 0.0f; g = 0.0f; b = 0.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetRed(float aIn)
{
    r = 1.0f; g = 0.0f; b = 0.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGreen(float aIn)
{
    r = 0.0f; g = 1.0f; b = 0.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetBlue(float aIn)
{
    r = 0.0f; g = 0.0f; b = 1.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetCyan(float aIn)
{
    r = 0.0f; g = 1.0f; b = 1.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetMagenta(float aIn)
{
    r = 1.0f; g = 0.0f; b = 1.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetYellow(float aIn)
{
    r = 1.0f; g = 1.0f; b = 0.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetWhite(float aIn)
{
    r = 1.0f; g = 1.0f; b = 1.0f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey10(float aIn)
{
    r = 0.1f; g = 0.1f; b = 0.1f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey20(float aIn)
{
    r = 0.2f; g = 0.2f; b = 0.2f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey30(float aIn)
{
    r = 0.3f; g = 0.3f; b = 0.3f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey40(float aIn)
{
    r = 0.4f; g = 0.4f; b = 0.4f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey50(float aIn)
{
    r = 0.5f; g = 0.5f; b = 0.5f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey60(float aIn)
{
    r = 0.6f; g = 0.6f; b = 0.6f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey70(float aIn)
{
    r = 0.7f; g = 0.7f; b = 0.7f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey80(float aIn)
{
    r = 0.8f; g = 0.8f; b = 0.8f; a = aIn; return *this;
}

inline g3dColor& g3dColor::SetGrey90(float aIn)
{
    r = 0.9f; g = 0.9f; b = 0.9f; a = aIn; return *this;
}


#endif  // #ifdef g3dColor_h
