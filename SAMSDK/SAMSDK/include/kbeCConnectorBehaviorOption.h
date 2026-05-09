#ifndef kbeCConnectorBehaviorOption_h
#define kbeCConnectorBehaviorOption_h
///////////////////////////////////////////////////////////////////////////////
// kbeCConnectorBehaviorOption
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
/*  to do
#include <memAllocationOperators.h>
*/
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
//#include <omn_FixedString.h>

//class kbeCConnectorBehaviorOption : public mem_AllocationOperators
class kbeCConnectorBehaviorOption 
{
public:
    kbeCConnectorBehaviorOption();
    // Methods
    virtual void AssertValid() const = 0;
    virtual bool operator==(const kbeCConnectorBehaviorOption& ) const = 0;
    virtual bool operator!=(const kbeCConnectorBehaviorOption& ) const = 0;

    // Default methods
    // command string methods
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kbeCConnectorBehaviorOption* Copy() const = 0;


    // ODB database interface
    kbeCConnectorBehaviorOption(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kbeCConnectorBehaviorOption, cowVirtual);

// Default methods implementation
#endif // kbeCConnectorBehaviorOption_h
