/*   -*- mode: c++ -*-   */
#ifndef kinCContactStd_h
#define kinCContactStd_h


// Includes


// Forward declarations
class kinCContactStdState;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


// Begin local includes
#include <kinCContactExp.h>
// TO DO
//#include <kinCSmoothingArray.h>


class kinCContactStd: public kinCContactExp
{
  public:

    kinCContactStd();

    // Services
    virtual void AssertValid() const;
    virtual void AssertValid(const QString& firstGeneralStep) const;
    virtual kinCInteraction* Copy() const;

    const kinCContactStdState& ConstGetState(
        const QString& stepName) const;


    virtual void Print();
    virtual rgnCRegionList RegionsInStep(const QString&, cowListString&);

    /* TODO
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList RegionsInStep(const QString &, cowListString &);
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    //Helper functions
    virtual atr_String Report() const;

    void InitializationInStep(const QString& stpNam, rgnCRegionList &rList);
    void SmoothingInStep(const QString& stepName, rgnCRegionList &rList);

    void DeleteInitialization(const cowListInt& );
    void AppendInitialization(const kinCRegionPairArray&,
	    const clsxpListString&);
    bool ChangeInitialization(int index, const QString&);
    cow2DArrayString Initialization(const QString& step) const;

    void DeleteSmoothing(const cowListInt& );
    void AppendSmoothing(const kinCRegionPairArray&,
	    const kinCSmoothingArray&);
    bool ChangeSmoothing(int index, const kinCSmoothing&);
    cow2DArrayString Smoothing(const QString& step) const;


    virtual bool ValidInPerturbationStep(int procType,
                             bool canUseBaseState=true) const;

    virtual bool ValidInStep( int procType,
			      bool canUseBaseState,
			      bool missingAnalysisStep,
			      int generalAnalysisProcType) const;

    // Data members
    kinCRegionPairArray initializationRegions;
    kinCRegionPairArray smoothingRegions;

    clsxpListString initializationValues;
    kinCSmoothingArray smoothingValues;
    bool globalSmoothing;
    */
    kinCContactStdState& GetState(const QString& stepName);
    kinCContactStdState& GetState(const kinCInteractionState&);

  public:

    // Static data members
    static const char* constructorCmd();
    /* TO DO
    static const char* initializationAssignmentCmd();
    static const char* smoothingAssignmentCmd();
    static const char* globalSmoothingCmd();
    static const char* constructorCmd();
    */
    static inline bool globalSmoothingDef();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCContactStd *             DeepCopy() const
    { return (kinCContactStd*)(this->kinCInteraction::DeepCopy()); }


    // DDB persistence
    static void* Ctor( clsReadVisitor& rv );
    kinCContactStd( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

  private:

    clsUid m_ClsUid;
};



class kinCContactStdState: public kinCContactExpState
{
  public:

    kinCContactStdState();

    // Services
    virtual void AssertValid() const;
    virtual void Modify(const kinCInteractionState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;
    virtual kinCInteractionState* Copy() const;

    // Data members
    // (None)

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCContactStdState *  DeepCopy() const
    { return (kinCContactStdState*)(this->kinCInteractionState::DeepCopy()); }

    // DDB persistence
    static void* Ctor( clsReadVisitor& rv );
    kinCContactStdState( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

  private:

    clsUid m_ClsUid;
};

inline bool kinCContactStd::globalSmoothingDef()
{
    return true;
}

#endif
