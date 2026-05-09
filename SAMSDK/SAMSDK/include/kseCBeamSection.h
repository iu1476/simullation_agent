#ifndef kseCBeamSection_h
#define kseCBeamSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCBeamSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCSection.h>
#include <kseCTransverseShearBeam.h>
#include <clsxp2DArrayDouble.h>
#include <clsxp1DArrayListDouble.h>
#include <omuPrimEnum.h>
#include <clsUid.h>


class kseCBeamSection : public kseCSection
{
public:
    kseCBeamSection();
    // Enumerations
    enum IntegrationEnm {
        BEFORE_ANALYSIS,
        DURING_ANALYSIS
    };
    enum TemperatureVarEnm {
        LINEAR,
        INTERPOLATED
    };
    enum SubmergedEnm {
        FULLY,
        HALF
    };

    enum BeamShapeEnm {
        CONSTANT,
        TAPERED
    };
    // Methods
    virtual void AssertValid() const;
    virtual QString MaterialName() const;
    virtual int NumTempPoints(bool thermal) const;

    // Default methods
    static inline double poissonRatioDef();
    static inline bool thermalExpansionDef();
    static inline bool temperatureDependencyDef();
    static inline int dependenciesDef();
    static inline double densityDef();
    static inline double referenceTemperatureDef();
    static inline TemperatureVarEnm temperatureVarDef();
    static inline double alphaDampingDef();
    static inline double betaDampingDef();
    static inline double compositeDampingDef();
    static inline bool useFluidInertiaDef();
    static inline SubmergedEnm submergedDef();
    static inline double fluidMassDensityDef();
    static inline double crossSectionRadiusDef();
    static inline double lateralMassCoefDef();
    static inline double axialMassCoefDef();
    static inline double massOffsetXDef();
    static inline double massOffsetYDef();
    static inline clsxp2DArrayDouble tableDef();
    static inline clsxp2DArrayDouble outputPtsDef();
    static inline clsxp1DArrayListDouble centroidDef();
    static inline clsxp1DArrayListDouble shearCenterDef();
    // command string methods
    static const char* integrationCmd();
    static const char* poissonRatioCmd();
    static const char* thermalExpansionCmd();
    static const char* consistentMassMatrixCmd();
    static const char* temperatureDependencyCmd();
    static const char* dependenciesCmd();
    static const char* densityCmd();
    static const char* referenceTemperatureCmd();
    static const char* temperatureVarCmd();
    static const char* alphaDampingCmd();
    static const char* betaDampingCmd();
    static const char* compositeDampingCmd();
    static const char* useFluidInertiaCmd();
    static const char* submergedCmd();
    static const char* fluidMassDensityCmd();
    static const char* crossSectionRadiusCmd();
    static const char* lateralMassCoefCmd();
    static const char* axialMassCoefCmd();
    static const char* massOffsetXCmd();
    static const char* massOffsetYCmd();
    static const char* profileCmd();
    static const char* materialCmd();
    static const char* tableCmd();
    static const char* outputPtsCmd();
    static const char* beamTransverseShearCmd();
    static const char* centroidCmd();
    static const char* shearCenterCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* beamShapeCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCBeamSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    IntegrationEnm integration; // 16, 4
    double poissonRatio; // 24, 3
    bool thermalExpansion; // 32, 32
    bool consistentMassMatrix; // 33, 33
    bool temperatureDependency; // 34, 34
    int dependencies; // 36, 9
    double density; // 40, 5
    double referenceTemperature; // 48, 6
    TemperatureVarEnm temperatureVar; // 56, 14
    double alphaDamping; // 64, 8
    double betaDamping; // 72, 9
    double compositeDamping; // 80, 10
    bool useFluidInertia; // 88, 88
    SubmergedEnm submerged; // 92, 23
    double fluidMassDensity; // 96, 12
    double crossSectionRadius; // 104, 13
    double lateralMassCoef; // 112, 14
    double axialMassCoef; // 120, 15
    double massOffsetX; // 128, 16
    double massOffsetY; // 136, 17
    BeamShapeEnm beamShape;
    QString profile; // 6.12, 168, 21; 176, 22
    QString material;// 6.12, 184, 23; 192, 24
    clsxp2DArrayDouble table; // 200
    clsxp2DArrayDouble outputPts; // 232
    kseCTransverseShearBeamCOW beamTransverseShear; // 264, 33
    clsxp1DArrayListDouble centroid; // 280
    clsxp1DArrayListDouble shearCenter; // 328
    QString profileEnd;
private:
    clsUid m_ClsUid; // ODB database id

};

typedef omuPrimEnum<kseCBeamSection::IntegrationEnm,1> kseCBeamSectionIntegrationConst;
typedef omuPrimEnum<kseCBeamSection::TemperatureVarEnm,1> kseCBeamSectionTemperatureVarConst;
typedef omuPrimEnum<kseCBeamSection::SubmergedEnm, 1> kseCBeamSectionSubmergedConst;
typedef omuPrimEnum<kseCBeamSection::BeamShapeEnm,1> kseCBeamSectionBeamShapeConst;

// Default methods implementation
inline double
kseCBeamSection::poissonRatioDef()
{
    return 0;
}

inline bool
kseCBeamSection::thermalExpansionDef()
{
    return false;
}

inline bool
kseCBeamSection::temperatureDependencyDef()
{
    return false;
}

inline int
kseCBeamSection::dependenciesDef()
{
    return 0;
}

inline double
kseCBeamSection::densityDef()
{
    return DBL_MAX;
}

inline double
kseCBeamSection::referenceTemperatureDef()
{
    return DBL_MAX;
}

inline kseCBeamSection::TemperatureVarEnm
kseCBeamSection::temperatureVarDef()
{
    return kseCBeamSection::LINEAR;
}

inline double
kseCBeamSection::alphaDampingDef()
{
    return 0;
}

inline double
kseCBeamSection::betaDampingDef()
{
    return 0;
}

inline double
kseCBeamSection::compositeDampingDef()
{
    return 0;
}

inline bool
kseCBeamSection::useFluidInertiaDef()
{
    return false;
}

inline kseCBeamSection::SubmergedEnm
kseCBeamSection::submergedDef()
{
    return kseCBeamSection::FULLY;
}

inline double
kseCBeamSection::fluidMassDensityDef()
{
    return DBL_MAX;
}

inline double
kseCBeamSection::crossSectionRadiusDef()
{
    return DBL_MAX;
}

inline double
kseCBeamSection::lateralMassCoefDef()
{
    return 1;
}

inline double
kseCBeamSection::axialMassCoefDef()
{
    return 0;
}

inline double
kseCBeamSection::massOffsetXDef()
{
    return 0;
}

inline double
kseCBeamSection::massOffsetYDef()
{
    return 0;
}

inline clsxp2DArrayDouble
kseCBeamSection::tableDef()
{
    return clsxp2DArrayDouble(0,0);
}

inline clsxp2DArrayDouble
kseCBeamSection::outputPtsDef()
{
    return clsxp2DArrayDouble(0,0);
}

inline clsxp1DArrayListDouble
kseCBeamSection::centroidDef()
{
    clsxp1DArrayListDouble centroidTemp;
    centroidTemp.Append(0.0);
    centroidTemp.Append(0.0);
    return centroidTemp;
}

inline clsxp1DArrayListDouble
kseCBeamSection::shearCenterDef()
{
    clsxp1DArrayListDouble shearCenterTemp;
    shearCenterTemp.Append(0.0);
    shearCenterTemp.Append(0.0);
    return shearCenterTemp;
}

#endif // kseC_BeamSection_h
