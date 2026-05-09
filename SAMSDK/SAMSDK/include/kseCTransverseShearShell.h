#ifndef kseCTransverseShearShell_h
#define kseCTransverseShearShell_h
///////////////////////////////////////////////////////////////////////////////
// kseCTransverseShearShell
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


class kseCTransverseShearShell
{
public:
    kseCTransverseShearShell();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    // command string methods
    static const char* k11Cmd();
    static const char* k22Cmd();
    static const char* k12Cmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCTransverseShearShell* Copy() const;


    // ODB database interface
    kseCTransverseShearShell(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double k11;
    double k22;
    double k12;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCTransverseShearShell, cowVirtual);

// Default methods implementation
#endif // kseCTransverseShearShell_h
