/* -*- mode: c++ -*- */
#ifndef kinCContactControls_h
#define kinCContactControls_h

// Begin local includes
#include <cowArrayCOW.h>
#include <cowCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Enums for the container
enum kinCContactControlEnm
{
    kinC_EXPLICIT,
    kinC_STANDARD
};

class kinCContactControls  
{
  public:

    kinCContactControls(kinCContactControlEnm);
    ~kinCContactControls();

    virtual kinCContactControls* Copy() const = 0;

    // Methods
    virtual void AssertValid() const = 0;

    // Data members
    kinCContactControlEnm definition;

    // command string methods
    static const char* contactControlsCmd();
    static const char* copyCmd();         // copy constructor
    static const char* definitionCmd();
    static const char* nameCmd();         // Name of an instance
    static const char* setValuesCmd();


    // CAE messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    kinCContactControls* DeepCopy() const;

    // ODB database interface
    kinCContactControls(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

  private:
    clsUid m_ClsUid; // ODB database id
};

// Provide a name for the class which maps enums to symbolic constants
typedef omuPrimEnum<kinCContactControlEnm,1> kinCContactControlConst;

COWARRAYCOW2_DECL(kinCContactControls, cowVirtual);
#endif // kinCContactControls_h
