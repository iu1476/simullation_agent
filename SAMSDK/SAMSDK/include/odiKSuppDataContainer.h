/*   -*- mode: c++ -*-   */
#ifndef odiKSuppDataContainer_h
#define odiKSuppDataContainer_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <mdlMapInt2Obj.h>
#include <cowArrayCOW.h>

class shpAnalyticRigidSurfaceData;

COWARRAYCOW2_DECL(shpAnalyticRigidSurfaceData, cowVirtual);
MDLMAP_INT_2_OBJ_DECL(shpAnalyticRigidSurfaceData, odiKSuppDataContainer);

#endif /* odiKSuppDataContainer_h */
