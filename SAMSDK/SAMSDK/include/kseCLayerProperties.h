#ifndef kseCLayerProperties_h
#define kseCLayerProperties_h
///////////////////////////////////////////////////////////////////////////////
// kseCLayerProperties
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <QString>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class kseCLayerProperties
{
public:
    kseCLayerProperties();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline double barSpacingDef();
    static inline double layerPositionDef();
    static inline double spacingAngleDef();
    static inline double extensionRatioDef();
    static inline double radiusDef();
    // command string methods
    static const char* barAreaCmd();
    static const char* orientationAngleCmd();
    static const char* barSpacingCmd();
    static const char* layerPositionCmd();
    static const char* spacingAngleCmd();
    static const char* extensionRatioCmd();
    static const char* radiusCmd();
    static const char* layerNameCmd();
    static const char* materialCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCLayerProperties* Copy() const;


    // ODB database interface
    kseCLayerProperties(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double barArea;
    QString orientationAngleString;
    double orientationAngleDouble;
    double barSpacing;
    double layerPosition;
    double spacingAngle;
    double extensionRatio;
    double radius;
    QString layerName;
    QString material;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCLayerProperties, cowVirtual);

// Default methods implementation
inline double kseCLayerProperties::barSpacingDef()
{
    return 0;
}

inline double kseCLayerProperties::layerPositionDef()
{
    return 0;
}

inline double kseCLayerProperties::spacingAngleDef()
{
    return 0;
}

inline double kseCLayerProperties::extensionRatioDef()
{
    return 0;
}

inline double kseCLayerProperties::radiusDef()
{
    return 0;
}

#endif // kseCLayerProperties_h
