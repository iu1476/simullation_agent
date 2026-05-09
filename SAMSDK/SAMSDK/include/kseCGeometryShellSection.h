#ifndef kseCGeometryShellSection_h
#define kseCGeometryShellSection_h

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCShellSection.h>
#include <kseCRebarLayers.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif

class kseCGeometryShellSection : public kseCShellSection
{
public:
    kseCGeometryShellSection();
    // Enumerations
    enum ThicknessTypeEnm
    {
        UNIFORM,
        ANALYTICAL_FIELD,
        DISCRETE_FIELD,
        NODAL_ANALYTICAL_FIELD,
        NODAL_DISCRETE_FIELD
    };
    enum PoissonDefinitionEnm
    {
        DEFAULT,
        VALUE,
        MATERIAL,
        ELASTIC
    };
    enum IntegrationRuleEnm
    {
        SIMPSON,
        GAUSS
    };
    enum TemperatureEnm
    {
        GRADIENT,
        POINTWISE
    };
    enum IdealizationEnm
    {
        NO_IDEALIZATION,
        SMEAR_ALL_LAYERS,
        MEMBRANE,
        BENDING,
        SMEAR_ABOUT_CORE,
        NO_SIMPLIFICATION
    };
    // Methods
    virtual void AssertValid() const;
    virtual bool HasRebar() const;
    virtual bool UsesRebarOrientation() const;
    virtual void AddUserOrientations(cowListString&) const;

    // Default methods
    static inline ThicknessTypeEnm thicknessTypeDef();
    static inline bool preIntegrateDef();
    static inline PoissonDefinitionEnm poissonDefinitionDef();
    static inline double poissonDef();
    static inline IntegrationRuleEnm integrationRuleDef();
    static inline TemperatureEnm temperatureDef();
    static inline IdealizationEnm idealizationDef();
    static inline int nTempDef();
    static inline double thicknessModulusDef();
    static inline bool useDensityDef();
    static inline double densityDef();
    // command string methods
    static const char* thicknessTypeCmd();
    static const char* preIntegrateCmd();
    static const char* poissonDefinitionCmd();
    static const char* poissonCmd();
    static const char* integrationRuleCmd();
    static const char* temperatureCmd();
    static const char* idealizationCmd();
    static const char* nTempCmd();
    static const char* thicknessModulusCmd();
    static const char* useDensityCmd();
    static const char* densityCmd();
    static const char* thicknessFieldCmd();
    static const char* rebarLayersCmd();
    static const char* nodalThicknessFieldCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCGeometryShellSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    ThicknessTypeEnm thicknessType; // 40, 10
    bool preIntegrate; // 44
    PoissonDefinitionEnm poissonDefinition; // 48, 12
    double poisson; // 56, 7
    IntegrationRuleEnm integrationRule; // 64, 16
    TemperatureEnm temperature; // 68, 17
    IdealizationEnm simplification; // 72, 18
    int nTemp; // 76, 19
    double thicknessModulus; // 80, 10
    bool useDensity; // 88
    double density; // 96, 12
    QString thicknessField; // 104, 13; 112, 14
    kseCRebarLayersCOW rebarLayers; // 120
    QString nodalThicknessField; // 136, 17; 144, 18

private:
    clsUid m_ClsUid; // ODB database id

};

typedef omuPrimEnum<kseCGeometryShellSection::ThicknessTypeEnm, 1> kseCGeometryShellSectionThicknessTypeConst;
typedef omuPrimEnum<kseCGeometryShellSection::PoissonDefinitionEnm, 1> kseCGeometryShellSectionPoissonDefinitionConst;
typedef omuPrimEnum<kseCGeometryShellSection::IntegrationRuleEnm, 1> kseCGeometryShellSectionIntegrationRuleConst;
typedef omuPrimEnum<kseCGeometryShellSection::TemperatureEnm, 1> kseCGeometryShellSectionTemperatureConst;
typedef omuPrimEnum<kseCGeometryShellSection::IdealizationEnm, 1> kseCGeometryShellSectionIdealizationConst;

// Default methods implementation
inline kseCGeometryShellSection::ThicknessTypeEnm
kseCGeometryShellSection::thicknessTypeDef()
{
    return kseCGeometryShellSection::UNIFORM;
}

inline bool
kseCGeometryShellSection::preIntegrateDef()
{
    return false;
}

inline kseCGeometryShellSection::PoissonDefinitionEnm
kseCGeometryShellSection::poissonDefinitionDef()
{
    return kseCGeometryShellSection::DEFAULT;
}

inline double
kseCGeometryShellSection::poissonDef()
{
    return 0.5;
}

inline kseCGeometryShellSection::IntegrationRuleEnm
kseCGeometryShellSection::integrationRuleDef()
{
    return kseCGeometryShellSection::SIMPSON;
}

inline kseCGeometryShellSection::TemperatureEnm
kseCGeometryShellSection::temperatureDef()
{
    return kseCGeometryShellSection::GRADIENT;
}

inline kseCGeometryShellSection::IdealizationEnm
kseCGeometryShellSection::idealizationDef()
{
    return kseCGeometryShellSection::NO_IDEALIZATION;
}

inline int
kseCGeometryShellSection::nTempDef()
{
    return INT_MAX;
}

inline double
kseCGeometryShellSection::thicknessModulusDef()
{
    return DBL_MAX;
}

inline bool
kseCGeometryShellSection::useDensityDef()
{
    return false;
}

inline double
kseCGeometryShellSection::densityDef()
{
    return 0.0;
}

#endif // kseCGeometryShellSection_h