/* -*- mode: c++ -*- */
#ifndef dsrKBeamFeatureData_h
#define dsrKBeamFeatureData_h

//
// Includes
//

// begin local includes
#include <cowListUint.h>
#include <cowMapUint2String.h>
#include <g3dPoint.h>
#include <g3dVector.h>

#include <omiBtree.h>
#include <omiBlkBitVect.h>
#include <omiIntTableInt.h>
//
// Forward declarations
//
class gdrRenderer;
class omiBlkBitVect;
class gruProfileData;
class bmgBeamGlyph;
class g3dColor;

class dsrKBeamFeatureData;

typedef dsrKBeamFeatureData* dsrKBeamFeatureDataP;
OMIBTREE_DECL(uint, dsrKBeamFeatureDataP, dsrKMapId2BeamFeatureDataP);

//
// Class definition
//

class dsrKBeamFeatureData
{
public:

    dsrKBeamFeatureData(uint featureId);
    virtual ~dsrKBeamFeatureData();

    virtual void DrawWire(
        const bmgBeamGlyph& beamGlyph,
        gdrRenderer& renderer,
        const omiBlkBitVect* visibleEntities,
        bool hilite
    ) const;

    virtual void DrawFill(
        const bmgBeamGlyph& beamGlyph,
        gdrRenderer& renderer,
        const omiBlkBitVect* visibleEntities,
        bool hilite, bool hidden = false
    ) const;

    virtual void CreateData() = 0;
    virtual void GetDataForEntity(
        uint eId,
        g3dListPoint& start,
        g3dListPoint& end,
        g3dListVector& n1,
        g3dListVector& n2,
        gruProfileData*& profileData,
        g3dColor& color,
        float& translucency
    ) const = 0;

    // The following methods can be used for optimization and
    // performance improvements. The methods are declared consts
    // The data memembers that they change must be declared mutable.

    virtual void SetUpData() const {}; // this will help in optimization
    virtual void CleanUpData() const {};

protected:
    omiBlkBitVect  m_entityIds; // 8
    omiIntTableInt m_eid2Profile; // 56
    uint m_featureId; // 80, 20

};

#endif  // #ifdef dsrKBeamFeatureData_h