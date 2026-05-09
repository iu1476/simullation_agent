#ifndef kmaCDamping_h
#define kmaCDamping_h

///////////////////////////////////////////////////////////////////////////////
// kmaCDamping
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include

// Begin local includes
#include <kmaCMaterialOption.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kmaCDamping : public kmaCMaterialOption
{
public:
    kmaCDamping();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline double alphaDef();
    static inline double betaDef();
    static inline double compositeDef();
    static inline double structuralDef();
    // command string methods
    static const char* alphaCmd();
    static const char* betaCmd();
    static const char* compositeCmd();
    static const char* structuralCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCDamping(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double alpha; // 16, 2
    double beta; // 24, 3
    double composite; // 32, 4
    double structural; // 40, 5

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCDamping);

// Default methods implementation
inline double kmaCDamping::alphaDef()
{
    return 0;
}

inline double kmaCDamping::betaDef()
{
    return 0;
}

inline double kmaCDamping::compositeDef()
{
    return 0;
}

inline double kmaCDamping::structuralDef()
{
    return 0;
}

#endif // kmaCDamping_h
