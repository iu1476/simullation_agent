/* -*- mode: c++ -*- */
#ifndef mgnKMassPropertiesDriver_h
#define mgnKMassPropertiesDriver_h

// Begin Local Includes
#include <cowListInt.h>
#include <bmeTrussBeamData.h>
#include <engKUtils.h>
#include <ftrPrimaryObject.h>
#include <gdyCompositeHit.h>
#include <gdyCompositeHitSetMap.h>
#include <gslPoint.h>
#include <gslUtils.h>
#include <mgnKSymConst.h>
#include <utlRegionMassProps.h>
#include <cowListUint.h>
#include <cowMapInt2Double.h>
#include <cowMapString2Double.h>
#include <cowMapString2ListDouble.h>
#include <cowMapString2ListInt.h>
#include <bmeFEMElemList.h>
#include <omiIntTablePtr.h>
#include <omiIntMultiMapPtr.h>
#include <utlBtreeInt2Ptr.h>
// End Local Includes

//Forward declarations
class gdyCompositeHitSet;
//class gslPoint;
class gslVector;
class gmlGCBitVect;
class gmlGeometricComponent;
class gdyBitVecCompHit;
class gmeMesh;
class g3dXForm;

//
// Class declaration
//
class mgnKMassPropertiesDriver
{
public:

    mgnKMassPropertiesDriver(const ftrPrimaryObject* ipPrimObj,
        const QString& iModelName);

    ~mgnKMassPropertiesDriver() {}

    void GetWholeModel(gdyCompositeHitSet*& opCompHitSet);

    //method to append the reinforcements on the part or instance hit sets
    void AppendReinfsOnPartInstHS(gdyCompositeHitSet*& opCompHitSet);

    utlRegionMassProps EvaluateMassProps(const gdyCompositeHitSet* ipHitSet,
        //const gdyCompositeHitSet *ipRefPtHitSet,
        utlRegionMassPropsList& oDetailedMassProps,
        omiBlkBitVect& oErrors,
        bool& oIsAxisymmetric,
        bool iUseMesh = false,
        mgnKRelativeAccuracyEnm iRAEnm = mgnK_High,
        double iUserDensity = 0.0,
        double iUserThickness = 0.0,
        bool iMIAboutCM = true,
        gslPoint iMIAboutPt = gslPoint(0.0, 0.0, 0.0));

    void AppendRefPtHits(uint iInstanceId, const ftrFeatureList& iFlist,
        gdyCompositeHitSet*& iopCompHitSet);

private:
    const ftrPrimaryObject* m_pPrimaryObj; // 0, 0
    const QString m_ModelName; // 8, 1; 16, 2

    utlRegionMassProps CalculateMassProperties(
        const gdyCompositeHitSet* ipHitSet,
        utlRegionMassPropsList& oDetailedMassProps,
        omiBlkBitVect& oErrors,
        bool iUseMesh = false,
        mgnKRelativeAccuracyEnm iRAEnm = mgnK_High,
        double iUserDensity = 0.0,
        double iUserThickness = 0.0,
        bool iMIAboutCM = true,
        gslPoint iMIAboutPt = gslPoint(0.0, 0.0, 0.0)
    );

    double CalculateArea(
        const gdyCompositeHit* ipHit,
        gslPoint& oAreaCentroid,
        gslPoint& oShellFacesCentroid,
        gslPoint& oSolidFacesCentroid,
        double& oShellSurfaceArea,
        double& oSolidSurfaceArea,
        bool iUseMesh = false,
        double iRAValue = 1e-6
    );

    utlRegionMassProps CalculateSurfaceAreaOfFaces(
        const gdyCompositeHitSet* ipHitSet,
        utlRegionMassPropsList& oDetailedMassProps,
        bool iUseMesh = false,
        mgnKRelativeAccuracyEnm iRAEnm = mgnK_High
    );

    double GetRelativeAccuracy(
        mgnKRelativeAccuracyEnm iRAEnm,
        gslFacetingAccuracy& oFacetAccuracy
    );

    void GetErrorCodes(double& ioThickness, double& ioDensity, omiBlkBitVect& oErrors,
        double iUserDensity = 0.0, double iUserThickness = 0.0, bool iIgnoreThickness = false);

    utlRegionMassProps SummarizeMassProps(utlRegionMassPropsList& iDetailedMassProps,
        bool iMIAboutCM, gslPoint iMIAboutPt);

    bool ComputePointMass(const gdyCompositeHitSetMap& iPointMassHSMap,
        const cowMapString2Double& iPointMassMap,
        const cowMapString2ListDouble& iInertiaMap,
        const cowMapString2DatumRef& iCsysRefMap,
        utlRegionMassPropsList& oPointMassPropsList);


    void ComputeNonStructuralMass(
        const gdyCompositeHitSetMap& iNonSMassHSMap,
        const cowMapString2Double& iNsmValuesMap,
        bool iUseMesh, 
        double iRAValue,
        utlRegionMassPropsList& oNSMassPropsList,
        omiBlkBitVect& oErrors
    );

    bool ComputeNSMassFromMassPerLength(const gdyCompositeHitSet& iHitSet,
        double iNsmPerLength,
        bool iUseMesh,
        double iRAValue,
        utlRegionMassPropsList& oNSMMassProps,
        omiBlkBitVect& oErrors);

    bool ComputeNSMassFromMassPerArea(const gdyCompositeHitSet& iHitSet,
        double iNsmPerArea,
        bool iUseMesh,
        double iRAValue,
        utlRegionMassPropsList& oNSMMassProps,
        omiBlkBitVect& oErrors);

    bool ComputeNSMassFromMassPerVolume(const gdyCompositeHitSet& iHitSet,
        double iNsmPerVolume,
        bool iUseMesh,
        double iRAValue,
        utlRegionMassPropsList& oNSMMassProps,
        omiBlkBitVect& oErrors,
        bool iUseTotalNsmass = false,
        double iTotalNsm = 0.0,
        double iUserDensity = 0.0, double iUserThickness = 0.0);


    bool GetGCNSMFromMassPerLength(uint iInstanceId, gmlGCBitVect& iGCBitVect,
        double iMassPerLength, bool iUseMesh,
        double iRAValue, double& oMass,
        gslPoint& oCenterOfMass, double*& opMomentOfInertia,
        omiBlkBitVect& oErrors);

    bool GetElemNSMFromMassPerLength(const bmeFEMEdgeList* ipElemEdgeList, double iMassPerLength,
        g3dXForm& XForm, double& oMass,
        gslPoint& oCenterOfMass, double*& opMomentOfInertia);

    bool GetElemNSMFromMassPerLength(const bmeFEMElemList* ipElemList, double iMassPerLength,
        g3dXForm& XForm, double& oMass,
        gslPoint& oCenterOfMass, double*& opMomentOfInertia);


    bool GetGCNSMFromMassPerArea(uint iInstanceId, gmlGCBitVect& iGCBitVect, double iMassPerArea,
        bool iUseMesh, double iRAValue, double& oMass,
        gslPoint& oCenterOfMass, double*& opMomentOfInertia,
        omiBlkBitVect& oErrors);

    bool GetElemNSMFromMassPerArea(const bmeFEMFaceList* ipElemFaceList, double iMassPerArea,
        g3dXForm& XForm, double& oMass,
        gslPoint& oCenterOfMass, double*& opMomentOfInertia);

    bool GetGCNSMFromMassPerVolume(uint iInstanceId, gmlGCBitVect& iGCBitVect, double iMassPerVolume, bool iUseMesh,
        double iRAValue, omiIntTablePtr* ipThickness,
        double& oMass, gslPoint& oCenterOfMass, double*& opMomentOfInertia,
        omiBlkBitVect& oErrors,
        bool iUseTotalNsmass = false, double iTotalMass = 0.0,
        double iUserDensity = 0.0, double iUserThickness = 0.0);

    bool GetElemNSMFromMassPerVolume(const bmeFEMElemList* ipElemList, double iMassPerVolume, g3dXForm& XForm,
        const cowMapInt2Double& iElClsIdThicknessMap,
        double& oMass, gslPoint& oCenterOfMass, double*& opMomentOfInertia,
        bool iUseTotalNsmass = false, double iTotalMass = 0.0,
        double iUserDensity = 0.0, double iUserThickness = 0.0);

    void AppendRefPtHitsForAssembly(
        const ftrPrimaryObject* ipPrimaryObj, 
        const cowListInt& iIntIDs,
        const QString& iModelName, 
        gdyCompositeHitSet*& opCompHitSet
    );

    void AppendReinfsForPO(
        const ftrPrimaryObject* ipPrimObj, 
        uint iInstanceId,
        gdyCompositeHitSet*& opCompHitSet
    );

    bool GetDirCosines(
        const ftrPrimaryObject* ipPrimaryObj, 
        const QString& iModelName,
        utlBtreeInt2Ptr& oDirCosinesList,
        utlBtreeInt2Ptr& oEntityMapList, 
        utlBtreeInt2Ptr& oMeshMapList
    );

    void DeleteDirCosines(
        utlBtreeInt2Ptr& oDirCosinesList,
        utlBtreeInt2Ptr& oEntityMapList
    );

    bool m_FacesOnly;
    bool m_HasShellFaces;
    bool m_HasSolidFaces;
};

#endif  // ifndef mgnKMassPropertiesDriverh