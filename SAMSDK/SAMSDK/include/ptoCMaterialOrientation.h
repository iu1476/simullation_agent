/* -*- mode: c++ -*- */
#ifndef ptoCMaterialOrientation_h
#define ptoCMaterialOrientation_h

// Includes
// Begin local includes
#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <QString>
#include <dtmCDatumRef.h>
#include <gslPersistentVector.h>
#include <omuPrimEnum.h>
#include <ptoCPartAttribute.h>
#include <rgnCRegion.h>


class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

enum
{
    ptoCDISPLAY_ORIENT_1 = 0x00001,
    ptoCDISPLAY_ORIENT_2 = 0x00002,
    ptoCDISPLAY_ORIENT_3 = 0x00004,
    ptoCDISPLAY_ORIENT_REF_1 = 0x00010,
    ptoCDISPLAY_ORIENT_REF_2 = 0x00020,
    ptoCDISPLAY_ORIENT_REF_3 = 0x00040,
    ptoCDISPLAY_ORIENT_PRIMARY = ptoCDISPLAY_ORIENT_1 | ptoCDISPLAY_ORIENT_2 | ptoCDISPLAY_ORIENT_3,
    ptoCDISPLAY_ORIENT_REFERENCE = ptoCDISPLAY_ORIENT_REF_1 | ptoCDISPLAY_ORIENT_REF_2 | ptoCDISPLAY_ORIENT_REF_3,
    ptoCDISPLAY_ORIENT_ALL = ptoCDISPLAY_ORIENT_PRIMARY | ptoCDISPLAY_ORIENT_REFERENCE
};

class ptoCMaterialOrientation : public ptoCPartAttribute
{
public:
    enum axisEnm { AXIS_1, AXIS_2, AXIS_3 };
    enum stackDirectionEnm { STACK_1, STACK_2, STACK_3, STACK_ORIENTATION };
    enum orientationTypeEnum { GLOBAL, SYSTEM, FIELD, USER, DISCRETE };
    enum additionalRotTypeEnum { ROTATION_NONE, ROTATION_ANGLE, ROTATION_FIELD };
    enum normalDirectionDefinitionEnum { SURFACE, NORMAL_DATUM, NORMAL_VECTOR };
    enum primaryDirectionDefinitionEnum { EDGE, PRIMARY_DATUM, PRIMARY_VECTOR };

    ptoCMaterialOrientation(const QString& oriName, const rgnCRegion&,
        const dtmCDatumRef& csys, axisEnm n, double angle,
        const orientationTypeEnum& oType, stackDirectionEnm stack = STACK_3,
        const QString& fieldName = QString(), const QString& aField = QString(),
        const additionalRotTypeEnum& aRot = ROTATION_NONE);
    // Constructor for Discrete Orientations.............
    ptoCMaterialOrientation(const QString& oriName, const rgnCRegion& rgnRef,
        const normalDirectionDefinitionEnum normalDef, const rgnCRegion& nRegion,
        const dtmCDatumRef& nDatum, const gslVector& nVector, axisEnm nDir, bool nFlip,
        const primaryDirectionDefinitionEnum primaryDef, const rgnCRegion& pRegion,
        const dtmCDatumRef& pDatum, const gslVector& pVector, axisEnm pDir, bool pFlip,
        ptoCMaterialOrientation::axisEnm n, double alpha, stackDirectionEnm stack = STACK_3,
        const QString& aField = QString(), const additionalRotTypeEnum& aRot = ROTATION_NONE);
    ptoCMaterialOrientation();

    //virtual methods
    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();
    virtual void AssertValid() const; // Consistency checking
    void Suppress() { suppressed = true; };
    void Resume() { suppressed = false; };
    virtual bool IsSuppressed() const { return suppressed; }

    QString name; // 24, 3; 32, 4
    QString fieldName; // 40, 5; 48, 6
    QString addlRotField; // 56, 7; 64, 8
    rgnCRegion region; // 72
    rgnCRegion normalAxisRegion; // 192
    rgnCRegion primaryAxisRegion; // 312
    dtmCDatumRef csys; // 432
    dtmCDatumRef normalAxisDatum; // 504
    dtmCDatumRef primaryAxisDatum; // 576
    axisEnm axis; // 648, 162
    axisEnm normalAxisDirection; // 652, 163
    axisEnm primaryAxisDirection; // 656, 164
    double angle; // 664, 83
    stackDirectionEnm stackDirection; // 672, 168
    orientationTypeEnum orientationType; // 676, 169
    additionalRotTypeEnum addlRotType; // 680, 170
    bool suppressed; // 684
    bool flipNormalDirection; // 685
    bool flipPrimaryDirection; // 686
    normalDirectionDefinitionEnum normalAxisDefinition; // 688, 172
    primaryDirectionDefinitionEnum primaryAxisDefinition; // 692, 173
    gslPersistentVector normalAxisVector; // 696, 87
    gslPersistentVector primaryAxisVector; // 744, 93

    // static data members

    static int orientationId;
    static int GetOrientationId();

    static const char* nameCmd();
    static const char* regionCmd();
    static const char* csysCmd();
    static const char* axisCmd();
    static const char* angleCmd();
    static const char* containerCmd();
    static const char* constructorCmd();
    static const char* setValuesCmd();
    static const char* fieldNameCmd();
    static const char* orientationTypeCmd();
    static const char* addlRotFieldCmd();
    static const char* addlRotTypeCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();
    static const char* normalAxisRegionCmd();
    static const char* normalAxisDatumCmd();
    static const char* normalAxisDirectionCmd();
    static const char* flipNormalDirectionCmd();
    static const char* normalAxisDefinitionCmd();
    static const char* normalAxisVectorCmd();
    static const char* primaryAxisRegionCmd();
    static const char* primaryAxisDatumCmd();
    static const char* primaryAxisDirectionCmd();
    static const char* flipPrimaryDirectionCmd();
    static const char* primaryAxisDefinitionCmd();
    static const char* primaryAxisVectorCmd();

    static inline axisEnm axisDef();
    static inline double  angleDef();
    static const char* stackDirectionCmd();
    static inline stackDirectionEnm stackDirectionDef();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    static void* Ctor(clsReadVisitor& rv);
    ptoCMaterialOrientation(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

CLSTYPEADAPTER_DECL(ptoCMaterialOrientation, ptoCMaterialOrientationAdapter);

inline ptoCMaterialOrientation::axisEnm ptoCMaterialOrientation::axisDef() { return ptoCMaterialOrientation::AXIS_1; }

inline double ptoCMaterialOrientation::angleDef() { return 0.0; }

inline ptoCMaterialOrientation::stackDirectionEnm ptoCMaterialOrientation::stackDirectionDef() 
{
    return ptoCMaterialOrientation::STACK_3;
}

typedef omuPrimEnum<ptoCMaterialOrientation::axisEnm, 1> ptoCMatOriAxisConst;
typedef omuPrimEnum<ptoCMaterialOrientation::stackDirectionEnm, 1> ptoCStackDirectionConst;
typedef omuPrimEnum<ptoCMaterialOrientation::orientationTypeEnum, 1> ptoCOrientationTypeConst;
typedef omuPrimEnum<ptoCMaterialOrientation::additionalRotTypeEnum, 1> ptoCAdditionalRotTypeConst;
typedef omuPrimEnum<ptoCMaterialOrientation::normalDirectionDefinitionEnum, 1> ptoCNormalDirectionDefinitionConst;
typedef omuPrimEnum<ptoCMaterialOrientation::primaryDirectionDefinitionEnum, 1> ptoCPrimaryDirectionDefinitionConst;

#endif /* ptoCMaterialOrientation_h */