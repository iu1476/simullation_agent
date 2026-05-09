#ifndef kseCShellSection_h
#define kseCShellSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCShellSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCSection.h>
#include <kseCTransverseShearShell.h>
#include <clsUid.h>

class kseCShellSection : public kseCSection
{
public:
    kseCShellSection();
    // Methods
    virtual void AssertValid() const = 0;

    // Default methods
    // command string methods
    static const char* transverseShearCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const = 0;


    // ODB database interface
    kseCShellSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    kseCTransverseShearShellCOW transverseShear;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kseCShellSection_h