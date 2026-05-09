/* -*- mode: c++ -*- */
#ifndef gruProfileData_h
#define gruProfileData_h
//
// Includes
//

// Begin local includes

#include <cowCOW.h>
#include <cowListFloat.h>
#include <g3dPoint.h>
#include <g3dTypes.h>
//
// Forward declarations
//
class g3dVector;
class g3dXForm;
class gdrRenderer;

//
// Class definition
//

class gruProfileData
{
public:
    gruProfileData();
    virtual ~gruProfileData();

    virtual gruProfileData* Copy() const = 0;

    virtual int NumLineSegments() const;

    bool IsSupportedForBeamStress() const;
    virtual float StressComponentOnSide(int, float*, int);
    virtual float StressComponentOnCap(int, float*, int);
    virtual void StressComponentMinMax(int, float*, float&, float&, bool&, bool&);

    virtual int ConvertCapIndexFromStartToEnd(int idx) const;
    int CapPointsSize() const;

    virtual int NumLoops() const;
    virtual int PointsPerLoop(int loopIdx) const;
    virtual int MaxPointsPerLoop() const;

    virtual void BeamCapData(int capIdx,
        const g3dPoint& p,
        const g3dVector& v1,
        const g3dVector& v2,
        const g3dVector& v3,
        float* vertices,
        float* normals,
        g3dPrimitiveEnum& type) const;

    virtual void BeamSegmentData(int loopIdx,
        const g3dPoint& p1,
        const g3dPoint& p2,
        const g3dVector& v1,
        const g3dVector& v2,
        const g3dVector& v3,
        float* verts,
        float* norms) const;
    void SetBeamScaleFactor(float val) { m_fScale = val; }

    virtual void Draw(gdrRenderer& renderer);

    void GetBoundingBox(g3dPoint& ll, g3dPoint& ur);


protected:

    cowListFloat x; // 8
    cowListFloat y; // 40
    g3dListVector normals; // 72
    float m_fScale; // 120, 30

    g3dListPoint capPoints0; // 128
    g3dListPoint capPoints1; // 160
    g3dPrimitiveEnum capType; // 192, 48

    g3dPoint m_bboxLL; // 196, 49
    g3dPoint m_bboxUR; // 212, 53

    void MirrorCapPoints();
    void GetTransform(const g3dPoint& o,
        const g3dVector& v1,
        const g3dVector& v2,
        const g3dVector& v3,
        g3dXForm& xf) const;

    bool m_bSymmetric; // 228
};

COWCOW2_DECL(gruProfileData, cowVirtual);

#endif  // #ifdef gruProfileData_h