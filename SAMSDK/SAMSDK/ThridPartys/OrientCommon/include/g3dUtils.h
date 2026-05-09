/* -*- mode: c++ -*- */
#ifndef g3dUtils_h
#define g3dUtils_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dColor.h>
#include <g3dTensor.h>
#include <g3dTypes.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Operators
//

g3dVector operator-(const g3dPoint&, const g3dPoint&);

//
// SECTION: Class definition
//

class g3dUtils
{
public:
    // Color Utilities
    static void FillInColorsAndInterpolate(const cowListString& userColors, int numLevels, g3dColor* colorMap);
    static void Rainbow(g3dColor*, int numLevels, bool reverse, float alpha = 1.0);
    static void BlueToRed(g3dColor*, int numLevels, bool reverse, float alpha = 1.0);
    static void BlackToWhite(g3dColor*, int numLevels, bool reverse, float alpha = 1.0);
    static void WrapAround(g3dColor*, int numLevels, float alpha = 1.0);

    /////////////////////////
    // Linear interpolation functions for Points, Colors and Vectors. These
    // are useful for users of the library, the renderers and the graphics
    // network layer.
    static g3dPoint Interpolate(float t,
        const g3dPoint& p0,
        const g3dPoint& p1);

    static g3dColor Interpolate(float t,
        const g3dColor& c0,
        const g3dColor& c1);

    static g3dVector Interpolate(float t,
        const g3dVector& v0,
        const g3dVector& v1);

    static g3dTensor Interpolate(float t,
        const g3dTensor& t0,
        const g3dTensor& t1);

    static float Interpolate(float t,
        float s0,
        float s1);

    static float ConvertLineThickness(g3dLineThicknessEnum);
    static float ConvertMarkerSize(g3dMarkerSizeEnum);

    /////////////////////////
    // Conversions
    static int Round(float r) { return (int)(r + 0.5f); }


    /////////////////////////
    // Assertions
    static void AssertMem(const void* ptr);
    static void Assert(int condition);
};

//
// SECTION: required inlines
//

inline g3dPoint
g3dUtils::Interpolate(
    float t,
    const g3dPoint& p0,
    const g3dPoint& p1
)
{
    return g3dPoint(p0.GetX() + t * (p1.GetX() - p0.GetX()),
        p0.GetY() + t * (p1.GetY() - p0.GetY()),
        p0.GetZ() + t * (p1.GetZ() - p0.GetZ()),
        p0.GetW() + t * (p1.GetW() - p0.GetW()));
}

inline g3dColor
g3dUtils::Interpolate(
    float t,
    const g3dColor& c0,
    const g3dColor& c1
)
{
    return g3dColor(c0.GetR() + t * (c1.GetR() - c0.GetR()),
        c0.GetG() + t * (c1.GetG() - c0.GetG()),
        c0.GetB() + t * (c1.GetB() - c0.GetB()),
        c0.GetA() + t * (c1.GetA() - c0.GetA()));
}

inline g3dVector g3dUtils::Interpolate(float t, const g3dVector& v0, const g3dVector& v1)
{
    return (v0 + (t * (v1 - v0)));
}

inline g3dTensor g3dUtils::Interpolate(float, const g3dTensor&, const g3dTensor&)
{
    // TODO: WARNING: Implement
    return g3dTensor();
}

inline float
g3dUtils::Interpolate(float t, float s0, float s1)
{
    return (s0 + t * (s1 - s0));
}


#endif  // #ifdef g3dUtils_h
