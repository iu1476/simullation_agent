/* -*- mode: c++ -*- */
#ifndef rgnKDisplayRegion_h
#define rgnKDisplayRegion_h

//
// Begin Local Includes
//

#include <rgnKRegion.h>

//
// Forward Declarations.
//
class ftrPrimaryObject;
class dgbKDisplayGroupInstance;

//
// Class definition
// a temporary object to access sets created on a primary object
//

class rgnKDisplayRegion : public rgnKRegion
{
public:

    // Use next for regions with single owners
    rgnKDisplayRegion(const ftrFeatureList& flist,
        const QString& owner_name,
        const rgnFSet* set,
        const dgbKDisplayGroupInstance* dgInst = 0
    );

    // Use this constructor if owner of region is not known
    rgnKDisplayRegion(const ftrPrimaryObject& accessor_po,
        const QString& modelName,
        const rgnCRegion& ref,
        const dgbKDisplayGroupInstance* dgInst = 0);

    ~rgnKDisplayRegion();

    //Fill points  with the calculated display points 
    void GetDisplayPoints(
        const gdyDisplayRep& dispRep,          // display representation
        double                spacing,           // spacing between display points
        int                   minDensity,        // minimum density of display points
        rgnKDisplayFilter    entityTypeFilter,
        g3dListPoint& points) const;    // display points


    // Fill points and normals with the calculated display points and 
    // normal vectors for the Region's geometric entities..
    void GetDisplayPointsAndNormals(
        const gdyDisplayRep& dispRep,          // display representation
        double                spacing,           // spacing between display points
        int                   minDensity,        // minimum density of display points
        g3dListPoint& points,           // display points
        g3dListVector& normals,          // normals at display points
        rgnKDisplayFilter    entityTypeFilter = rgnK_DISPLAY_ON_ALL) const;


    void GetDisplayPointsAndTangents(
        const gdyDisplayRep& dispRep,         // display representation
        double                spacing,          // spacing between display points
        int                   minDensity,       // minimum density of display points
        g3dListPoint& points,          // display points
        g3dListVector& tangents,        // check attribute attached to edges
        rgnKDisplayFilter    entityTypeFilter = rgnK_DISPLAY_ON_ALL) const;

    void GetVisibleHits(gdyCompositeHitSet& hitSet);          //get only visible hits of a region that
    // might partially invisible due to display groups

    gslBBox GetBBox()const;

protected:
    void GetDisplayPointsAndVectors(
        const gdyDisplayRep& dispRep,   // display representation
        double                spacing,    // spacing between display points
        int                   minDensity, // minimum density of display points
        g3dListPoint& points,    // display points
        g3dListVector& normals,   // tangent or normal at display points
        rgnKVector           what,       // none, normal, tangent
        rgnKDisplayFilter    entityTypeFilter) const;

    const dgbKDisplayGroupInstance* dgInst; // 280, 35

private:
    void IntersectCompositeHitSet(gdyCompositeHitSet& lhs, const gdyCompositeHitSet& rhs) const;
};

#endif  // #ifdef rgnKDisplayRegion_h