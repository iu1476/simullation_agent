/*   -*- mode: c++ -*-   */
#ifndef kbcCConnDisplacementBC_h
#define kbcCConnDisplacementBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCConnDisplacementBC.h
//
// Description:  Displacement BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.
//

// Includes

// Begin local includes

#include <kbcCConnectorBC.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for ConnDisplacementBC state class
class kbcCConnDisplacementBCState: public kbcCConnectorBCState
{
public:
    kbcCConnDisplacementBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* pythonTypeName();

    static void* Ctor( clsReadVisitor& rv );
    kbcCConnDisplacementBCState( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    // Data members
    omiComplex cCorm1, cCorm2, cCorm3, cCorm4, cCorm5, cCorm6;
    kbcCBucklingCaseEnm buckleCase;

private:
    clsUid m_ClsUid;
};



// Class definition for the complete ConnDisplacementBC class
class kbcCConnDisplacementBC: public kbcCConnectorBC
{
public:
    kbcCConnDisplacementBC();
    virtual kbcCBC* Copy() const;

    void AssertValid() const;
    const kbcCConnDisplacementBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const
        { return ConstGetState(stepName).IsConditionModified(); };

    // Class data members
    static const char* constructorCmd();
    static const char* buckleCaseCmd();
    static const char* fixedCmd();
    static const char* u1Cmd();
    static const char* u2Cmd();
    static const char* u3Cmd();
    static const char* ur1Cmd();
    static const char* ur2Cmd();
    static const char* ur3Cmd();
    static const char* u1StateCmd();
    static const char* u2StateCmd();
    static const char* u3StateCmd();
    static const char* ur1StateCmd();
    static const char* ur2StateCmd();
    static const char* ur3StateCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int step,
                             bool canUseBaseStates = true) const;

    // Accessors for state/procedure/step dependant data
    virtual mdlPropAttributeStateConst GetCorm1State( const QString& stepName ) const,
                                GetCorm2State( const QString& stepName ) const,
                                GetCorm3State( const QString& stepName ) const,
                                GetCorm4State( const QString& stepName ) const,
                                GetCorm5State( const QString& stepName ) const,
                                GetCorm6State( const QString& stepName ) const;
    // Imaginary returns -REAL_MAX if not valid for the given step name
    virtual double
           GetCorm1Real( const QString& ) const, GetCorm1Imag( const QString& ) const,
           GetCorm2Real( const QString& ) const, GetCorm2Imag( const QString& ) const,
           GetCorm3Real( const QString& ) const, GetCorm3Imag( const QString& ) const,
           GetCorm4Real( const QString& ) const, GetCorm4Imag( const QString& ) const,
           GetCorm5Real( const QString& ) const, GetCorm5Imag( const QString& ) const,
           GetCorm6Real( const QString& ) const, GetCorm6Imag( const QString& ) const;

    static void* Ctor( clsReadVisitor& rv );
    kbcCConnDisplacementBC( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

    // Non-propagating data members
    bool fixed;

private:
    clsUid m_ClsUid;
};


#endif /* kbcCConnDisplacementBC_h */
