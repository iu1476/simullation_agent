/* -*- mode: c++ -*- */
#ifndef kcoKSymbolUtils_h
#define kcoKSymbolUtils_h

// Begin local includes
#include <gruListSymbolCOW.h>
#include <kcoCConstraint.h>
#include <rgnKDisplayRegion.h>

// Forward declarations
class asoKScene;
class gruColor;
class kcoCTie;
class kcoCEquation;
class kcoCEmbeddedRegion;
class kcoCRigidBody;
class kcoCDisplayBody;
class kcoCCoupling;
class kcoCShellSolidCoupling;
class kcoCMPC;

// Function prototypes
//   gruListSymbolCOW  -- symbols of the given interaction
//   const kcoC* &     -- constraint
//   const asoKScene & -- scene in which the symbols are to be drawn
//   bool               -- T/F = use highlight/regular color
gruListSymbolCOW kcoKGetConstraintSymbols(
    const kcoCConstraint&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetTieSymbols(
    const kcoCTie&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetEquationSymbols(
    const kcoCEquation&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetEmbeddedRgnSymbols(
    const kcoCEmbeddedRegion&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetRigidBodySymbols(
    const kcoCRigidBody&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetCouplingSymbols(
    const kcoCCoupling&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetMPCSymbols(
    const kcoCMPC&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetDisplayBodySymbols(
    const kcoCDisplayBody&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kcoKGetShellSolidCouplingSymbols(
    const kcoCShellSolidCoupling&,
    const asoKScene&,
    bool = false
);

void AddSymbols(
    gruListSymbolCOW&,
    rgnKDisplayRegion&,
    const asoKScene&,
    const g3dColor&,
    bool,
    rgnKRegion::rgnKDisplayFilter
);

void AddSymbols(
    gruListSymbolCOW&,
    const rgnCRegion&,
    const asoKScene&,
    const g3dColor&,
    bool,
    rgnKRegion::rgnKDisplayFilter
);

#endif  // #ifdef kcoKSymbolUtils_h