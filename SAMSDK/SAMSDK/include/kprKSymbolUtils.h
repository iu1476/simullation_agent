/* -*- mode: c++ -*- */
#ifndef kprKSymbolUtils_h
#define kprKSymbolUtils_h


//
// Includes
//

// Begin local includes

#include <dtuDatumEnums.h>
#include <gruListSymbolCOW.h>

//
// Forward declarations
//

class asoKScene;
class dtmCDatumRef;
class kprCAdptMeshCons;
class kprCDispAdptMeshCons;
class kprCVelAdptMeshCons;

gruListSymbolCOW kprKGetAdptMeshConsSymbols(
    const kprCAdptMeshCons&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kprKGetDisplacementSymbols(
    const kprCDispAdptMeshCons&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kprKGetVelocitySymbols(
    const kprCVelAdptMeshCons&,
    const QString&,
    const asoKScene&,
    bool = false
);

void kprKCalculateLocalDirections(
    dtuDatumCsysType csysType,
    const g3dPoint& origin, 
    const g3dVector& x1,
    const g3dVector& x2, 
    const g3dVector& x3,
    const g3dPoint& point,
    g3dVector& uxDir, 
    g3dVector& urxDir,
    g3dVector& uyDir, 
    g3dVector& uryDir,
    g3dVector& uzDir, 
    g3dVector& urzDir,
    const float& ux, 
    const float& uy, 
    const float& uz,
    const float& urx, 
    const float& ury, 
    const float& urz
);

bool kprKGetCsys(
    const dtmCDatumRef& csys, 
    g3dPoint& origin,
    g3dVector& x1, 
    g3dVector& x2, 
    g3dVector& x3,
    dtuDatumCsysType& csysType
);


#endif  // #ifdef kprKSymbolUtils_h