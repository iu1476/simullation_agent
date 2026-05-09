/*   -*- mode: c++ -*-   */
#ifndef kbcCDistributedBC_h
#define kbcCDistributedBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name:    kbcCDistributedBC_h
//
// Description:  DistributedBC base class definition.  Both the propagating
//               and non-propagating portions of the DistributedBC base class
//               are defined here.
//

// Includes

// Begin local includes

#include <kbcCBC.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for DistributedBC state class
class kbcCDistributedBCState: public kbcCBCState
{
public:
    kbcCDistributedBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    virtual bool UseComplex(const typTypeTag step ) const { return false; }

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kbcCDistributedBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    // Propagating Data members
    mdlPropDouble magnitude;

private:
    clsUid m_ClsUid;
};



// Class definition for the complete DistributedBC class
class kbcCDistributedBC: public kbcCBC
{
public:
    kbcCDistributedBC();
    ~kbcCDistributedBC() {};

    virtual kbcCBC* Copy() const = 0;

    const kbcCDistributedBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const {
        return ConstGetState(stepName).IsConditionModified();};
    virtual void AssertValid() const;
    virtual bool AllowedInALoadCase() const;

    // Command Strings
    static const char* magnitudeCmd();
    static const char* magnitudeStateCmd();
    static const char* fixedCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Non-propagating data members
    bool fixed;
    //DistribTypeEnum distType;

    // Accessors for state/procedure/step dependant data
    virtual mdlPropAttributeStateConst GetMagState( const QString& stepName ) const;
    // Imaginary returns -REAL_MAX if not valid for the given step name
    virtual double GetMagReal( const QString& ) const,
                   GetMagImag( const QString& ) const;

    // DDB persistence
    kbcCDistributedBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

#endif /* kbcCDistributedBC_h */
