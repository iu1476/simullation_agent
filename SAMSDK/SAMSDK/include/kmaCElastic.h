#ifndef kmaCElastic_h
#define kmaCElastic_h
///////////////////////////////////////////////////////////////////////////////
// kmaCElastic
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
#include <kmaCFailStrain.h>
#include <kmaCFailStress.h>
#include <kmaCMaterialTable.h>
#include <omuPrimEnum.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kmaCElastic : public kmaCMaterialOption
{
public:
    kmaCElastic();
    // Enumerations
    enum TypeEnm 
    {
        ISOTROPIC,
        ORTHOTROPIC,
        ANISOTROPIC,
        ENGINEERING_CONSTANTS,
        LAMINA,
        TRACTION,
        COUPLED_TRACTION,
        SHORT_FIBER,
        SHEAR
    };
    enum ModuliEnm 
    {
        INSTANTANEOUS,
        LONG_TERM
    };
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline TypeEnm typeDef();
    static inline bool noCompressionDef();
    static inline bool noTensionDef();
    static inline bool temperatureDependencyDef();
    static inline int dependenciesDef();
    static inline ModuliEnm moduliDef();
    // command string methods
    static const char* typeCmd();
    static const char* noCompressionCmd();
    static const char* noTensionCmd();
    static const char* temperatureDependencyCmd();
    static const char* dependenciesCmd();
    static const char* moduliCmd();
    static const char* tableCmd();
    static const char* failStressCmd();
    static const char* failStrainCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCElastic(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    TypeEnm type;
    bool noCompression;
    bool noTension;
    bool temperatureDependency;
    int dependencies;
    ModuliEnm moduli;
    kmaCMaterialTable table;
    kmaCFailStressCOW failStress;
    kmaCFailStrainCOW failStrain;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCElastic);

typedef omuPrimEnum<kmaCElastic::TypeEnm, 1> kmaCElasticTypeConst;
typedef omuPrimEnum<kmaCElastic::ModuliEnm, 1> kmaCElasticModuliConst;

// Default methods implementation
inline kmaCElastic::TypeEnm
kmaCElastic::typeDef()
{
    return kmaCElastic::ISOTROPIC;
}

inline bool
kmaCElastic::noCompressionDef()
{
    return false;
}

inline bool
kmaCElastic::noTensionDef()
{
    return false;
}

inline bool
kmaCElastic::temperatureDependencyDef()
{
    return false;
}

inline int
kmaCElastic::dependenciesDef()
{
    return 0;
}

inline kmaCElastic::ModuliEnm
kmaCElastic::moduliDef()
{
    return kmaCElastic::LONG_TERM;
}

#endif // kmaCElastic_h