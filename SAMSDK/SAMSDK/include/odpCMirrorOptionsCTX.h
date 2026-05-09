/* -*- mode: c++ -*- */
#ifndef odpCMirrorOptionsCTX_h
#define odpCMirrorOptionsCTX_h


// Begin local includes
#include <odpCEnums.h>
#include <QString>

// Class definition

class odpCMirrorOptionsCTX
{
public:
    odpCMirrorOptionsCTX();

    odpCMirrorOptionsCTX(const odpCMirrorOptionsCTX&);
    ~odpCMirrorOptionsCTX();

    // Operators
    const odpCMirrorOptionsCTX& operator=(const odpCMirrorOptionsCTX&);
    bool operator==(const odpCMirrorOptionsCTX&) const;
    bool operator!=(const odpCMirrorOptionsCTX&) const;

    // Set
    void SetImageRepeatMode(odpCImageRepeatModeEnm val)
    {
        m_imageRepeatMode = val;
    }
    void SetMirrorCsysName(odpCCsysTypeEnm typ, const QString& val = "")
    {
        m_mirrorCsysType = typ;
        m_mirrorCsysName.clear();
        m_mirrorCsysName.append(val);
    }
    void SetMirrorAtCsysXYPlane(bool val)
    {
        m_mirrorAtCsysXYPlane = val;
    }
    void SetMirrorAtCsysXZPlane(bool val)
    {
        m_mirrorAtCsysXZPlane = val;
    }
    void SetMirrorAtCsysYZPlane(bool val)
    {
        m_mirrorAtCsysYZPlane = val;
    }
    void SetMirrorDisplayBody(bool val)
    {
        m_mirrorDisplayBody = val;
    }
    void SetUnitCellCsysName(odpCCsysTypeEnm typ, const QString& val = "")
    {
        m_unitCellCsysType = typ;
        m_unitCellCsysName.clear();
        m_unitCellCsysName.append(val);
    }
    void SetUnitCellCircCsysName(const QString& val)
    {
        m_unitCellCircCsysName.clear(); m_unitCellCircCsysName.append(val);
    }
    void SetUnitCellNumX(int val)
    {
        m_unitCellNumX = val;
    }
    void SetUnitCellNumY(int val)
    {
        m_unitCellNumY = val;
    }
    void SetUnitCellNumZ(int val)
    {
        m_unitCellNumZ = val;
    }
    void SetUnitCellDeltaX(float val)
    {
        m_unitCellDeltaX = val;
    }
    void SetUnitCellDeltaY(float val)
    {
        m_unitCellDeltaY = val;
    }
    void SetUnitCellDeltaZ(float val)
    {
        m_unitCellDeltaZ = val;
    }
    void SetUnitCellAxis(odpCAxisEnm val)
    {
        m_unitCellAxis = val;
    }
    void SetUnitCellAngle(float val)
    {
        m_unitCellAngle = val;
    }
    void SetUnitCellNumTheta(int val)
    {
        m_unitCellNumTheta = val;
    }

    // Get
    odpCImageRepeatModeEnm ImageRepeatMode() const { return m_imageRepeatMode; }
    bool HasGhostImages() const
    {
        return (m_mirrorAtCsysXYPlane || m_mirrorAtCsysXZPlane || m_mirrorAtCsysYZPlane ||
            m_unitCellNumX > 1 || m_unitCellNumY > 1 || m_unitCellNumZ > 1 ||
            m_unitCellNumTheta > 1);
    }

    const QString& MirrorCsysName() const { return m_mirrorCsysName; }
    odpCCsysTypeEnm MirrorCsysType() const { return m_mirrorCsysType; }
    bool MirrorAtCsysXYPlane() const { return m_mirrorAtCsysXYPlane; }
    bool MirrorAtCsysXZPlane() const { return m_mirrorAtCsysXZPlane; }
    bool MirrorAtCsysYZPlane() const { return m_mirrorAtCsysYZPlane; }
    bool MirrorDisplayBody() const { return m_mirrorDisplayBody; }

    const QString& UnitCellCsysName() const { return m_unitCellCsysName; }
    const QString& UnitCellCircCsysName() const { return m_unitCellCircCsysName; }

    odpCCsysTypeEnm UnitCellCsysType() const { return m_unitCellCsysType; }
    int UnitCellNumX() const { return m_unitCellNumX; }
    int UnitCellNumY() const { return m_unitCellNumY; }
    int UnitCellNumZ() const { return m_unitCellNumZ; }

    float UnitCellDeltaX() const { return m_unitCellDeltaX; }
    float UnitCellDeltaY() const { return m_unitCellDeltaY; }
    float UnitCellDeltaZ() const { return m_unitCellDeltaZ; }

    odpCAxisEnm UnitCellAxis() const { return m_unitCellAxis; }
    float UnitCellAngle() const { return m_unitCellAngle; }
    int UnitCellNumTheta() const { return m_unitCellNumTheta; }

private:
    odpCImageRepeatModeEnm m_imageRepeatMode;

    QString m_mirrorCsysName;
    odpCCsysTypeEnm m_mirrorCsysType;
    bool m_mirrorAtCsysXYPlane;
    bool m_mirrorAtCsysXZPlane;
    bool m_mirrorAtCsysYZPlane;
    bool m_mirrorDisplayBody;

    QString m_unitCellCsysName;
    QString m_unitCellCircCsysName;

    odpCCsysTypeEnm m_unitCellCsysType;
    int m_unitCellNumX;
    int m_unitCellNumY;
    int m_unitCellNumZ;

    float m_unitCellDeltaX;
    float m_unitCellDeltaY;
    float m_unitCellDeltaZ;

    odpCAxisEnm m_unitCellAxis;
    float m_unitCellAngle;
    int m_unitCellNumTheta;
};

#endif /* odpCMirrorOptionsCTX_h */