/* -*- mode: c++ -*- */
#ifndef kloKSymbolUtils_h
#define kloKSymbolUtils_h

// Includes

// Begin local includes
#include <gruListSymbolCOW.h>
#include <gruLoadSymbol.h>
#include <kloCLoad.h>

// Forward declarations
class asoKScene;
class QString;
class kloCBoltLoad;
class kloCConcentratedForce;
class kloCConnectorLoad;
class kloCLineLoad;
class kloCPEGLoad;
class kloCPressure;
class kloCReferencePressure;
class kloCRotationalInertial;
class kloCShellEdgeLoad;
class kloCSubmodelStressBased;
class kloCSurfaceTraction;
class kloCVector;


// Function prototypes
//   gruListSymbolCOW	-- symbols of the given load
//   const kloC* &	-- load
//   const QString & -- step name of the load state
//   const asoKScene & -- scene in which the symbols are to be drawn
//   bool		-- T/F = use highlight/regular color
//

enum kloKGlyphDirectionEnm
{
    kloK_NORMAL, kloK_MOMENT, kloK_SHEAR, kloK_TANGENT, kloK_TRANSVERSE
};

gruListSymbolCOW kloKGetLoadSymbols(
    const kloCLoad&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kloKGetBodyForceSymbols(
    const kloCVector&, 
    const QString&,
    const asoKScene&, 
    kloCLoad::DistribTypeEnum,
    bool = false
);

gruListSymbolCOW kloKGetBoltLoadSymbols(
    const kloCBoltLoad&, 
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetPEGLoadSymbols(
    const kloCPEGLoad&, 
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetPressureSymbols(
    const kloCPressure&, 
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetRefPressureSymbols(
    const kloCReferencePressure&, 
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetShellEdgeLoadSymbols(
    const kloCShellEdgeLoad&, const QString&,
    const asoKScene&,
    gruLoadSymbol::loadShapeEnm,
    const g3dColor&,
    bool = false
);

gruListSymbolCOW kloKGetDistribLoadSymbols(
    const kloCLoad&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kloKGetLineLoadSymbols(
    const kloCLineLoad&,
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetConnectorLoadSymbols(
    const kloCVector&,
    const QString&, 
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kloKGetSubmodelStressBasedSymbols(
    const kloCSubmodelStressBased&,
    const QString&, 
    const asoKScene&,
    gruLoadSymbol::loadShapeEnm, 
    const g3dColor&, 
    bool = false
);

#endif  // #ifdef kloKSymbolUtils_h