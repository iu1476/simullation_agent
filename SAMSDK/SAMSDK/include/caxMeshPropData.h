/* -*- mode: c++ -*- */
#ifndef caxMeshPropData_h
#define caxMeshPropData_h

//
// Includes
//


// Begin local includes
#include <caxConstants.h>
#include <caxEnum.h>
#include <caxStruct.h>

// End local includes


class caxSeedControls
{

    // BIASED SEED CONVENTION
    // The first element is always placed at the start vertex
    // of the acis EDGE. The elements may increase or decrease
    // along the edge depending on the choice of the last/first 
    // ratio.

public:

    caxSeedControls();

    caxSeedControls(const caxSeedControls& obj);

    // Ctor for SEEDS BY NUMBER
    caxSeedControls(int number_of_elements, caxSeedStatus, caxSeedCreator);


    // Ctor for SEEDS BY SIZE
    caxSeedControls(double approx_elem_size, caxSeedStatus, caxSeedCreator, caxSeedType = cax_SEEDBYSIZE);


    // Ctor for BIASED SEEDS BY NUMBER AND BIAS RATIO
    caxSeedControls(int number_of_elements, double last_first_ratio,
        caxSeedStatus, caxSeedCreator, caxSeedBiasMethod = cax_SEEDBIASSINGLE);


    // Ctor for BIASED SEEDS BY MIN AND MAX SIZES
    caxSeedControls(double first_size, double last_size,
        caxSeedStatus, caxSeedCreator, caxSeedBiasMethod = cax_SEEDBIASSINGLE);


    // Ctor for ACIS file restore
    caxSeedControls(int number_of_elements, double approx_elem_size,
        double last_first_ratio, caxSeedType,
        caxSeedStatus, caxSeedCreator);

    caxSeedControls(int number_of_elements, double approx_elem_size,
        double last_first_ratio, double max_rel_sag, double min_size_factor,
        double first_size, double last_size, caxSeedType, caxSeedStatus,
        caxSeedCreator, caxSeedBiasMethod = cax_SEEDBIASSINGLE);

    ~caxSeedControls() {};

    // Operators 
    caxSeedControls& operator=(const caxSeedControls&);
    bool operator==(const caxSeedControls&) const;
    bool operator!=(const caxSeedControls&) const;

    // read access
    const caxSeedStatus& GetSeedStatus()      const { return seedStatus; };
    const caxSeedType& GetSeedType()        const { return seedType; };
    const caxSeedCreator& GetSeedCreator()     const { return seedCreator; };
    const caxSeedBiasMethod& GetSeedBiasMethod()  const { return seedBiasMethod; };
    const int& GetNumElements()     const { return numElems; };
    const double& GetMaxElemSize()     const { return maxElemSize; };
    const double& GetElemSize()        const { return avgElemSize; };
    const double& GetLFRatio()         const { return lfRatio; };
    const double& GetMaxRelativeSag()  const { return  maxRelativeSag; };
    const double& GetMinElemSzFactor() const { return  minElemSizeFactor; };
    const double& GetMinElemSize()     const { return  minElemSize; };
    const caxDoubleArray& GetExplPosns()       const { return explPosns; };
    const double& GetFirstElemSize()   const { return  firstElemSize; };
    const double& GetLastElemSize()    const { return  lastElemSize; };

    const bool& GetSeedStatus_AsIs()      const { return seedStatus_asis; };
    const bool& GetSeedType_AsIs()        const { return seedType_asis; };
    const bool& GetSeedCreator_AsIs()     const { return seedCreator_asis; };
    const bool& GetSeedBiasMethod_AsIs()  const { return seedBiasMethod_asis; };
    const bool& GetNumElements_AsIs()     const { return numElems_asis; };
    const bool& GetMaxElemSize_AsIs()     const { return maxElemSize_asis; };
    const bool& GetLFRatio_AsIs()         const { return lfRatio_asis; };
    const bool& GetMaxRelativeSag_AsIs()  const { return maxRelativeSag_asis; };
    const bool& GetMinElemSzFactor_AsIs() const { return minElemSizeFactor_asis; };
    const bool& GetFirstElemSize_AsIs()   const { return firstElemSize_asis; };
    const bool& GetLastElemSize_AsIs()    const { return lastElemSize_asis; };

    // Returns TRUE if elements increase in size WRT CURVE parameter
    bool              GetBiasSense() const;

    // write access
    void SetElemSize(double avg_elem_sz) { avgElemSize = avg_elem_sz; };
    void SetNumElements(int num_elem) { numElems = num_elem; };
    void SetMaxElemSize(double max_elem_sz);
    void SetLFRatio(double lf_ratio) { lfRatio = lf_ratio; };
    void SetSeedStatus(caxSeedStatus status) { seedStatus = status; };
    void SetSeedType(caxSeedType st) { seedType = st; };
    void SetSeedCreator(caxSeedCreator sc) { seedCreator = sc; };
    void SetSeedBiasMethod(caxSeedBiasMethod sb) { seedBiasMethod = sb; };
    void SetMaxRelativeSag(double sag) { maxRelativeSag = sag; };
    void SetMinElemSzFactor(double sz);
    void SetFirstElemSize(double first_size) { firstElemSize = first_size; };
    void SetLastElemSize(double last_size) { lastElemSize = last_size; };
    void SetExplPosns(caxDoubleArray listdouble);

    void SetSeedStatus_AsIs(bool val) { seedStatus_asis = val; };
    void SetSeedType_AsIs(bool val) { seedType_asis = val; };
    void SetSeedCreator_AsIs(bool val) { seedCreator_asis = val; };
    void SetSeedBiasMethod_AsIs(bool val) { seedBiasMethod_asis = val; };
    void SetNumElements_AsIs(bool val) { numElems_asis = val; };
    void SetMaxElemSize_AsIs(bool val) { maxElemSize_asis = val; };
    void SetLFRatio_AsIs(bool val) { lfRatio_asis = val; };
    void SetMaxRelativeSag_AsIs(bool val) { maxRelativeSag_asis = val; };
    void SetMinElemSzFactor_AsIs(bool val) { minElemSizeFactor_asis = val; };
    void SetFirstElemSize_AsIs(bool val) { firstElemSize_asis = val; };
    void SetLastElemSize_AsIs(bool val) { lastElemSize_asis = val; };

    // transfer as-is values from ctrls to this
    void TransferAsIsControls(const caxSeedControls& ctrls);
    void ClearAsIsFlags();

private:

    caxSeedStatus  seedStatus;
    caxSeedType    seedType;
    caxSeedCreator seedCreator;
    caxSeedBiasMethod seedBiasMethod;
    int             numElems;
    double          maxElemSize;
    double          avgElemSize;
    double          lfRatio;
    double          maxRelativeSag;
    double          minElemSizeFactor;
    double          minElemSize;
    double          firstElemSize;
    double          lastElemSize;
    caxDoubleArray explPosns;

    // as-is flags
    bool seedStatus_asis,
        seedType_asis,
        seedCreator_asis,
        seedBiasMethod_asis,
        numElems_asis,
        maxElemSize_asis,
        lfRatio_asis,
        maxRelativeSag_asis,
        minElemSizeFactor_asis,
        firstElemSize_asis,
        lastElemSize_asis;
};




class caxMeshControls
{

public:

    caxMeshControls();
    caxMeshControls(caxMeshTopology, caxMeshTechnique,
        caxMeshTransition mesh_trans = cax_MINIMUMTRANS,
        caxAllowStructAlg allow_struct = cax_DISALLOW_STRUCT_ALG,
        double threshold_angle = 0.0);

    ~caxMeshControls();

    // Operators 
    bool operator==(const caxMeshControls&) const;
    bool operator!=(const caxMeshControls&) const;

    const caxMeshTopology& GetMeshTopology()  const { return meshTopology; }
    const caxMeshTechnique& GetMeshTechnique() const { return meshTechnique; }
    const caxMeshAlgorithm& GetMeshAlgorithm() const { return meshAlgorithm; }
    const caxMeshTransition& GetMeshTransition() const { return meshTransition; }
    const caxAllowStructAlg& GetAllowStructAlg() const { return allowStructAlg; }
    const double& GetGrowthRatio() const { return growthRatio; }


    caxMeshTopology& GetMeshTopology() { return meshTopology; }
    caxMeshTechnique& GetMeshTechnique() { return meshTechnique; }
    caxMeshAlgorithm& GetMeshAlgorithm() { return meshAlgorithm; }
    caxMeshTransition& GetMeshTransition() { return meshTransition; }
    caxAllowStructAlg& GetAllowStructAlg() { return allowStructAlg; }
    double& GetGrowthRatio() { return growthRatio; }







    void SetMeshTopology(caxMeshTopology val) { meshTopology = val; }
    void SetMeshTechnique(caxMeshTechnique val) { meshTechnique = val; }
    void SetMeshAlgorithm(caxMeshAlgorithm val);
    void SetMeshTransition(caxMeshTransition val) { meshTransition = val; }
    void SetAllowStructAlg(caxAllowStructAlg val) { allowStructAlg = val; }
    void SetGrowthRatio(double val) { growthRatio = val; }


    // Data Change

    void ResetMeshTechnique() { meshTechnique = cax_MTECH_UNKNOWN; }


private:

    caxMeshTopology   meshTopology;
    caxMeshTechnique  meshTechnique;
    caxMeshAlgorithm  meshAlgorithm;
    caxMeshTransition meshTransition;
    caxAllowStructAlg allowStructAlg;
    double             growthRatio;

};



class caxElemCtrlParams
{

public:

    caxElemCtrlParams();
    caxElemCtrlParams(const caxElemCtrlParams& obj);

    ~caxElemCtrlParams();

    // Operators 
    caxElemCtrlParams& operator=(const caxElemCtrlParams&);
    bool operator==(const caxElemCtrlParams&) const;
    bool operator!=(const caxElemCtrlParams&) const;

    // Used to make journaling more compact
    void FlagDataChanges(const caxElemCtrlParams& old_record);

    // Access 
    const char* GetElemType() const { return elemType; }
    const caxGeomOrder& GetGeomOrder()   const { return geomOrder; }
    const caxElemLibrary& GetElemLibrary() const { return elemLib; }

    caxGeomOrder& GetGeomOrder() { return geomOrder; }
    caxElemLibrary& GetElemLibrary() { return elemLib; }




    const bool& HrGlsStiffnessDefined() const { return hrGlsStiffnessDefined; }
    const bool& BendingHrGlsDefined()   const { return bendingHrGlsDefined; }
    const bool& DrillingHrGlsDefined()  const { return drillingHrGlsDefined; }
    const bool& LengthRatioDefined()    const { return lengthRatioDefined; }
    const bool& MaxDegradationDefined() const { return  maxDegradationDefined; }
    const bool& ViscosityDefined()      const { return viscosityDefined; }
    const double& GetHrGlsStiffness()     const { return hrGlsStiffness; }
    const double& GetBendingHrGls()       const { return bendingHrGls; }
    const double& GetDrillingHrGls()      const { return drillingHrGls; }
    const double& GetLengthRatio()        const { return lengthRatio; }
    const double& GetMaxDegradation()     const { return maxDegradation; }
    const double& GetViscosity()          const { return viscosity; }


    bool& LengthRatioDefined() { return lengthRatioDefined; }
    double& GetHrGlsStiffness() { return hrGlsStiffness; }
    double& GetBendingHrGls() { return bendingHrGls; }
    double& GetDrillingHrGls() { return drillingHrGls; }
    double& GetLengthRatio() { return lengthRatio; }
    double& GetMaxDegradation() { return maxDegradation; }
    double& GetViscosity() { return viscosity; }


    const caxKinematicSplit& GetKinematicSplit() const { return kineSplit; }
    const caxHourglassControl& GetHourglassCtrl()  const { return hrGlsControl; }
    const caxDistortionControl& GetDistortionCtrl() const { return distortionControl; }
    const caxElemDeletion& GetElemDeletion()   const { return elemDeletion; }

    caxKinematicSplit& GetKinematicSplit() { return kineSplit; }
    caxHourglassControl& GetHourglassCtrl() { return hrGlsControl; }
    caxDistortionControl& GetDistortionCtrl() { return distortionControl; }
    caxElemDeletion& GetElemDeletion() { return elemDeletion; }

    bool   WeightFactorDefined() const { return (hrGlsControl == cax_COMBINED); }
    const double& GetWeightFactor()     const { return weightFactor; }
    const caxStressRate& GetStressRate() const { return stressRate; }

    double& GetWeightFactor() { return weightFactor; }
    caxStressRate& GetStressRate() { return stressRate; }


    const caxSoAccuracy& GetSoAccuracy() const { return soAccuracy; }
    caxSoAccuracy& GetSoAccuracy() { return soAccuracy; }

    const bool& DisplHrGlsDefined()   const { return displHrGlsDefined; }
    const bool& RotHrGlsDefined()     const { return rotHrGlsDefined; }
    const bool& OOPDispHrGlsDefined() const { return oOPDispHrGlsDefined; }
    const bool& LinearBulkViskDefined() const { return linearBulkViskDefined; }
    const bool& QuadraticBulkViskDefined() const { return quadraticBulkViskDefined; }

    const double& GetDisplHrGls()       const { return displHrGls; }
    const double& GetRotHrGls()         const { return rotHrGls; }
    const double& GetOOPDispHrGls()     const { return OOPDispHrGls; }
    const double& GetLinearBulkVisk()   const { return linearBulkVisk; }
    const double& GetQuadraticBulkVisk() const { return quadraticBulkVisk; }

    bool& DisplHrGlsDefined() { return displHrGlsDefined; }
    bool& RotHrGlsDefined() { return rotHrGlsDefined; }
    bool& OOPDispHrGlsDefined() { return oOPDispHrGlsDefined; }
    bool& LinearBulkViskDefined() { return linearBulkViskDefined; }
    bool& QuadraticBulkViskDefined() { return quadraticBulkViskDefined; }

    double& GetDisplHrGls() { return displHrGls; }
    double& GetRotHrGls() { return rotHrGls; }
    double& GetOOPDispHrGls() { return OOPDispHrGls; }
    double& GetLinearBulkVisk() { return linearBulkVisk; }
    double& GetQuadraticBulkVisk() { return quadraticBulkVisk; }


    // Change
    void SetElemType(const char* val);
    void SetGeomOrder(caxGeomOrder val) { geomOrder = val; }
    void SetElemLibrary(caxElemLibrary val) { elemLib = val; }

    void SetHrGlsStiffness(double val);
    void SetBendingHrGls(double val);
    void SetDrillingHrGls(double val);

    void SetKinematicSplit(caxKinematicSplit val) { kineSplit = val; }
    void SetHourglassCtrl(caxHourglassControl val) { hrGlsControl = val; }
    void SetDistortionCtrl(caxDistortionControl val) { distortionControl = val; }
    void SetWeightFactor(double val) { weightFactor = val; }

    void SetStressRate(caxStressRate val) { stressRate = val; }

    void SetSoAccuracy(caxSoAccuracy val) { soAccuracy = val; }

    void SetElemDeletion(caxElemDeletion val) { elemDeletion = val; }

    void SetDisplHrGls(double val);
    void SetRotHrGls(double val);
    void SetOOPDispHrGls(double val);
    void SetLinearBulkVisk(double val) { linearBulkVisk = val; }
    void SetQuadraticBulkVisk(double val) { quadraticBulkVisk = val; }

    void SetLengthRatio(double val);
    void SetMaxDegradation(double val) { maxDegradation = val; }
    void SetViscosity(double val) { viscosity = val; }

    // We need the following for the ACIS database read.
    void   SetHrGlsStiffnessDefined(bool val) { hrGlsStiffnessDefined = val; }
    void   SetBendingHrGlsDefined(bool val) { bendingHrGlsDefined = val; }
    void   SetDrillingHrGlsDefined(bool val) { drillingHrGlsDefined = val; }
    void   SetLengthRatioDefined(bool val) { lengthRatioDefined = val; }
    void   SetDisplHrGlsDefined(bool val) { displHrGlsDefined = val; }
    void   SetRotHrGlsDefined(bool val) { rotHrGlsDefined = val; }
    void   SetOOPDispHrGlsDefined(bool val) { oOPDispHrGlsDefined = val; }
    void   SetLinearBulkViskDefined(bool val) { linearBulkViskDefined = val; }
    void   SetQuadraticBulkViskDefined(bool val) { quadraticBulkViskDefined = val; }

    void   SetMaxDegradationDefined(bool val) { maxDegradationDefined = val; }
    void   SetViscosityDefined(bool val) { viscosityDefined = val; }

private:

    char elemType[16];

    caxGeomOrder geomOrder;

    caxElemLibrary elemLib;

    bool   hrGlsStiffnessDefined;
    bool   bendingHrGlsDefined;
    bool   drillingHrGlsDefined;
    bool   lengthRatioDefined;
    bool   maxDegradationDefined;
    bool   viscosityDefined;

    double hrGlsStiffness;
    double bendingHrGls;
    double drillingHrGls;
    double lengthRatio;
    double maxDegradation;
    double viscosity;

    caxKinematicSplit   kineSplit;
    caxHourglassControl hrGlsControl;
    caxDistortionControl distortionControl;
    double weightFactor;
    caxSoAccuracy soAccuracy;

    caxStressRate stressRate;
    caxElemDeletion elemDeletion;


    bool displHrGlsDefined;
    bool rotHrGlsDefined;
    bool oOPDispHrGlsDefined;
    bool linearBulkViskDefined;
    bool quadraticBulkViskDefined;

    double displHrGls;
    double rotHrGls;
    double OOPDispHrGls;
    double linearBulkVisk;
    double quadraticBulkVisk;
};




class caxElemControls
{
public:

    caxElemControls();

    caxElemControls(caxElemCtrlParams, caxElemCtrlParams, caxElemCtrlParams);

    ~caxElemControls();

    // Operators 
    bool operator==(const caxElemControls&) const;
    bool operator!=(const caxElemControls&) const;

    // Returns Library/Order for the class as a whole
    // If there is a conflict it returns unknown.
    caxElemLibrary GetElemLibrary()     const;
    caxGeomOrder   GetGeomOrder()       const;

    const char* GetLineQuadHexElem() const;
    const char* GetTriWedgeElem()    const;
    const char* GetTetElem()         const;

    caxElemCtrlParams GetLineQuadHexParams() const { return LQH_ElemParams; }
    caxElemCtrlParams GetTriWedgeParams()    const { return TW_ElemParams; }
    caxElemCtrlParams GetTetParams()         const { return Tet_ElemParams; }

    caxElemCtrlParams& GetLineQuadHexParams() { return LQH_ElemParams; }
    caxElemCtrlParams& GetTriWedgeParams() { return TW_ElemParams; }
    caxElemCtrlParams& GetTetParams() { return Tet_ElemParams; }


private:
    caxElemCtrlParams LQH_ElemParams;  // Primary elem params
    caxElemCtrlParams TW_ElemParams;   // Secondary elem params
    caxElemCtrlParams Tet_ElemParams;  // Tertiary elem params

};

#endif  // #ifdef caxMeshPropData_h