#ifndef kseCHomogenousSolidSection_h
#define kseCHomogenousSolidSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCHomogenousSolidSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCSolidSection.h>
#include <clsUid.h>


class kseCHomogenousSolidSection : public kseCSolidSection
{
public:
    kseCHomogenousSolidSection();
    // Methods
    virtual void AssertValid() const;
    virtual QString MaterialName() const;

    // Default methods
    static inline double thicknessDef();
    // command string methods
    static const char* thicknessCmd();
    static const char* materialCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCHomogenousSolidSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double thickness;
	QString material;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
inline double
kseCHomogenousSolidSection::thicknessDef()
{
    return DBL_MAX;
}

#endif // kseCHomogenousSolidSection_h
