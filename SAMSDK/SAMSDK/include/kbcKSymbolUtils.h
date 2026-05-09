/* -*- mode: c++ -*- */
#ifndef kbcKSymbolUtils_h
#define kbcKSymbolUtils_h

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
class kbcCAccelerationBC;
class kbcCBC;
class kbcCDisplacementBC;
class kbcCEulerianBC;
class kbcCEulerianMotionBC;
class kbcCFluidInletOutletBC;
class kbcCFluidWallConditionBC;
class kbcCTemperatureBC;
class kbcCSubmodelBC;
class kbcCTypeBC;
class kbcCVelocityBC;
class kbcCConnAccelerationBC;
class kbcCConnDisplacementBC;
class kbcCConnVelocityBC;
class kbcCAcousticPressureBC;


//
// Function prototypes
//   gruListSymbolCOW	-- symbols of the given boundary condition
//   const kbcC* &	-- boundary condition
//   const QString & -- step name of the boundary condition state
//   const asoKScene & -- scene in which the symbols are to be drawn
//   bool		-- T/F = use highlight/regular color
//

gruListSymbolCOW kbcKGetBCSymbols(
    const kbcCBC&, 
    const QString&,
    const asoKScene&, 
    bool = false
);

gruListSymbolCOW kbcKGetAccelerationSymbols(
    const kbcCAccelerationBC&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kbcKGetAcousticPressureSymbols(
	const kbcCAcousticPressureBC&,
	const QString&,
	const asoKScene&,
	bool = false);

gruListSymbolCOW kbcKGetDisplacementSymbols(const kbcCDisplacementBC&,
    const QString&,
    const asoKScene&,
    bool = false);
gruListSymbolCOW kbcKGetTemperatureSymbols(const kbcCTemperatureBC&,
    const QString&,
    const asoKScene&,
    bool = false);
gruListSymbolCOW kbcKGetTemperatureSymbols(const kbcCSubmodelBC&,
    const QString&,
    const asoKScene&,
    bool = false);

gruListSymbolCOW kbcKGetTypeBCSymbols(
    const kbcCTypeBC&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kbcKGetVelocitySymbols(const kbcCVelocityBC&,
    const QString&,
    const asoKScene&,
    bool = false);

gruListSymbolCOW kbcKGetConnDisplacementSymbols(
    const kbcCConnDisplacementBC&,
    const QString&,
    const asoKScene&,
    bool = false
);

gruListSymbolCOW kbcKGetSubmodelSymbols(const kbcCSubmodelBC&,
    const QString&,
    const asoKScene&,
    bool = false);
gruListSymbolCOW kbcKGetEulerianBCSymbols(const kbcCEulerianBC&,
    const QString&, const asoKScene&, bool = false);
gruListSymbolCOW kbcKGetEulerianMotionBCSymbols(const kbcCEulerianMotionBC&,
    const QString&, const asoKScene&, bool = false);
gruListSymbolCOW kbcKGetFluidInletOutletBCSymbols(const kbcCFluidInletOutletBC&,
    const QString&, const asoKScene&, bool = false);
gruListSymbolCOW kbcKGetFluidWallConditionBCSymbols(const kbcCFluidWallConditionBC&,
    const QString&, const asoKScene&, bool = false);

void CalculateLocalDirections(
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

bool GetCsys(
    const asoKScene& scene, 
    const dtmCDatumRef& csys, 
    g3dPoint& origin,
    g3dVector& x1, 
    g3dVector& x2, 
    g3dVector& x3,
    dtuDatumCsysType& csysType
);


#endif  // #ifdef kbcK_symbolUtils_h