#ifndef kseCSolidSection_h
#define kseCSolidSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCSolidSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCSection.h>
#include <clsUid.h>


class kseCSolidSection : public kseCSection
{
public:
    kseCSolidSection();
    // Methods
    virtual void AssertValid() const = 0;

    // Default methods
    // command string methods
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const = 0;


    // ODB database interface
    kseCSolidSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kseC_SolidSection_h
