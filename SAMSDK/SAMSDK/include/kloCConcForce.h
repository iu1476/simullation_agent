/*   -*- mode: c++ -*-   */
#ifndef kloCConcentratedForce_h
#define kloCConcentratedForce_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCConcForce.h
//
// Description:  Concentrated force class definition.  Both the propagating
//               and non-propagating portions of the force are defined here.
//

// Includes

// Begin local includes

#include <kloCVector.h>
#include <dtmCDatumRef.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for force state class

class kloCConcentratedForceState: public kloCVectorState
{
  public:

    kloCConcentratedForceState();
    virtual kloCLoadState* Copy() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();

    // Data members

    // DDB persistence
    kloCConcentratedForceState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

// Class definition for the complete force class
class kloCConcentratedForce: public kloCVector
{
  public:

    kloCConcentratedForce();
    virtual kloCLoad* Copy() const;

    const kloCConcentratedForceState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag TypeId();

    // Methods for checking validity of data in Perturbation Steps
    bool UseFollower( const typTypeTag step); // true...
    
    kloCConcentratedForce * DeepCopy() const
    { 
        return (kloCConcentratedForce*)(this->kloCLoad::DeepCopy()); 
    }


    // ValidInPerturbationStep() uses the defualt implementation in the abstract class kloC_Vector
    virtual bool ValidInPerturbationStep(int procType, bool canUseBaseState = true) const;

    // Class data members

    static const char* constructorCmd();
    static const char* followerCmd();
    static const char* distTypeCmd();

    static const char* cf1Cmd();
    static const char* cf2Cmd();
    static const char* cf3Cmd();
    static const char* cf1StateCmd();
    static const char* cf2StateCmd();
    static const char* cf3StateCmd();

    static const char* localCoordinatesCmd();
    static const char* globalCsysName();


    // Non-propagating force data members
    /*enum ConcentratedForceEnum {
        UNIFORM, USER_DEFINED, HYDROSTATIC, FIELD,
        STAGNATION, VISCOUS, DISCRETE_FIELD
    };
    ConcentratedForceEnum distType;*/
    bool follower;
    dtmCDatumRef csys;

    // DDB persistence
    kloCConcentratedForce( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

//typedef omuPrimEnum<kloCConcentratedForce::ConcentratedForceEnum, 1> kloCConcentratedForceTypeConst;
#endif /* kloC_ConcForce_h */
