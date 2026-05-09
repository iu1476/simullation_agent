/*   -*- mode: c++ -*-   */
#ifndef kinCInteractionProperty_h
#define kinCInteractionProperty_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinCInteractionProperty.h
//
// Description:  Interaction property base class definition.
//

// Includes

// Begin local includes
//#include <memAllocationOperators.h>

#include <cowArrayCOW.h>
#include <omuPrimEnum.h>

#include <clsUid.h>
#include <clsIntCOW.h>
#include <idbUtils.h>

#include <typTypeTag.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kinCInteractionProperty  
{
  public:

    kinCInteractionProperty();
    virtual ~kinCInteractionProperty();

    virtual kinCInteractionProperty* Copy() const = 0;

    // Enums

    enum CategoryEnm { MECHANICAL, THERMAL, OTHER };

    // Services

    virtual CategoryEnm Category() const = 0;
    virtual void AssertValid() const = 0;     // Consistency checking

    // Static data members

    static const char* interactionPropertiesCmd();
    static const char* interactionPropertyCmd();
    static const char* copyConstructorCmd();
    static const char* nameCmd();
    static const char* categoryCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    kinCInteractionProperty *             DeepCopy() const {
        return (kinCInteractionProperty*)DDBDeepCopyPtr(this, DynTypeId());
    }

    // DDB persistence
    kinCInteractionProperty( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    static void CowDtor( clsIntCOW* cow );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    
private:
    clsUid m_ClsUid;
};

// Map to symbolic constant

typedef omuPrimEnum<kinCInteractionProperty::CategoryEnm,1> kinCInteractionPropertyCategoryConst;

// COW

COWARRAYCOW2_DECL(kinCInteractionProperty, cowVirtual);


#endif /* kinCInteractionProperty_h */
