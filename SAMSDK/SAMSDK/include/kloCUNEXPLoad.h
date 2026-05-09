/*   -*- mode: c++ -*-   */
#ifndef kloCUNEXPLoad_h
#define kloCUNEXPLoad_h



///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCUNEXPLoad.h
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

class kloCUNEXPLoadState : public kloCVectorState
{
  public:
    kloCUNEXPLoadState();
    virtual kloCLoadState* Copy() const;

     // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();


    // DDB persistence'/bb
    kloCUNEXPLoadState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


class kloCUNEXPLoad: public kloCVector
{
  public:

    kloCUNEXPLoad();
    virtual kloCLoad* Copy() const;

    kloCUNEXPLoad * DeepCopy() const
    { 
        return (kloCUNEXPLoad*)(this->kloCLoad::DeepCopy()); 
    }

    const kloCUNEXPLoadState& ConstGetState(const QString& stepName) const;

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
    static const char* systemCmd();
    static const char* modelDraftCmd();

    static const char* dosageCmd();
    static const char* xCmd();
    static const char* yCmd();
    static const char* zCmd();
    static const char* depthCmd();
    static const char* reflectionCoefficientCmd();

    static const char* considerCmd();

    enum UNEXPTypeEnum { CSSRC, GEERSHUNTER };
    UNEXPTypeEnum system;

    double modelDraft;
    double dosage;
    double x;
    double y;
    double z;

    double depth;
    double reflectionCoefficient;
    bool consider;

    // DDB persistence
    kloCUNEXPLoad( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

// Type symbolic constant
typedef omuPrimEnum<kloCUNEXPLoad::UNEXPTypeEnum, 1> kloCUNEXPTypeConst;
#endif /* kloCUNEXPLoad_h */
