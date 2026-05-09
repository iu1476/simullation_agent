/* -*- mode: c++ -*- */
#ifndef sctKBeamFeatureData_h
#define sctKBeamFeatureData_h
///////////////////////////////////////////////////////////////////////////////
// This class stores the data required for beam rendering for the feature (part/instance)


//
// Includes
//

// begin local includes
#include <dsrKBeamFeatureData.h>
#include <cowListUint.h>
#include <cowMap.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <gslVector.h>
#include <gruProfileData.h>
#include <omuVarrayPtr.h>
#include <utlBtreeString2Int.h>

OMIBTREE_DECL(int, gslVector, omiBtreeInt2Vector);
//
// Forward declarations
//
class gdrRenderer;
class omiBlkBitVect;
class gruProfileData;
class bmgBeamGlyph;
class g3dColor;
class ftrPrimaryObject;
class ptoKPart;
class dgpKScene;
class gdyCompositeHitSet;
class gslBBox;
//
// Class definition
//

class sctKBeamFeatureData : public dsrKBeamFeatureData
{
public:
    sctKBeamFeatureData(
        uint featureId,
        dgpKScene* scene,
        const utlBtreeString2Int& profileMap,
        const omuVarrayPtr& beamProfiles
    );
    ~sctKBeamFeatureData();

    virtual void CreateData();
    virtual void GetDataForEntity(
        uint eId,
        g3dListPoint& start,
        g3dListPoint& end,
        g3dListVector& n1,
        g3dListVector& n2,
        gruProfileData*& profileData,
        g3dColor& color,
        float& translucency
    ) const;

    void ComputeBBox(
        const omiBlkBitVect* visibleEntities,
        gslBBox& bBox
    );

private:
    omiBtreeInt2Vector  m_eid2Normal; // 88
    dgpKScene* m_scene; // 136, 17
    const omuVarrayPtr& m_beamProfiles; // 144, 18
    const utlBtreeString2Int& m_profileMap; // 152, 19
	omiBtreeInt2Vector  m_offset;
	omiBtreeInt2Vector  m_offset2;

    void GetSingleRegionTriad(
        gdyCompositeHitSet& hitset,
        const gslVector& userN1,
        const QString& profileName,
		const gslVector& offset
    );

	void sctKBeamFeatureData::SetNormal(
		gdyCompositeHitSet& hitset,
		const gslVector& userN1,
		const QString& profileName
	);

	void sctKBeamFeatureData::SetOffset(
		gdyCompositeHitSet& hitset,
		const gslVector& offset,
		bool isOffset1
	);

};

#endif  // #ifdef sctKBeamFeatureData_h