/* -*- mode: c++ -*- */
#ifndef bmgConstraintSymbols_h
#define bmgConstraintSymbols_h

// Includes

// Begin local includes

#include <g3dPoint.h>
#include <gruListSymbolCOW.h>

gruListSymbolCOW bmgCreateCouplingSymbols(
    const g3dListPoint& refPts,
    const g3dListPoint& points,
    const double& influenceRadius,
    const float& size,
    const g3dColor& couplingColor,
    const g3dColor& spiderWebColor
);

#endif /* bmgConstraintSymbols_h */