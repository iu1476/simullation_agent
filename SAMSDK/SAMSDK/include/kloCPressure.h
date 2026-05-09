/*   -*- mode: c++ -*-   */
#ifndef kloCPressure_h
#define kloCPressure_h

// Begin local includes
#include <kloCLoad.h>
#include <omiComplex.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for Pressure state class
class kloCPressureState: public kloCLoadState
{
public:

    kloCPressureState();
    virtual kloCLoadState* Copy() const;

    // Services

    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();

    // Data members
    mdlPropDouble magnitude;
    mdlPropDouble hZero;
    mdlPropDouble hReference;

    // this member will only keep track of whether
    // to use hZero and hReference in determining whether the load has
    // been modified
    bool useHydrostatic;

    // DDB persistence
    kloCPressureState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

class kloCPressure: public kloCLoad
{
public:
    kloCPressure();
    virtual kloCLoad* Copy() const;

    const kloCPressureState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;
    // fieldName in use is filled in by the function with the objects data.
    virtual bool UsesField( QString &fieldNameInUse ) const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Class data members

    static const char* constructorCmd();
    static const char* magnitudeCmd();
    static const char* magnitudeStateCmd();
    static const char* hZeroCmd();
    static const char* hZeroStateCmd();
    static const char* hReferenceCmd();
    static const char* hReferenceStateCmd();
    static const char* referencePointCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    virtual bool ValidInStep( int procType,
			      bool canUseBaseState=true,
			      bool ignoredParameter=false,
			      int ignoredAlso=0) const;

    virtual bool ValidInPerturbationStep(int procType,
			    bool canUseBaseState = true) const;

    virtual void AssertValid() const;

    // Data Members
	kloCLoad::DistribTypeEnum distType;
    QString distributionRef;
    rgnCRegion referencePoint;

    bool useComplex;
	omiComplex complexMagnitude;


    // DDB persistence
    kloCPressure( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    virtual bool CheckForZero( const QString &stepName ) const;
    virtual void SetStateStatusChecks();

private:
    clsUid m_ClsUid;
};

#endif