/* -*- mode: c++ -*- */
#ifndef gruUtils_h
#define gruUtils_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <QString>

#define ADJUST_ARROW_HEAD 1

//
// Forward declarations
//

//
// Class definition
//
class gruArrowGlyph;

class gruUtils
{
public:

    static void AssertMem(const void* ptr);
    static void Assert(int condition);
    static void AdjustArrowHeadSizeByType(gruArrowGlyph& toBeAdjusted);

    // This method is used to make exponential number appear platform
    // independent. It is an expensive and specific method and should not
    // be used to handle large amount of data. Currently it is only used
    // for legend
    static QString UniformExponential(QString label);
    static uint expHelperConst;
};

#endif  // #ifdef gruUtils_h