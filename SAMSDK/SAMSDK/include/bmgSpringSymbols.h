/* -*- mode: c++ -*- */
#ifndef bmgSpringSymbols_h
#define bmgSpringSymbols_h

// Includes

// Begin local includes
#include <gruListSymbolCOW.h>

class dtuDatum;
class g3dPoint;
class g3dColor;
class atrString;

gruListSymbolCOW bmgCreateSpringSymbols(
    const QString& tStr,
    const bool display1,
    const g3dPoint& pt1,
    const dtuDatum* datum1,
    const bool display2,
    const g3dPoint& pt2,
    const dtuDatum* datum2,
    const float& size,
    const g3dColor& connColor,
    bool highlight = true,
    bool showAxes = true,
    bool showType = true
);

#endif /* bmgSpringSymbols_h */
