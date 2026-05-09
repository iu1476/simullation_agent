/*   -*- mode: c++ -*-   */
#ifndef kcoCConstraint_h
#define kcoCConstraint_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kcoCConstraint.h
//
// Description:  Constraint base class definition.
//

// Includes

// Begin local includes

#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <rgnCRegionList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

//class kcoCConstraint
class kcoCConstraint 
{
  public:

    kcoCConstraint();

    virtual kcoCConstraint* Copy() const = 0;

    // Methods
    void Suppress();
    void Resume();

    bool IsSuppressed() const { return suppress; } 
 
    // Services

    virtual void AssertValid() const = 0;      // Consistency checking
    virtual rgnCRegionList ConstGetContactNodeSets() const;
    virtual rgnCRegionList Regions(rgnCRegionType) const = 0;

    // Static data members

    static const char* nameCmd();
    static const char* copyCmd();
    static const char* constraintCmd();
    static const char* constraintRepositoryCmd();
    static const char* setParametersCmd();
    
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();
    
    static const char* globalCsysName();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    bool                    suppress;

    // DDB persistence
    kcoCConstraint( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    static void CowDtor( clsIntCOW* cow );
    
private:
    clsUid m_ClsUid;
};

// Cow

COWARRAYCOW2_DECL(kcoCConstraint, cowVirtual);


#endif /* kcoCConstraint_h */
