#ifndef kseCAcousticBemSection_h
#define kseCAcousticBemSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCAcousticBemSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCGeometryShellSection.h>
#include <clsUid.h>


class kseCAcousticBemSection : public kseCGeometryShellSection
{
public:
    kseCAcousticBemSection();
    // Methods
    virtual void AssertValid() const;
    virtual QString MaterialName() const;
    virtual int NumTempPoints(bool thermal) const;

    // Default methods
    static inline int numIntPtsDef();
    // command string methods
    static const char* thicknessCmd();
    static const char* numIntPtsCmd();
    static const char* materialCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCAcousticBemSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    //double thickness;
    //int numIntPts;
    QString material;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
inline int
kseCAcousticBemSection::numIntPtsDef()
{
    return 5;
}

#endif // kseCAcousticBemSection_h
