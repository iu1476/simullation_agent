/* -*- mode: c++ -*- */
#ifndef smgCutPlane_h
#define smgCutPlane_h

//
// Begin local includes
//
#include <QString>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <smgCut.h>
#include <sesCEnums.h>
//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//
class smgCutPlane : public smgCut
{
public:

    smgCutPlane(g3dPoint o, g3dVector n, g3dVector a);
    smgCutPlane(const QString& name, sesCCutAxisEnm axis);
    smgCutPlane(const smgCutPlane* cut);
    smgCutPlane();

    virtual ~smgCutPlane();
    virtual smgCut* Copy() const;
    virtual bool operator==(const smgCut&);

    g3dPoint Origin() const { return origin; }
    g3dVector Normal() const { return normal; }
    g3dVector Axis2() const { return axis2; }
    void SetOrigin(g3dPoint o) { origin = o; }
    void SetNormal(g3dVector n) { normal = n; }
    void SetAxis2(g3dVector a) { axis2 = a; }

    sesCCutMotionTypeEnm MotionType() const { return motionType; }
    void SetMotionType(sesCCutMotionTypeEnm motion) { motionType = motion; }
    sesCCutAxisEnm RotationAxis() const { return rotationAxis; }
    void SetRotationAxis(sesCCutAxisEnm axis) { rotationAxis = axis; }
    float Angle() const { return angle; }
    void SetAngle(float ang) { angle = ang; }

protected:
    g3dPoint origin; // 24, 6;
    g3dVector normal; // 40, 10;
    g3dVector axis2; // 52, 13

    sesCCutMotionTypeEnm motionType; // 64, 16
    sesCCutAxisEnm rotationAxis; // 68, 17
    float angle; // 72, 18

};

#endif  // #ifndef smgCutPLANE_H