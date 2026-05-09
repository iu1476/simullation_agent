/* -*- mode: c++ -*- */
#ifndef kefKSymbolFactory_h
#define kefKSymbolFactory_h

// Includes

// Begin local includes
#include <gruListSymbolCOW.h>
#include <gslMatrix.h>
#include <rgnKRegion.h>


// Forward declarations
class gdyScene;
class rgnCRegion;
class kefCInertia;
class kefCPointMassInertia;
class kefCNonstructuralMass;
class kefCHeatCapacitance;
class kefCCrack;
class kefCContourIntegral;
class kefCSpring;
class kefCFastener;
class kefCPointFastener;
class kefCDiscreteFastener;
class kefCXFEMCrack;
class g3dColor;


// Class declaration
class kefKSymbolFactory
{

public:

    kefKSymbolFactory(const gdyScene&, bool hilite = false);

    gruListSymbolCOW InertiaSymbols(const kefCInertia&);
    gruListSymbolCOW CrackSymbols(const kefCCrack&);
    gruListSymbolCOW SpringSymbols(const kefCSpring&);
    gruListSymbolCOW FastenerSymbols(const kefCFastener&);

    void SetTransform(const gslMatrix& t) { transform = t; }
    void SetInstanceName(const QString& n) { instName = n; }

private:

    gruListSymbolCOW PointMassInertiaSymbols(const kefCPointMassInertia&);
    gruListSymbolCOW NonstructuralMassSymbols(const kefCNonstructuralMass&);
    gruListSymbolCOW HeatCapSymbols(const kefCHeatCapacitance&);
    gruListSymbolCOW ContourIntegralSymbols(const kefCContourIntegral&);
    gruListSymbolCOW XFEMCrackSymbols(const kefCXFEMCrack&);
    gruListSymbolCOW SpringDashpotSymbols(const kefCSpring&);
    gruListSymbolCOW PointFastenerSymbols(const kefCPointFastener&);
    gruListSymbolCOW DiscreteFastenerSymbols(const kefCDiscreteFastener&);

    void AddHollowSquareSymbols(gruListSymbolCOW& symbols,
        const rgnCRegion& regionRef,
        const g3dColor& defaultColor,
        rgnKRegion::rgnKDisplayFilter entityTypeiFilter);

    void AddSquareSymbols(gruListSymbolCOW& symbols,
        const rgnCRegion& regionRef,
        const g3dColor& defaultColor,
        rgnKRegion::rgnKDisplayFilter entityTypeFilter,
        float adjustmentRatio = 1.);

    void AddXSymbols(gruListSymbolCOW& symbols,
        const rgnCRegion& regionRef,
        const g3dColor& defaultColor,
        rgnKRegion::rgnKDisplayFilter entityTypeFilter);

    void AddWebSymbols(gruListSymbolCOW& symbols,
        const rgnCRegion& surfaceRegion,
        const gslPoint& point,
        const g3dColor& defaultColor,
        rgnKRegion::rgnKDisplayFilter entityTypeFilter,
        double rawInfluenceRadius);

    const gdyScene& scene; // 0, 0
    gslMatrix transform; // 8
    QString instName; // 144, 18; 152, 19
    bool highlight; // 160
};

#endif