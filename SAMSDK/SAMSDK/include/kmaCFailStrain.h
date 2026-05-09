#ifndef kmaCFailStrain_h
#define kmaCFailStrain_h
///////////////////////////////////////////////////////////////////////////////
// kmaCFailStrain
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
#include <kmaCMaterialTable.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <typTypeTag.h>

class kmaCFailStrain : public kmaCMaterialOption
{
public:
    kmaCFailStrain();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline bool temperatureDependencyDef();
    static inline int dependenciesDef();
    // command string methods
    static const char* temperatureDependencyCmd();
    static const char* dependenciesCmd();
    static const char* tableCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCFailStrain(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    bool temperatureDependency;
    int dependencies;
    kmaCMaterialTable table;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCFailStrain);

// Default methods implementation
inline bool
kmaCFailStrain::temperatureDependencyDef()
{
    return false;
}

inline int
kmaCFailStrain::dependenciesDef()
{
    return 0;
}

#endif // kmaCFailStrain_h