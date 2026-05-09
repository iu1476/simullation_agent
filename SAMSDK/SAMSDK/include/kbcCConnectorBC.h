/*   -*- mode: c++ -*-   */
#ifndef kbcCConnectorBC_h
#define kbcCConnectorBC_h

///////////////////////////////////////////////////////////////////////////////
// File Name: kbcCConnectorBC.h
//

// Includes

// Begin local includes
#include <kbcCBC.h>
#include <omiComplex.h>
#include <clsxp1DArrayListString.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for ConnectorBC state class
class kbcCConnectorBCState: public kbcCBCState
{
public:
    kbcCConnectorBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static const char* pythonTypeName();

    // Data members, 64~224
    mdlPropDouble corm1; // 64, 16
    mdlPropDouble corm2; // 96, 24
    mdlPropDouble corm3; // 128, 32
    mdlPropDouble corm4; // 160, 40
    mdlPropDouble corm5; // 192, 48
    mdlPropDouble corm6; // 224, 56

    static void* Ctor( clsReadVisitor& rv );
    kbcCConnectorBCState( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for the complete ConnectorBC class
class kbcCConnectorBC: public kbcCBC
{
public:
    kbcCConnectorBC();
    virtual kbcCBC* Copy() const = 0;
    virtual CategoryEnm Category() const;

    virtual bool AllowedInALoadCase() const;
    virtual bool NYIForLoadCase() const;

    void AssertValid() const;
    const kbcCConnectorBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const
    { return ConstGetState(stepName).IsConditionModified(); };

    // Data members
    static const char* connectorsCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int step,
                             bool canUseBaseStates = true) const = 0;

    // Non-propagating data members
    clsxp1DArrayListString connectors;          // the region...really....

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
    kbcCConnectorBC( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


#endif /* kbcCConnectorBC_h */
