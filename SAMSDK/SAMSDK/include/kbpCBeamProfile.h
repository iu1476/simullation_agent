#ifndef kbpCBeamProfile_h
#define kbpCBeamProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCBeamProfile
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class kbpCBeamProfile
{
public:
    kbpCBeamProfile();
    // Methods
    virtual void AssertValid() const = 0;
    virtual int NumTempPoints(bool threeD) const = 0;

    // Default methods
    // command string methods
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* profileRepositoryCmd();
    static const char* nameCmd();

    virtual kbpCBeamProfile* Copy() const = 0;


    // ODB database interface
    kbpCBeamProfile(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    kbpCBeamProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kbpCBeamProfile, cowVirtual);
// Default methods implementation
#endif // kbpCBeamProfile_h