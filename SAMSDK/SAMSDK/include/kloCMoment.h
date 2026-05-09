/*   -*- mode: c++ -*-   */
#ifndef kloCMoment_h
#define kloCMoment_h



///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCMoment.h
//
// Description:  Moment class definition.  Both the propagating
//               and non-propagating portions of the Moment are defined here.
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


// Class definition for the complete force class

class kloCMomentState : public kloCVectorState
{
  public:
    kloCMomentState();
    virtual kloCLoadState* Copy() const;

     // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();


    // DDB persistence'/bb
    kloCMomentState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


class kloCMoment: public kloCVector
{
  public:

    kloCMoment();
    virtual kloCLoad* Copy() const;

    kloCMoment * DeepCopy() const
    { 
        return (kloCMoment*)(this->kloCLoad::DeepCopy()); 
    }

    const kloCMomentState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    // Messaging/database interface

    // Methods for checking validity of data in Perturbation Steps
    bool UseFollower( const typTypeTag step); // true...

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();



    // ValidInPerturbationStep() uses default implementation in abstract class kloCVector

    virtual bool ValidInPerturbationStep(int procType,
                            bool canUseBaseState = true) const;

    // Class data members

    static const char* constructorCmd();
    static const char* followerCmd();

    static const char* cm1Cmd();
    static const char* cm2Cmd();
    static const char* cm3Cmd();
    static const char* cm1StateCmd();
    static const char* cm2StateCmd();
    static const char* cm3StateCmd();

    static const char* localCoordinatesCmd();
    static const char* globalCsysName();

    /*enum MomentTypeEnum {
        UNIFORM, USER_DEFINED, HYDROSTATIC, FIELD,
        STAGNATION, VISCOUS, DISCRETE_FIELD
    };
    //Non-propagating data members
    MomentTypeEnum distType;*/

    bool follower;
    dtmCDatumRef csys;

    // DDB persistence
    kloCMoment( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

//typedef omuPrimEnum<kloCMoment::MomentTypeEnum, 1> kloCMomentTypeConst;
#endif /* kloCMoment_h */
