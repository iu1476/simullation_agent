/*   -*- mode: c++ -*-   */
#ifndef kbcCSubmodelBC_h
#define kbcCSubmodelBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCSubmodelBC.h
//
// Description:  Submodel BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.

// Includes

// Begin local includes
#include <kbcCBC.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


class kbcCSubmodelBCState: public kbcCBCState
{
public:
    kbcCSubmodelBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const; // Does not include deactivate flag
    virtual bool IsConditionModified() const; // Checks for mdlMODIF_CONDITION_ATT
    virtual void AssertValid() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static const char* pythonTypeName();

    static void* Ctor( clsReadVisitor& rv );
    kbcCSubmodelBCState( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    static inline bool timeScaleDef();
    static inline float scaleDefault();

    // Data members
    mdlPropBool    fixed;
    QString      globalStep;
    int             globalIncrement;
    mdlPropListInt dof;
    mdlPropDouble  centerZoneSize;
    bool            timeScale;
    mdlPropDouble  scale;

private:
    clsUid m_ClsUid;
};




// Class definition for the complete displacementBC class
class kbcCSubmodelBC: public kbcCBC
{
public:
    kbcCSubmodelBC();
    virtual kbcCBC* Copy() const;
    virtual CategoryEnm Category() const;

    virtual bool AllowedInALoadCase() const;
    virtual bool NYIForLoadCase() const;

    void AssertValid() const;

    const kbcCSubmodelBCState&
                    ConstGetState( const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const
        { return ConstGetState(stepName).IsConditionModified(); };

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static void* Ctor( clsReadVisitor& rv );
    kbcCSubmodelBC( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

    // Data members
    QString globalDrivingRegion;
    double shellThickness;
    double absoluteExteriorTolerance;
    double exteriorTolerance;

    // Class data members
    static const char* constructorCmd();
    static const char* fixedCmd();
    static const char* fixedStateCmd();
    static const char* dofCmd();
    static const char* dofStateCmd();
    static const char* globalStepCmd();
    static const char* globalIncrementCmd();
    static const char* centerZoneSizeCmd();
    static const char* centerZoneSizeStateCmd();
    static const char* globalDrivingRegionCmd();
    static const char* shellThicknessCmd();
    static const char* absoluteExteriorToleranceCmd();
    static const char* exteriorToleranceCmd();
    static const char* timeScaleCmd();
    static const char* scaleCmd();
    static const char* scaleStateCmd();

    // Messaging/database interface

    virtual bool ValidInPerturbationStep(int step,
			     bool canUseBaseStates = true) const; // false

private:
    clsUid m_ClsUid;
};



inline bool kbcCSubmodelBCState::timeScaleDef() {
    return false;
}
inline float kbcCSubmodelBCState::scaleDefault() {
    return 1.0;
}

#endif /* kbcCSubmodelBC_h */
