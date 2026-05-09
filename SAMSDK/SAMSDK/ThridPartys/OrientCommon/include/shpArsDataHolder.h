/* -*- mode: c++ -*- */
#ifndef shpArsDataHolder_h
#define shpArsDataHolder_h

//
// Begin local includes
//
#include <cowCountedHld.h>
#include <shpAnalyticRigidSurfaceData.h>
#include <shpAnalyticSurface.h>
//
// SECTION: Forward declarations
//

typedef cowCountedHld<shpAnalyticRigidSurfaceData> shpAnalyticRigidSurfaceDataHld;
typedef cowCountedHld<shpAnalyticSurface> shpAnalyticSurfaceHld;

class shpArsDataHolder
{

public:
    shpArsDataHolder():oldProfile(),newProfile(){}
    shpArsDataHolder(shpAnalyticRigidSurfaceData* o): oldProfile(o),newProfile() {}
    shpArsDataHolder(shpAnalyticSurface* n): oldProfile(),newProfile(n) {}
    bool hasValue() const { return (oldProfile.HasValue() || newProfile.HasValue()); }
    shpSuppDataPairList ConstGetDataPairList() const;
    g3dVector  ConstGetLocalCoordDef(int index) const;
    shpAnalyticRigidSurfaceDataHld oldProfile;
    shpAnalyticSurfaceHld newProfile;
};

#endif  // #ifdef shpArsDataHolder_h
