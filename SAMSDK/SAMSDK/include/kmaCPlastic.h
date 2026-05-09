#ifndef kmaCPlastic_h
#define kmaCPlastic_h
///////////////////////////////////////////////////////////////////////////////
// kmaC_Plastic
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
/*#include <kmaCRateDependent.h>
#include <kmaCCycledPlastic.h>
#include <kmaCOrnl.h>
#include <kmaCPotential.h>
#include <kmaCCyclicHardening.h>
#include <kmaCAnnealTemperature.h>*/
#include <kmaCMaterialTable.h>
#include <omuPrimEnum.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kmaCPlastic : public kmaCMaterialOption
{
public:
    kmaCPlastic();
    // Enumerations
    enum HardeningEnm {
        ISOTROPIC,
        KINEMATIC,
        COMBINED,
        JOHNSON_COOK,
        USER
    };
    enum DataTypeEnm {
        HALF_CYCLE,
        PARAMETERS,
        STABILIZED
    };
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline HardeningEnm hardeningDef();
    static inline bool rateDef();
    static inline DataTypeEnm dataTypeDef();
    static inline bool strainRangeDependencyDef();
    static inline int numBackstressesDef();
    static inline bool temperatureDependencyDef();
    static inline int dependenciesDef();
    // command string methods
    static const char* hardeningCmd();
    static const char* rateCmd();
    static const char* dataTypeCmd();
    static const char* strainRangeDependencyCmd();
    static const char* numBackstressesCmd();
    static const char* temperatureDependencyCmd();
    static const char* dependenciesCmd();
    static const char* tableCmd();
    static const char* rateDependentCmd();
    static const char* potentialCmd();
    static const char* cyclicHardeningCmd();
    static const char* ornlCmd();
    static const char* cycledPlasticCmd();
    static const char* annealTemperatureCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;


    // ODB database interface
    kmaCPlastic(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    HardeningEnm hardening;
    bool rate;
    DataTypeEnm dataType;
    bool strainRangeDependency;
    int numBackstresses;
    bool temperatureDependency;
    int dependencies;
    kmaCMaterialTable table;
    /*kmaCRateDependentCOW rateDependent;
    kmaCPotentialCOW potential;
    kmaCCyclicHardeningCOW cyclicHardening;
    kmaCOrnlCOW ornl;
    kmaCCycledPlasticCOW cycledPlastic;
    kmaCAnnealTemperatureCOW annealTemperature;*/

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW_DECL(kmaCPlastic);

typedef omuPrimEnum<kmaCPlastic::HardeningEnm,1> kmaCPlasticHardeningConst;
typedef omuPrimEnum<kmaCPlastic::DataTypeEnm,1> kmaCPlasticDataTypeConst;

// Default methods implementation
inline kmaCPlastic::HardeningEnm
kmaCPlastic::hardeningDef()
{
    return kmaCPlastic::ISOTROPIC;
}

inline bool
kmaCPlastic::rateDef()
{
    return false;
}

inline kmaCPlastic::DataTypeEnm
kmaCPlastic::dataTypeDef()
{
    return kmaCPlastic::HALF_CYCLE;
}

inline bool
kmaCPlastic::strainRangeDependencyDef()
{
    return false;
}

inline int
kmaCPlastic::numBackstressesDef()
{
    return 1;
}

inline bool
kmaCPlastic::temperatureDependencyDef()
{
    return false;
}

inline int
kmaCPlastic::dependenciesDef()
{
    return 0;
}

#endif // kmaC_Plastic_h
