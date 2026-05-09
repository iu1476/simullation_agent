/*   -*- mode: c++ -*-   */
#ifndef kbcCAcousticPressureBC_h
#define kbcCAcousticPressureBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCAcousticPressureBC.h
//
// Description:  AcousticPressureBC class definition.  Both the propagating
//               and non-propagating portions of the AcousticPressureBC are defined here.
//

// Includes

// Begin local includes
#include <kbcCDistributedBC.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kbcCAcousticPressureBCState: public kbcCDistributedBCState
{
public:
    kbcCAcousticPressureBCState();
    virtual kbcCBCState* Copy() const;

    // Messaging/database interface
    virtual void Modify(const kbcCBCState&);
    virtual void Zero();
    virtual bool IsModified() const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    virtual bool UseComplex(const typTypeTag step ) const; // false

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static const char* pythonTypeName();

    // DDB persistence
    kbcCAcousticPressureBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

    // Data members
    omiComplex cMagnitude;

private:
    clsUid m_ClsUid;
};


class kbcCAcousticPressureBC: public kbcCDistributedBC
{
public:

    kbcCAcousticPressureBC();
    virtual kbcCBC* Copy() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    virtual CategoryEnm Category() const;

    const kbcCAcousticPressureBCState& ConstGetState(const QString& stepName) const;

    virtual bool IsConditionModified(const QString &stepName) const
    { 
        return ConstGetState(stepName).IsConditionModified();
    }

    static typTypeTag TypeId();

    static const char* constructorCmd();
    virtual bool ValidInPerturbationStep(int procType,
                            bool canUseBaseState = true) const;

    // Accessors for state/procedure/step dependant data
    virtual mdlPropAttributeStateConst GetMagState( const QString& stepName ) const;
    // Imaginary returns -REAL_MAX if not valid for the given step name
    virtual double GetMagReal( const QString& ) const,
                   GetMagImag( const QString& ) const;

    // DDB persistence
    kbcCAcousticPressureBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );


private:
    clsUid m_ClsUid;
};


#endif /* kbcCAcousticPressureBC_h */
