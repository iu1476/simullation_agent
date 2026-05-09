/*   -*- mode: c++ -*-   */
#ifndef kinCContactInitialization_h
#define kinCContactInitialization_h


// Includes


// Begin local includes
#include <cowArrayCOW.h>
#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <idbUtils.h>	// Definition of DDB_DeepCopyPtr
#include <omuPrimEnum.h>


// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


// Enums for the container
enum kinCContactInitEnm
{
    kinC_EXPLICIT_INIT,
    kinC_STANDARD_INIT
};


// Class definition
class kinCContactInitialization
{
public:

    kinCContactInitialization(kinCContactInitEnm);
    ~kinCContactInitialization();

    // Members
    kinCContactInitEnm definition;

    // Methods
    virtual kinCContactInitialization* Copy() const = 0;
    virtual void AssertValid() const = 0;

    // Command string methods
    static const char* contactInitializationCmd();
    static const char* copyCmd();
    static const char* definitionCmd();
    static const char* nameCmd();         // Name of an instance
    static const char* setValuesCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCContactInitialization* DeepCopy() const 
    {
        return (kinCContactInitialization*)DDBDeepCopyPtr(this, DynTypeId());
    }

    // DDB persistence
    kinCContactInitialization(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

// Provide a name for the class which maps enums to symbolic constants
typedef omuPrimEnum<kinCContactInitEnm, 1> kinCContactInitConst;

COWARRAYCOW2_DECL(kinCContactInitialization, cowVirtual);

#endif