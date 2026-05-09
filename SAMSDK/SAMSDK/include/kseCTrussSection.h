#ifndef kseCTrussSection_h
#define kseCTrussSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCTrussSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Begin local includes
#include <kseCSection.h>
#include <clsUid.h>

class kseCTrussSection : public kseCSection
{
public:
    kseCTrussSection();
    // Methods
    virtual void AssertValid() const;
    virtual QString MaterialName() const;

    // Default methods
    static inline double areaDef();
    // command string methods
    static const char* areaCmd();
    static const char* materialCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCTrussSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double area;
    QString material;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
inline double kseCTrussSection::areaDef()
{
    return 1;
}

#endif // kseCTrussSection_h