/*   -*- mode: c++ -*-   */
#ifndef kbcCSymmBC_h
#define kbcCSymmBC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcCSymmBC.h
//
// Description:  Symm BC class definition.  Both the propagating
//               and non-propagating portions of the BC are defined here.
//

// Includes

// Begin local includes

#include <kbcCBC.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;


// Class definition for typeBC state class

class kbcCSymmBCState: public kbcCBCState
{
  public:

    kbcCSymmBCState();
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

    // Data members: None

    // DDB persistence
    kbcCSymmBCState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();
    
private:
    clsUid m_ClsUid;
};


// Class definition for the complete SymmBC class

class kbcCSymmBC: public kbcCBC
{
  public:

    kbcCSymmBC();
    virtual kbcCBC* Copy() const;
    virtual CategoryEnm Category() const;
    //void AssertValid() const;

    const kbcCSymmBCState& ConstGetState(
	const QString& stepName) const;
    virtual bool IsConditionModified(const QString &stepName) const {
	return ConstGetState(stepName).IsConditionModified();};

    virtual bool AllowedInALoadCase() const;

    // Data members: None

    // Class data members
    static const char* constructorCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int step,
			     bool canUseBaseStates = true) const; // false

    // DDB persistence
    kbcCSymmBC( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    
private:
    clsUid m_ClsUid;
};



#endif /* kbcCSymmBC_h */
