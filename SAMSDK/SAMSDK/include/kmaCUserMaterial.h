#ifndef kmaCUserMaterial_h
#define kmaCUserMaterial_h
///////////////////////////////////////////////////////////////////////////////
// kmaCUserMaterial
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
#include <clsxp1DArrayListDouble.h>
#include <omuPrimEnum.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class kmaCUserMaterial : public kmaCMaterialOption
{
public:
    kmaCUserMaterial();
    // Enumerations
    enum TypeEnm {
        MECHANICAL,
        THERMAL,
        THERMOMECHANICAL
    };
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline TypeEnm typeDef();
    static inline bool unsymmDef();
    static inline clsxp1DArrayListDouble mechanicalConstantsDef();
    static inline clsxp1DArrayListDouble thermalConstantsDef();
    // command string methods
    static const char* typeCmd();
    static const char* unsymmCmd();
    static const char* mechanicalConstantsCmd();
    static const char* thermalConstantsCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCUserMaterial(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    TypeEnm type;
    bool unsymm;
    clsxp1DArrayListDouble mechanicalConstants;
    clsxp1DArrayListDouble thermalConstants;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCUserMaterial);

typedef omuPrimEnum<kmaCUserMaterial::TypeEnm, 1> kmaCUserMaterialTypeConst;

// Default methods implementation
inline kmaCUserMaterial::TypeEnm
kmaCUserMaterial::typeDef()
{
    return kmaCUserMaterial::MECHANICAL;
}

inline bool
kmaCUserMaterial::unsymmDef()
{
    return false;
}

inline clsxp1DArrayListDouble
kmaCUserMaterial::mechanicalConstantsDef()
{
    return clsxp1DArrayListDouble();
}

inline clsxp1DArrayListDouble
kmaCUserMaterial::thermalConstantsDef()
{
    return clsxp1DArrayListDouble();
}

#endif // kmaCUserMaterial_h