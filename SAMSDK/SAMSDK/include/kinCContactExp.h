/*   -*- mode: c++ -*-   */
#ifndef kinCContactExp_h
#define kinCContactExp_h

// Includes


// Forward declarations
class kinCContactExpState;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


// Begin local includes
#include <QString>
#include <kinCInteraction.h>
#include <rgnCRegion.h>
#include <kinCRegionPair.h>
#include <mdlPropStringArray.h>
//#include <kinCPropMasterSlaveArray.h>

/* todo 
#include <mdlPropBoolArray.h>
#include <kinCPropSurfThickArray.h>
#include <kinCPropSurfOffsetArray.h>
#include <kinCPropSurfFeatureArray.h>
*/
#include <kinCSymConst.h>
#include <cow2DArrayString.h>
#include <cowListInt.h>
#include <clsUid.h>


// Class declaration
class kinCContactExp: public kinCInteraction
{
  public:

    kinCContactExp();
    kinCContactExp(kinCAnalysisTypeEnm analysis);

    // Services
    virtual kinCCategoryEnm Category() const;
    virtual void AssertValid() const;
    virtual void AssertValid(const QString& firstGeneralStep) const;
    virtual kinCInteraction* Copy() const;

    void AppendContactProperty(const QString& step,
        const kinCRegionPairArray&,
        const mdlPropStringArray&);

    /*to do
    virtual rgnCRegionList RegionsInStep(const QString&, cowListString&);

    cowListString PairsInStep(
        const QString& stp, rgnCRegionList& rList, bool incl);

    cowListString PropertyInStep(
        const QString& stepName, rgnCRegionList& rList);



    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    // Helper functions

    void MasterSlaveInStep(const QString& stepName, rgnCRegionList &rList);
    void SurfThickInStep(const QString& stepName, rgnCRegionList &rList);
    void SurfOffInStep(const QString& stepName, rgnCRegionList &rList);
    void SurfFeatInStep(const QString& stepName, rgnCRegionList &rList);

    bool WholeModelContact(const QString& step) const;
    virtual QString Report() const;

    virtual bool AddPairs(const kinCRegionPairArray&,
                  const QString& stepName,
                  bool included);
    bool RemovePairs(const kinCRegionPairArray&,
                     const QString& stepName,
                     bool included);
    virtual void CompressRegionPairs(bool incl);
    cow2DArrayString Pairs(const QString& step, bool incl) const;

    void DeleteContactProperty(const cowListInt& );
    bool ChangeContactProperty(const QString& step,
                               int index,
                               const QString& p);
    cow2DArrayString ContactProperty(const QString& step,
                                      QString& globalProp,
                                      bool stripGlobal) const;

    void DeleteSurfaceThickness(const cowListInt& );
    void AppendSurfaceThickness(const QString& stepName,
                                const kinCRegionPairArray&,
                                const kinCPropSurfThickArray&);
    bool ChangeSurfaceThickness(const QString& stepName,
                                int index,
                                const kinCSurfThick&);
    cow2DArrayString SurfaceThickness(const QString& step) const;

    void DeleteSurfaceOffset(const cowListInt& );
    void AppendSurfaceOffset(const QString& stepName,
                                const kinCRegionPairArray&,
                                const kinCPropSurfOffsetArray&);
    bool ChangeSurfaceOffset(const QString& stepName,
                                int index,
                                const kinCSurfOffset&);
    cow2DArrayString SurfaceOffset(const QString& step) const;

    void DeleteSurfaceFeature(const cowListInt& );
    void AppendSurfaceFeature(const QString& stepName,
                                const kinCRegionPairArray&,
                                const kinCPropSurfFeatureArray&);
    bool ChangeSurfaceFeature(const QString& stepName,
                                int index,
                                const kinCSurfFeature&);
    cow2DArrayString SurfaceFeature(const QString& step) const;
    
    void DeleteMasterSlave(const cowListInt& );
    void AppendMasterSlave(const QString& stepName,
                                const kinCRegionPairArray&,
                                const kinCPropMasterSlaveArray&);
    
    bool ChangeMasterSlave(const QString& stepName,
                                int index,
                                const kinCMasterSlave&);

    cow2DArrayString MasterSlave(const QString& step) const;
    */
    const kinCContactExpState& ConstGetState(
        const QString& stepName) const;

    virtual void Print();

    enum SurfaceTypeEnm { ALLSTAR, GLOBAL, SELF };

    virtual bool ValidInPerturbationStep(int procType,
                             bool canUseBaseState=true) const;

    // Data members
    
    kinCRegionPairArray includedPairs;
    kinCRegionPairArray contactPropertyPairs;
    //kinCRegionPairArray masterSlaveRegions;
    /* to do
    kinCRegionPairArray excludedPairs;
    kinCRegionPairArray surfThicknessRegions;
    kinCRegionPairArray surfOffsetRegions;
    kinCRegionPairArray surfFeatureRegions;
    kinCRegionPairArray masterSlaveRegions;
    */
    kinCAnalysisTypeEnm analysisType;

    kinCContactExpState& GetState(const QString& stepName);
    kinCContactExpState& GetState(const kinCInteractionState&);

  public:

    // Static data members
    static const char* constructorCmd();
    static const char* includedPairsCmd();
    static const char* contactPropertyAssignmentCmd();
    static const char* changeValuesInStepCmd();
    static const char* appendInStepCmd();
    static const char* useAllstarCmd();
    static const char* assignmentsCmd();
    static const char* addPairsCmd();
    static const char* removePairsCmd();
    static const char* deleteCmd();
    /* TO DO
    static const char* includedPairsCmd();
    static const char* excludedPairsCmd();
    static const char* contactPropertyAssignmentCmd();
    static const char* surfaceThicknessAssignmentCmd();
    static const char* surfaceOffsetAssignmentCmd();
    static const char* surfaceFeatureAssignmentCmd();
    static const char* masterSlaveAssignmentCmd();
    static const char* contactControlAssignmentCmd();
    static const char* constructorCmd();
    static const char* changeValuesInStepCmd();
    static const char* analysisTypeCmd();

    static const char* addPairsCmd();
    static const char* removePairsCmd();
    static const char* indicesCmd();
    static const char* indexCmd();
    static const char* valueCmd();
    static const char* reportCmd();
    */
    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCContactExp *             DeepCopy() const
    { return (kinCContactExp*)(this->kinCInteraction::DeepCopy()); }


    // DDB persistence
    static void* Ctor( clsReadVisitor& rv );
    kinCContactExp( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

  private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<kinCContactExp::SurfaceTypeEnm,1> kinCSurfaceTypeConst;



class kinCContactExpState: public kinCInteractionState
{
  public:

    kinCContactExpState();

    // Services
    virtual void AssertValid() const;
    virtual void Modify(const kinCInteractionState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;
    virtual kinCInteractionState* Copy() const;

    // Data members
    mdlPropBool useAllstar;
    mdlPropStringArray contactPropertyValues;
    //kinCPropMasterSlaveArray masterSlaveValues;

    /*
    mdlPropBoolArray activeIncludedPairs;
    mdlPropBoolArray activeExcludedPairs;
    mdlPropStringArray contactPropertyValues;
    kinCPropSurfThickArray surfThicknessValues;
    kinCPropSurfOffsetArray surfOffsetValues;
    kinCPropSurfFeatureArray surfFeatureValues;
    kinCPropMasterSlaveArray masterSlaveValues;
    */
    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCContactExpState *  DeepCopy() const
    { return (kinCContactExpState*)(this->kinCInteractionState::DeepCopy()); }

    // DDB persistence
    static void* Ctor( clsReadVisitor& rv );
    kinCContactExpState( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

  private:

    clsUid m_ClsUid;
};

#endif
