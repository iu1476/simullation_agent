#ifndef kmaCDepvar_h
#define kmaCDepvar_h
///////////////////////////////////////////////////////////////////////////////
// kmaCDepvar
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kmaCDepvar : public kmaCMaterialOption
{
public:
    kmaCDepvar();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline int deleteVarDef();
    static inline int nDef();
    // command string methods
    static const char* deleteVarCmd();
    static const char* nCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCDepvar(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    int deleteVar;
    int n;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCDepvar);

// Default methods implementation
inline int kmaCDepvar::deleteVarDef()
{
    return 0;
}

inline int kmaCDepvar::nDef()
{
    return 0;
}

#endif // kmaCDepvar_h