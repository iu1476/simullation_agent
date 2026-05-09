#ifndef mgnKQueryMassPropProc_h
#define mgnKQueryMassPropProc_h

// Begin Local Includes
#include <ftrPrimaryObject.h>
#include <modCProcedure.h>
#include <bdotypes.h>
#include <gslPoint.h>
#include <mgnKMeshProc.h>
#include <mgnKSymConst.h>
#include <kmaCMaterialContainer.h>

// Forward Declarations
class brpHitRecord;
class gcuScene;
class gdyCompositeHitSet;
class kseCSection;
class modCMethod;
class modCDialogStep;
class pslPickStep;
class rgnKBasicSelectRgnStep;
class utlRegionMassProps;

class mgnKQueryMassPropProc : public mgnKMeshProc
{
public:
    mgnKQueryMassPropProc();
    ~mgnKQueryMassPropProc();

// Member functions
protected:
    void InstallHook(const omuPrimitive *);
    void StepTerminatedHook(const modCStep &);
    void ValueChangedHook(const modCStep &);


private:
    rgnKBasicSelectRgnStep *m_pSelectRgnStep; // 1968, 246
    modCDialogStep *m_pOptionsDlgStep; // 1976, 247
    gcuScene* m_pCurrentScene; // 1984, 248

    int m_NumGeomRegions; // 1992, 498
    int m_NumOrphanRegions; // 1996, 499

    void CreateAndExecPickStep();
    void CancelHook(const modCStep &);
    int NumOrphanElemsInPO() const;

    void SetPickFilters();
    void SetInstanceFilters(pslPickStep *pPickStep);
    void SetGeoRegionFilters(pslPickStep *pPickStep);
    void SetElementFilters(pslPickStep *pPickStep);

    void AddPrevSelections(gdyCompositeHitSet *ipCompHitSet);

    bool m_HasNativeMesh; // 2000
    bool m_HasOrphanMesh; // 2001
    bool m_AllowRgnFacePicks; // 2002
    int m_ComboChoice; // 2004, 501
    mgnKPickedEntitiesTypeEnm m_SelectionMethodEnm; // 2008, 502
    mgnKRelativeAccuracyEnm m_RelAccuracyEnm; // 2012, 503
    bool m_UseNativeMesh; // 2016
    bool m_UseDensity; // 2017
    bool m_UseThickness; // 2018
    double m_Density; // 2024, 253
    double m_Thickness; // 2032, 254
    bool m_MIAboutCM; // 2040
    gslPoint m_MIPtCoords; // 2048, 256

    int m_SinglePart; // 2088, 522 True for part mesh verify, or 1 instance in assy
    int m_SingleRegion; // 2092, 523 True if only 1 region in part/assembly

    mgtMeshPartArray *m_pMeshParts;// 2096, 262
    const ftrPrimaryObject* m_pPrimaryObj; // 2104, 263
    gdyCompositeHitSet *m_pCompHitSet; // 2112, 264

    void DisplayOptionsDB();
    void DisplayUseMeshError();
    void HasGeometryAndMesh(bool& oHasGeometry, bool& oHasMesh);

    void PrintBasicMassProps(const utlRegionMassProps &iMassProps, omiBlkBitVect iErrors,
                             bool iIsAxisymmetric,
			     bool refgcignored);

    void DisplayErrors(const omiBlkBitVect iErrors, bool iUserValues, bool iThicknessError,
                       bool iDensityError, bool iIncompleteValues);
    QString ValueFormat( float ioVal, float iRoundOff = 1.e6f);

    enum {
        mgnK_QueryStep = 1,
        mgnK_OptionsStep = 2 };

    bool m_OptionsBtnState; // 2120
};

#endif  // #ifdef mgnKQueryMassPropProc_h
