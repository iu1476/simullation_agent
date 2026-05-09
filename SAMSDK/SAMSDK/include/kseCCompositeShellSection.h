#ifndef kseCCompositeShellSection_h
#define kseCCompositeShellSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCCompositeShellSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCGeometryShellSection.h>
#include <kseCLayer.h>
#include <kseCSectionLayerList.h>
#include <clsUid.h>


class kseCCompositeShellSection : public kseCGeometryShellSection
{
public:
    kseCCompositeShellSection();
    // Methods
    virtual void AssertValid() const;
    virtual QString MaterialName() const;
    virtual void AddUserOrientations(cowListString&) const;
    virtual int NumTempPoints(bool thermal) const;

    // Default methods
    static inline bool symmetricDef();
    // command string methods
    static const char* symmetricCmd();
    static const char* layupCmd();
    static const char* layupNameCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCCompositeShellSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    bool symmetric;
    kseCSectionLayerList layup;
    QString layupName;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
inline bool
kseCCompositeShellSection::symmetricDef()
{
    return false;
}

#endif // kseCCompositeShellSection_h
