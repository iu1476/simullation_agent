/* -*- mode: c++ -*- */
#ifndef ptoCConnectorOrientation_h
#define ptoCConnectorOrientation_h

// Begin local includes
#include <ptoCMaterialOrientation.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class ptoCConnectorOrientation : public ptoCPartAttribute
{
public:
    ptoCConnectorOrientation(
        const QString& name,
        const rgnCRegion& region,
        const dtmCDatumRef& csystems,
        ptoCMaterialOrientation::axisEnm axis,
        double angle,
        bool projection,
        bool orient2sameAs1);
    ptoCConnectorOrientation(
        const QString& name,
        const rgnCRegion& region,
        const dtmCDatumRef& csys1,
        ptoCMaterialOrientation::axisEnm axis1,
        double angle1,
        bool projection1,
        const dtmCDatumRef& csys2,
        ptoCMaterialOrientation::axisEnm axis2,
        double angle2,
        bool projection2);

    ptoCConnectorOrientation();

    //virtual methods
    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();
    void Suppress(const QString& stamp);
    void Resume() { suppress = false; }
    virtual bool IsSuppressed() const { return suppress; }
    QString SuppressionStamp() const { return suppressionStamp; }
    void SetSuppressionStamp(const QString& stamp)
    {
        suppressionStamp = stamp;
    }

    const QString& ConstGetName() const { return m_name; }

    dtmCDatumRef& GetCsys1() { return m_csys1; }
    dtmCDatumRef& GetCsys2() { return m_csys2; }
    const dtmCDatumRef& ConstGetCsys1() const { return m_csys1; }
    const dtmCDatumRef& ConstGetCsys2() const { return m_csys2; }

    ptoCMaterialOrientation::axisEnm& GetAxis1() { return m_axis1; }
    ptoCMaterialOrientation::axisEnm& GetAxis2() { return m_axis2; }
    ptoCMaterialOrientation::axisEnm ConstGetAxis1() const { return m_axis1; }
    ptoCMaterialOrientation::axisEnm ConstGetAxis2() const { return m_axis2; }

    double& GetAngle1() { return m_angle1; }
    double& GetAngle2() { return m_angle2; }
    double ConstGetAngle1() const { return m_angle1; }
    double ConstGetAngle2() const { return m_angle2; }

    bool& GetProjection1() { return m_projection1; }
    bool& GetProjection2() { return m_projection2; }
    bool ConstGetProjection1() const { return m_projection1; }
    bool ConstGetProjection2() const { return m_projection2; }

    bool& GetOrient2sameAs1() { return m_orient2sameAs1; }
    bool ConstGetOrient2sameAs1() const { return m_orient2sameAs1; }

    // static data members

    static const char* nameCmd();
    static const char* regionCmd();
    static const char* csys1Cmd();
    static const char* csys2Cmd();
    static const char* axis1Cmd();
    static const char* axis2Cmd();
    static const char* angle1Cmd();
    static const char* angle2Cmd();
    static const char* projection1Cmd();
    static const char* projection2Cmd();
    static const char* orient2sameAs1Cmd();
    static const char* suppressedCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    ptoCConnectorOrientation(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:

    QString m_name; // 24, 3; 32, 4
    rgnCRegion m_region; // 40
    bool suppress; // 160

    dtmCDatumRef m_csys1; // 168
    ptoCMaterialOrientation::axisEnm m_axis1; // 240, 60

    double m_angle1; // 248, 31
    bool m_projection1; // 256
    bool m_orient2sameAs1; // 257

    dtmCDatumRef m_csys2; // 264
    ptoCMaterialOrientation::axisEnm m_axis2; // 336, 84
    double m_angle2; // 344, 43
    bool m_projection2; // 352

    QString suppressionStamp; // 360, 45; 368, 46 

    clsUid m_ClsUid; // 376
};

#endif /* ptoCConnectorOrientation_h */