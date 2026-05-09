#ifndef oglPipeline_h
#define oglPipeline_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <g3dCamera.h>
#include <g3dPoint.h>
#include <g3dXForm.h>
#include <oglTarget.h>

//
// Forward declarations
//

class g3dRay;
class g3dVector;

struct oglFPlanes
{
    float afSide[6][4];
};

//
// Class definition
//


class oglPipeline
{
public:

    oglPipeline();
    ~oglPipeline();

    // Clip to screen mode Mode
    void SetTarget(const oglTarget& target);

    // Set Pipeline
    void SetModelXForm(const g3dXForm&, int nFlag = 1);
    void SetCamera(const g3dCamera&);

    // Get Transforms
    const g3dXForm& GetVOM() const { return vom; }
    const g3dXForm& GetModelToEye() const { return modelToEye; }
    const g3dXForm& GetModelToEyeVec() const { return modelToEyeVec; }
    const g3dXForm& GetModelToClip() const { return modelToClip; }
    const g3dXForm& GetEyeToClip() const { return eyeToClip; }
    const g3dXForm& GetClipToScreen() const { return cts; }

    // Query
    const g3dPoint& GetViewportPos(const g3dPoint&) const;
    const g3dPoint& GetWorldPos(const g3dPoint&) const;
    const g3dRay& GetWCRay(g3dPoint) const;
    const g3dCamera& GetCamera() const { return cam; }
    const g3dXForm& GetModelXForm(int nFlag = 1) const { return (1 == nFlag) ? mxform : stackedmxform; }

    // These accepts a model coordinate and radius (i.e. a sphere in model space)
    bool InViewport(float fX, float fY, float fZ, float fRadius, int nClipPlanes);
    bool InRange(float fX, float fY, float fZ, float fRadius, int nClipPlanes);

    void SetRange(float x, float y, float deltax, float deltay, int vpWidth, int vpHeight);

    int LineCrossPlane(g3dPoint&, g3dPoint&, int nPlane);
    bool ClipToPlane(int& nVert, g3dPoint* points, bool* bCPs, int nPlane = -1);
    // Clip plane specified by model unit vector and value.  Up to 6 planes can be
    // active so the 0 <= nPlane <= 5. WARNING: Must be enabled separately!
    bool ClipPlane(int nPlane, const g3dVector& v, float fVal);
    // Enable the specified clip plane. Pass -1 (default) to enable all declared clip planes.
    bool EnableClipPlane(int nPlane = -1);
    // Disable the specified clip plane. Pass -1 (default) to disable all declared clip planes.
    bool DisableClipPlane(int nPlane = -1);
    // Disable and remove the specified clip plane. Pass -1 (default) to affect all clip planes.
    bool EndClipPlane(int nPlane = -1);

    // Assumes coordinate is in world space (same as clip planes)
    bool InsideClipPlane(float fX, float fY, float fZ, float fRadius, int nClipPlane);
    // Assumes point needs to be transformed by model transform.
    bool InsideClipPlane(const g3dPoint& point, float fRadius, int nClipPlane);

private:

    void SetVOM(const g3dXForm&);
    void SetPM(const g3dXForm&);
    void SetClipToScreen(const g3dXForm&);


    oglTarget	m_oglTarget; // 0, 0

    g3dCamera     cam; // 484

    // "primitive" transforms of the pipeline
    g3dXForm      mxform;	    // 704, 176 Model transform
    g3dXForm      lxform;	    // 768, 192 Layer transform
    g3dXForm      stackedmxform;   // 832, 208 lxform * mxform
    g3dXForm      xform;    // 896
    g3dXForm      vom; // 960
    g3dXForm      pm; // 1024, 
    g3dXForm      cts; // 1088

    // "derived" transforms of the pipeline. These are used
    // to transform coordinates and vectors.
    g3dXForm      modelToEye; // 1152
    g3dXForm      modelToEyeVec; // 1216
    g3dXForm      modelToClip; // 1280
    g3dXForm      eyeToClip; // 1344
    g3dXForm      m_xRange; // 1408

    g3dXForm      vpToEye; // 1472, 368
    g3dXForm      vomInv; // 1536

    // Temp storage
    g3dPoint* m_pPoint; // 1600, 200
    g3dRay* ray; // 1608, 201

    // Frustum test
    bool m_bNeedFrustumPlanes; // 1616
    oglFPlanes m_FrustumPlanes; // 1620, 405; 
    bool m_bNeedRangePlanes; // 1716, 
    oglFPlanes m_RangePlanes; // 1720, 430
    bool m_bXFormNeedInvert; // 1816, todo, check name
    // Clip plane test
    int m_nDefinedClipPlanes; // 1820, 455
    int m_nActiveClipPlanes; // 1824, 456
    float m_afClipPlanes[6][4]; // 1828, 457

    //////////////////
    // Hidden
    oglPipeline(const oglPipeline&);
    oglPipeline& operator=(const oglPipeline&);
    int operator==(const oglPipeline&) const;
    int operator!=(const oglPipeline&) const;
};

#endif  // #ifdef oglPipeline_h