#ifndef kseCLayer_h
#define kseCLayer_h
///////////////////////////////////////////////////////////////////////////////
// kseCLayer
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <dtmCDatumRef.h>
#include <QString>
#include <omuPrimEnum.h>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>
//#include <const char*.h>


class kseCLayer 
{
public:
    kseCLayer();
    // Enumerations
    enum AxisEnm {
        AXIS_1,
        AXIS_2,
        AXIS_3
    };
    enum AdditionalRotationTypeEnm {
        ROTATION_NONE,
        ROTATION_ANGLE,
        ROTATION_FIELD
    };
    enum ThicknessTypeEnum { THICKNESS_MAGNITUDE, THICKNESS_DISCRETE_FIELD };
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline double orientAngleDef();
    static inline int numIntPtsDef();
    static inline AxisEnm axisDef();
    static inline double angleDef();
    static inline AdditionalRotationTypeEnm additionalRotationTypeDef();
    static inline QString plyNameDef();
    static inline dtmCDatumRef orientationDef();
    static inline QString additionalRotationFieldDef();
    // command string methods
    static const char* thicknessCmd();
    static const char* orientAngleCmd();
    static const char* numIntPtsCmd();
    static const char* axisCmd();
    static const char* angleCmd();
    static const char* additionalRotationTypeCmd();
    static const char* materialCmd();
    static const char* plyNameCmd();
    static const char* orientationCmd();
    static const char* additionalRotationFieldCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* thicknessTypeCmd();
    static const char* thicknessFieldCmd();

    virtual kseCLayer* Copy() const;


    // ODB database interface
    kseCLayer(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double thickness;
    QString orientAngleString;
    double orientAngleDouble;
    int numIntPts;
    AxisEnm axis;
    double angle;
    AdditionalRotationTypeEnm additionalRotationType;
    ThicknessTypeEnum thicknessType;
    QString material;
    QString plyName;
    dtmCDatumRef orientation;
    QString additionalRotationField, thicknessField;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCLayer, cowVirtual);

typedef omuPrimEnum<kseCLayer::AxisEnm,1> kseCLayerAxisConst;
typedef omuPrimEnum<kseCLayer::AdditionalRotationTypeEnm,1> kseCLayerAdditionalRotationTypeConst;
typedef omuPrimEnum<kseCLayer::ThicknessTypeEnum,1> kseCLayerThicknessTypeConst;

// Default methods implementation
inline double
kseCLayer::orientAngleDef()
{
    return 0.0;
}

inline int
kseCLayer::numIntPtsDef()
{
    return 3;
}

inline kseCLayer::AxisEnm
kseCLayer::axisDef()
{
    return kseCLayer::AXIS_3;
}

inline double
kseCLayer::angleDef()
{
    return 0.0;
}

inline kseCLayer::AdditionalRotationTypeEnm
kseCLayer::additionalRotationTypeDef()
{
    return kseCLayer::ROTATION_NONE;
}

inline QString
kseCLayer::plyNameDef()
{
    return """";
}

inline dtmCDatumRef
kseCLayer::orientationDef()
{
    return dtmCDatumRef();
}

inline QString
kseCLayer::additionalRotationFieldDef()
{
    return """";
}

#endif // kseCLayer_h
