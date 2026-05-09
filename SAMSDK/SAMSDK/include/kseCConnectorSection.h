#ifndef kseCConnectorSection_h
#define kseCConnectorSection_h
///////////////////////////////////////////////////////////////////////////////
// kseCConnectorSection
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kbeCConnectorBehaviorOption.h>
#include <kseCSection.h>
#include <kbeCBehaviorOptionList.h>
#include <cowListInt.h>
#include <omuPrimEnum.h>
#include <clsUid.h>


class kseCConnectorSection : public kseCSection
{
public:
    kseCConnectorSection();
    // Enumerations
    enum AssembledTypeEnm {
        NONE,
        BEAM,
        BUSHING,
        CVJOINT,
        CYLINDRICAL,
        HINGE,
        PLANAR,
        RETRACTOR,
        SLIPRING,
        TRANSLATOR,
        UJOINT,
        WELD
    };
    enum RotationalTypeEnm {
        NONE_1,
        ALIGN_1,
        CARDAN_1,
        CONSTANT_VELOCITY_1,
        EULER_1,
        FLEXION_TORSION_1,
        FLOW_CONVERTER_1,
        PROJECTION_FLEXION_TORSION_1,
        REVOLUTE_1,
        ROTATION_1,
        ROTATION_ACCELEROMETER_1,
        UNIVERSAL_1
    };
    enum TranslationalTypeEnm {
        NONE_2,
        ACCELEROMETER_2,
        AXIAL_2,
        CARTESIAN_2,
        JOIN_2,
        LINK_2,
        PROJECTION_CARTESIAN_2,
        RADIAL_THRUST_2,
        SLIDE_PLANE_2,
        SLOT_2
    };
    enum IntegrationEnm {
        UNSPECIFIED,
        IMPLICIT,
        EXPLICIT
    };
    enum ExtrapolationEnm {
        CONSTANT,
        LINEAR
    };
    // Methods
    virtual void AssertValid() const;
    int GetOrientation1Requirement() const;
    int GetOrientation2Requirement() const;
    QString GetConnectionTypeAsString() const;
    bool operator==(const kseCConnectorSection& ) const;
    bool operator!=(const kseCConnectorSection& ) const;
    static QString CheckValidComponents(const cowListInt&, cowListInt&);
    void CheckCormsInConnectorBehaviorOption(const kbeCConnectorBehaviorOption&) const;
    bool CheckCormsInDerivedComponents(const kbeCConnectorBehaviorOption&) const;
    cowListInt GetApplicableComponents() const;
    cowListInt GetConstrainedComponents() const;
    bool IsValidFor2D() const;

    // Default methods
    static inline AssembledTypeEnm assembledTypeDef();
    static inline RotationalTypeEnm rotationalTypeDef();
    static inline TranslationalTypeEnm translationalTypeDef();
    static inline IntegrationEnm integrationDef();
    static inline double u1ReferenceLengthDef();
    static inline double u2ReferenceLengthDef();
    static inline double u3ReferenceLengthDef();
    static inline double ur1ReferenceAngleDef();
    static inline double ur2ReferenceAngleDef();
    static inline double ur3ReferenceAngleDef();
    static inline double massPerLengthDef();
    static inline double contactAngleDef();
    static inline double materialFlowFactorDef();
    static inline bool regularizeDef();
    static inline bool defaultToleranceDef();
    static inline double regularizationDef();
    static inline ExtrapolationEnm extrapolationDef();
    // command string methods
    static const char* assembledTypeCmd();
    static const char* rotationalTypeCmd();
    static const char* translationalTypeCmd();
    static const char* integrationCmd();
    static const char* u1ReferenceLengthCmd();
    static const char* u2ReferenceLengthCmd();
    static const char* u3ReferenceLengthCmd();
    static const char* ur1ReferenceAngleCmd();
    static const char* ur2ReferenceAngleCmd();
    static const char* ur3ReferenceAngleCmd();
    static const char* massPerLengthCmd();
    static const char* contactAngleCmd();
    static const char* materialFlowFactorCmd();
    static const char* regularizeCmd();
    static const char* defaultToleranceCmd();
    static const char* regularizationCmd();
    static const char* extrapolationCmd();
    static const char* behaviorOptionsCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCSection* Copy() const;


    // ODB database interface
    kseCConnectorSection(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    AssembledTypeEnm assembledType; // 16, 4
    RotationalTypeEnm rotationalType; // 20, 5
    TranslationalTypeEnm translationalType; // 24, 6
    IntegrationEnm integration; // 28, 7
    double u1ReferenceLength;
    double u2ReferenceLength;
    double u3ReferenceLength;
    double ur1ReferenceAngle;
    double ur2ReferenceAngle;
    double ur3ReferenceAngle;
    double massPerLength;
    double contactAngle;
    double materialFlowFactor;
    bool regularize;
    bool defaultTolerance;
    double regularization;
    ExtrapolationEnm extrapolation;
    kbeCConnectorBehaviorOptionList behaviorOptions;

private:
    clsUid m_ClsUid; // ODB database id

};

typedef omuPrimEnum<kseCConnectorSection::AssembledTypeEnm,1> kseCConnectorSectionAssembledTypeConst;
typedef omuPrimEnum<kseCConnectorSection::RotationalTypeEnm,1> kseCConnectorSectionRotationalTypeConst;
typedef omuPrimEnum<kseCConnectorSection::TranslationalTypeEnm,1> kseCConnectorSectionTranslationalTypeConst;
typedef omuPrimEnum<kseCConnectorSection::IntegrationEnm,1> kseCConnectorSectionIntegrationConst;
typedef omuPrimEnum<kseCConnectorSection::ExtrapolationEnm,1> kseCConnectorSectionExtrapolationConst;

// Default methods implementation
inline kseCConnectorSection::AssembledTypeEnm
kseCConnectorSection::assembledTypeDef()
{
    return kseCConnectorSection::NONE;
}

inline kseCConnectorSection::RotationalTypeEnm
kseCConnectorSection::rotationalTypeDef()
{
    return kseCConnectorSection::NONE_1;
}

inline kseCConnectorSection::TranslationalTypeEnm
kseCConnectorSection::translationalTypeDef()
{
    return kseCConnectorSection::NONE_2;
}

inline kseCConnectorSection::IntegrationEnm
kseCConnectorSection::integrationDef()
{
    return kseCConnectorSection::UNSPECIFIED;
}

inline double
kseCConnectorSection::u1ReferenceLengthDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::u2ReferenceLengthDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::u3ReferenceLengthDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::ur1ReferenceAngleDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::ur2ReferenceAngleDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::ur3ReferenceAngleDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::massPerLengthDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::contactAngleDef()
{
    return DBL_MAX;
}

inline double
kseCConnectorSection::materialFlowFactorDef()
{
    return 1.0;
}

inline bool
kseCConnectorSection::regularizeDef()
{
    return true;
}

inline bool
kseCConnectorSection::defaultToleranceDef()
{
    return true;
}

inline double
kseCConnectorSection::regularizationDef()
{
    return 0.03;
}

inline kseCConnectorSection::ExtrapolationEnm
kseCConnectorSection::extrapolationDef()
{
    return kseCConnectorSection::CONSTANT;
}

#endif // kseCConnectorSection_h
