/* -*- mode: c++ -*- */
#ifndef bmgCutKey_h
#define bmgCutKey_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <odpCEnums.h>
#include <odmKey.h>
#include <odmVariable.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <utiCoordCont3D.h>

//
// SECTION: Forward declarations
//
//
// SECTION: Class definition
//


class bmgCutKey : public odmKey
{
public:

    bmgCutKey();
    bmgCutKey(odpCCutTypeEnm type,
        const g3dPoint& origin,
        const g3dVector& axis1,
        const g3dVector& axis2,
        const QString& coord_sys,
        odpCCutAxisEnm normal_axis,
        const odmVariableRef& def_variable,
        float dMagX, float dMagY, float dMagZ,
        odpCCutMotionTypeEnm cut_motion,
        odpCCutAxisEnm rot_axis,
        float rot_angle);//CutPlane or CutCylinder
    bmgCutKey(const odmVariableRef& iso_variable); //CutIso

    ~bmgCutKey();

    int Compare(const odmKey& rhs) const;
    bool IsNull() const;
    odmKey* DeepCopy() const;
    virtual QString DescribeKey(int level, int shift) const;

    const g3dVector& DMag() const { return dMag; }


private:
    bmgCutKey(const bmgCutKey&);
    bmgCutKey& operator=(const bmgCutKey&);
    odpCCutTypeEnm cutType;
    g3dPoint  cutOrigin;
    g3dVector cutAxis1;
    g3dVector cutAxis2;
    QString coordSysName;
    odpCCutAxisEnm normalAxis;
    g3dVector dMag;
    odpCCutMotionTypeEnm cutMotion;
    odpCCutAxisEnm rotationAxis;
    float rotationAngle;
};


class bmgCutKeyRef : public odmKeyRef
{
public:
    bmgCutKeyRef(bmgCutKey* key) :
        odmKeyRef(key) {};

    const bmgCutKey* ConstCutKey() const
    {
        return static_cast<const bmgCutKey*>(ConstKey());
    }

    bmgCutKey* MutableCutKey()
    {
        return static_cast<bmgCutKey*>(MutableKey());
    }
};

#endif  // #ifndef bmgCutKey_h