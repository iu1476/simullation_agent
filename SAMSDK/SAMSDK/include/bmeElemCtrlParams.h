/* -*- mode: c++ -*- */
#ifndef bmeElemCtrlParams_h
#define bmeElemCtrlParams_h

//
// SECTION: System includes
//

//
// Begin Local includes
//

#include <typTypeTag.h>
#include <idbUtils.h>

#include <omuPrimEnum.h>

#include <cowCOW.h>

#include <clsUid.h>
#include <clsIntCOW.h>

//
// SECTION: Forward Declarations
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


enum bmeKinematicSplit
{
    bme_AverageStrain = 1,
    bme_Orthogonal = 2,
    bme_Centroid = 3
};

typedef omuPrimEnum<bmeKinematicSplit, 1>  bmeKinematicSplitPE;

enum bmeHourglassControl
{
    bme_RelaxStiffness = 1,
    bme_Stiffness = 2,
    bme_Viscous = 3,
    bme_Combined = 4,
    bme_Enhanced = 5,
    bme_DefaultHC = 6
};

typedef omuPrimEnum<bmeHourglassControl, 1> bmeHourglassControlPE;

enum bmeStressRate
{
    bme_Polar = 1,
    bme_Spin = 2
};

typedef omuPrimEnum<bmeStressRate, 1> bmeStressRatePE;

enum bmeElemLibrary
{
    bme_UnknownLib = 0,
    bme_STD = 1,
    bme_EXP = 2,
    bme_CFD = 3
};

enum bmeSoAccuracy
{
    bme_UnknownSoAccuracy = 0,
    bme_SoAccuracyON = 1,
    bme_SoAccuracyOFF = 2
};

enum bmeDistortionControl
{
    bme_UnknownDistortCtrl = 0,
    bme_DistortCtrlON = 1,
    bme_DistortCtrlOFF = 2,
    bme_DefaultDistortCtrl = 3
};

enum bmeElemDeletion
{
    bme_ElemDeletionUnknown = 0,
    bme_ElemDeletionON = 1,
    bme_ElemDeletionOFF = 2,
    bme_DefaultElemDeletion = 3
};



typedef omuPrimEnum<bmeSoAccuracy, 1> bme_SoAccuracyPE;

typedef omuPrimEnum<bmeElemLibrary, 1> bmeElemLibraryPE;

typedef omuPrimEnum<bmeDistortionControl, 1> bme_DistortionControlPE;

typedef omuPrimEnum<bmeElemDeletion, 1> bme_ElemDeletionPE;

class bmeElemCtrlParams
{
public: // Database interface
    bmeElemCtrlParams(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

public:
    bmeElemCtrlParams();

    // Operators 

    bool operator==(const bmeElemCtrlParams&) const;
    bool operator!=(const bmeElemCtrlParams&) const;

    // Query

    bool IsDefault() const; // Uses current element library
    bool IsDefault(bmeElemLibrary) const;  // Uses specified library
    bool HasDefaultSectionControls(bmeElemLibrary) const;
    bool HasDefaultHourglassStiffness() const;

    // Change

    void SetElemLibrary(bmeElemLibrary val) { elemLib = val; }

    void SetHrGlsStiffness(double val) { hrGlsStiffness = val; }
    void SetBendingHrGls(double val) { bendingHrGls = val; }
    void SetDrillingHrGls(double val) { drillingHrGls = val; }

    void SetKinematicSplit(bmeKinematicSplit val) { kineSplit = val; }
    void SetHourglassCtrl(bmeHourglassControl val) { hrGlsControl = val; }
    void SetWeightFactor(double val) { weightFactor = val; }

    void SetStressRate(bmeStressRate val) { stressRate = val; }

    void SetSoAccuracy(bmeSoAccuracy val) { soAccuracy = val; }
    void SetDistortionControl(bmeDistortionControl val) { distortionCtrl = val; }
    void SetLengthRatio(double val) { lengthRatio = val; }

    void SetElemDeletion(bmeElemDeletion val) { elemDeletion = val; }
    void SetMaxDegradation(double val) { maxDegradation = val; }
    void SetViscosity(double val) { viscosity = val; }

    void SetDisplHrGls(double val) { displHrGls = val; }
    void SetRotHrGls(double val) { rotHrGls = val; }
    void SetOOPDispHrGls(double val) { OOPDispHrGls = val; }

    void SetLinearBulkVisk(double val) { linearBulkVisk = val; }
    void SetQuadraticBulkVisk(double val) { quadraticBulkVisk = val; }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();



    bmeElemCtrlParams* DeepCopy() const {
        return (bmeElemCtrlParams*)DDBDeepCopyPtr(this, DynTypeId());
    }

public:

    bmeElemLibrary elemLib;

    double hrGlsStiffness;
    double bendingHrGls;
    double drillingHrGls;

    bmeKinematicSplit   kineSplit;
    bmeHourglassControl hrGlsControl;
    double weightFactor;

    bmeStressRate stressRate;

    bmeSoAccuracy soAccuracy;
    double displHrGls;
    double rotHrGls;
    double OOPDispHrGls;

    bmeDistortionControl distortionCtrl;
    double lengthRatio;

    bmeElemDeletion elemDeletion;
    double maxDegradation;
    double viscosity;
    double linearBulkVisk;
    double quadraticBulkVisk;

private:
    clsUid m_ClsUid;
};

COWCOW_DECL(bmeElemCtrlParams);

#endif // bme_ElemCtrlParams_h
