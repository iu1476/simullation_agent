/*   -*- mode: c++ -*-   */
#ifndef kloCGravity_h
#define kloCGravity_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloCGravity.h
//
// Description:  Gravity class definition.  Both the propagating
//               and non-propagating portions of the Gravity are defined here.
//

// Includes

// Begin local includes

#include <kloCVector.h>


// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for force state class


// Class definition for the complete force class

class kloCGravityState: public kloCVectorState
{
  public:
    kloCGravityState();
    virtual kloCLoadState* Copy() const;

//  Methods on propagating members

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char*  pythonTypeName();




    // DDB persistence
    kloCGravityState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


class kloCGravity: public kloCVector
{
  public:

    kloCGravity();
    virtual kloCLoad* Copy() const;

    kloCGravity * DeepCopy() const
    { return (kloCGravity*)(this->kloCLoad::DeepCopy()); }

    const kloCGravityState& ConstGetState(const QString& stepName) const;

    virtual bool AllowedInALoadCase() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // ValidInPerturbationStep() uses the defualt implementation in the abstract class kloCVector
    virtual bool ValidInPerturbationStep(int procType, bool canUseBaseState = true) const;

     // Class data members
    static const char* constructorCmd();

    //AIF code will create the vector and the magnitude from the three
    //magnitude values in base class

    virtual void AssertValid() const;

    // DDB persistence
    kloCGravity( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


#endif /* kloCGravity_h */
