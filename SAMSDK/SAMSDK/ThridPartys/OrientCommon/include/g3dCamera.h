///////////////////////////////////////////////////////////////////////////////
//
// g3dCamera.h
//
// Objects of this class are "cameras" in the sense that they have all the 
// necessary attributes to describe a view of a scene to a graphics 
// renderer.
//
// If the m_bLayerXForm flag is set, this class is just a container for
// a 4x4 used place a layer into a composite display.  The 4x4 is stored
// in the m_sVOM.  An attempt is made to maintain the current 'scale' (zoom)
// in m_sPM to support canned-view rotations without losing scale.
//

#ifndef g3dCamera_h
#define g3dCamera_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// SECTION: Includes
//

// begin local includes

#include <g3dTypes.h>
#include <g3dXForm.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dSphere.h>
#include <g3dUtils.h>

// Tolerances

#define G3D_CAMERA_EPSILON  (1e-5f)	// Limit defined in OpenGL Spec.

// Minimum value for the near plane
#define G3D_NEAR_PLANE_MIN  G3D_CAMERA_EPSILON

//
// SECTION: Forward declaration
//

class g3dBoundingVolume;

//
// SECTION: Class definition
//

class g3dCamera
{
public:

    // Local enums
    enum ProjectionEnum { Parallel = g3d_Parallel, Perspective = g3d_Perspective };

    static float GetNearPlane_MinValue() { return G3D_NEAR_PLANE_MIN; }
    // Minimum value for the near plane (slightly over G3D_CAMERA_EPSILON)		

    g3dCamera();
    g3dCamera(const g3dCamera&);

    g3dCamera& operator=(const g3dCamera&);
    int operator==(const g3dCamera&) const;
    int operator!=(const g3dCamera&) const;

    // The View Orientation Matrix (VOM) and the Projection Matrix (PM)
    const g3dXForm& GetVOM() const;
    const g3dXForm& GetPM() const;

    ////////////////
    // External camera attributes
    g3dCamera& SetLocation(const g3dPoint& pos,
        const g3dPoint& target,
        const g3dVector& up);

    ////////////////
    // Internal camera attributes
    g3dCamera& SetNearFar(float nearV, float farV);
    g3dCamera& SetWindow(float width, float height);
    bool SetProjection(ProjectionEnum);	// Returns true if this is a change
    bool SetProjection(g3dProjectionEnum = g3d_Perspective);	// Returns true if this is a change
    g3dCamera& SetViewOffset(float x, float y);
    g3dCamera& SetMovieMode(bool bMovieMode);
    g3dCamera& SetFarPlaneLock(bool bLockFarPlane);

    ////////////////
    // More Access
    const g3dPoint& GetPosition()    const;
    const g3dPoint& GetTarget()      const;
    const g3dVector& GetUpVector()    const;

    g3dProjectionEnum GetProjection() const;
    bool  GetMovieMode()    const;
    bool  GetFarPlaneLock() const;
    float GetNear()	    const;
    float GetFar()	    const;
    float GetWidth()	    const;
    float GetHeight()	    const;
    float GetViewOffsetX()  const;
    float GetViewOffsetY()  const;
    float GetFieldOfView()  const;  // Returns answer in degrees, not radians
    bool  IsVPCamera()    const;

    g3dVector GetViewDirection() const;
    float      GetViewDistance()  const;

	void SetPosition(g3dPoint position) { m_sEyePos = position; }

    ////////////////
    // Utilities

    // The bAsMovie parameter is only honored for cameras where m_bMovieMode is true.
    // When this is the case and bAsMovie is true, Pan for a perspective camera will
    // operate like Pan for a parallel camera.  Rotate will lock the camera position
    // instead of the target position (so about_a_point is not available).  Zoom will
    // move the camera and target positions along the view vector.

    g3dCamera& Zoom(float fPercent, bool bAsMovie);
    // Magnify by percentage between -99 and 99
    // not including -0.01 to 0.01
    g3dCamera& ZoomTo(float xPos, float yPos, // Location for center of zoom (in near-plan units)
        float fPercent,	    // How much of current view to keep/lose.
        bool bRecenter,     // Shift position toward center of viewport
                    // when magnifying.  No effect when zooming out.
        bool bAsMovie);
    // Magnify zoom using alternate center location
    // passed in as eye coords on view plane
    g3dCamera& Zoom(float xmin, float ymin, float xmax, float ymax, bool bAsMovie);
    // "2-point" zoom from eye coords on view plane

    g3dCamera& Rotate(const g3dVector& v0, const g3dVector& v1, bool bAsMovie);
    g3dCamera& Rotate(const g3dVector& v0, const g3dVector& v1, const g3dPoint& center);
    g3dCamera& Rotate(float fTheta,			// In degrees
        const g3dVector& axisOrig,	// If degrees < 360 then camera space else model space
        bool bAsMovie);		//                  
    g3dCamera& Rotate(float fTheta,			// In degrees
        const g3dVector& axisOrig,	// Model space
        const g3dPoint& center);	// Model space

    g3dCamera& Pan(float dx, float dy, float dz = 0, bool bAsMovie = false);

    g3dCamera& Fit(const g3dSphere& sceneExtent);
    g3dCamera& Fit(const g3dPoint& LL, const g3dPoint& UR);
    // Adjust the camera so that the specified model bounding
    // box or bounding sphere is visible in a viewport whose
    // size has been previously specified (and was saved in
    // the 'width' and 'height' variables)
    // Both versions receive a bounding volume (box or sphere)
    // in model coordinates
    // Please note that currently the second method starts
    // by converting the bounding box to a sphere...

    g3dCamera& Fit(const g3dBoundingVolume& boundingVolume);
    // Adjust the camera so that the specified model bounding
    // volume is visible in a viewport whose size has been 
    // previously specified (and was saved in the 'width' and 
    // 'height' variables)


    g3dCamera& SetFieldOfView(float fDegrees, bool bKeepNear = true);
    // If bKeepNear is true, adjust width and height to produce
    // requested field-of-view (FOV).  This may produce a zoom
    // effect.  Else, adjust near plane.  If adjusting the near
    // plane causes a cip of the model for a non-movieMode camera,
    // all of near, width and height will be adjusted to avoid
    // the clip but still maintain the field-of-view angle.
    // The computation will use the larger of width and height.

    void SetModelBoundingVolume(const g3dBoundingVolume& boundingVolume,
        float rViewportWidthMM);
    // Adjust the camera - specificaly the near and far planes -
    // so that the whole model specified within the specified 
    // bounding volume is not clipped by the near and far planes. 
    // For perspective cameras the width and height will also
    // be adjusted in order to mantain the current field of view.
    //
    // This method is called just before rendering the scene.


    void CorrectAspect(
        float vpWidth,		// Viewport width in pixels
        float vpHeight,		// Viewport height in pixels
        float rPixelAspect = 1.f,	// Aspect ratio of a pixel as width/height
        float rTileLeft_Percent = 0.f,
        float rTileRight_Percent = 1.f,
        float rTileBottom_Percent = 0.f,
        float rTileTop_Percent = 1.f
    );
    // The last four arguments establish which part of the 
    // scene the scene is currently being rendered. 
    // This allows for quicker and more precise rendering of 
    // tiles (more precise because we have all the information
    // of anything that is effectively rendered)


    g3dCamera& FitVP(float vpWidthMM, float vpHeightMM);
    // Set viewport transformation with origin at 0, 0 (lower left)
    g3dCamera& FitCenterVP(float vpWidthMM, float vpHeightMM, float vpRadius = 0.f, bool bForCanvas = false);
    // Set viewport transformation with origin at center of viewport

    g3dCamera& Canned(const g3dSphere& extent, const g3dSavedViewIdEnum dir);

    g3dCamera& MakeParallel();
    g3dCamera& MakePerspective();

    // Switch camera to just be a XForm for a layer instead of an actual camera.
    // This will affect the type of operations that can be performed on the camera.
    void  SetLayerXForm(bool b = true, g3dXForm* pNew = 0);
    const g3dXForm& GetLayerXForm() const;
    bool  IsLayerXForm() const;


private:

    void GenerateVOM() const;
    void GeneratePM()  const;
    void AdjustNearFarPlanes();	    // Adjust near and far planes into valid ranges

    void ValidateWindow(float* pWidth, float* pHeight);
    void ValidateWindowAR(float* pWidth, float* pHeight);

    mutable g3dXForm   m_sVOM;	    // 0, 0 View Orientation: Rotation and Translation (no scaling)
    mutable g3dXForm	m_sPM;	    // 64, 0Projection: Scaling and Perspective correction

    // external attributes
    g3dPoint		m_sEyePos;  //  128, 32; 132, 33; 136, 34; 140, 35;Camera Position in World Coordinates
    g3dPoint		m_sTarget;  // 144, 36; 148, 37; 152, 38; 156, 39;Target Position in World Coordinates
    g3dVector		m_sUp;	    // 160, 40; 164, 41; 168, 42;Camera Up vector in World Coordinates

    // internal attributes
    float		m_fWidth;   // 172, 43, Width and Height of the Near Plane
    float		m_fHeight;// 176, 44,

    float		m_fNearV;   // 180, 45, Distance from camera to Near Plane (must be > 0 for persp.)
    float		m_fFarV;    // 184, 46, Distance from camera to Far Plane (must be > nearV)

    mutable bool	m_bNeedVOM; // 188
    mutable bool	m_bNeedPM; // 189

    uchar		m_bPerspective : 1; // 190 & 1
    uchar		m_bMovieMode : 1; // 190 & 2

    uchar		m_bCanvasAR : 1; // 190 & 4
    uchar		m_bLockFarPlane : 1; // 190 & 8, Only honored if m_bMovieMode is TRUE
    uchar		m_bVPCamera : 1; // 190 & 0x10
    uchar		m_bLayerXForm : 1; // 190 & 0x20 Camera is only used to hold layer 4x4

    float		m_fEyeFrameX;	    // 192, 48, Translates projected coordinates into the frame
    float		m_fEyeFrameY; // 196, 49

    float		m_rTileLeft_Percent; // 200, 50
    float		m_rTileRight_Percent; // 204, 51
    float		m_rTileBottom_Percent; // 208, 52
    float		m_rTileTop_Percent; // 212, 53
    // These indicate the percentage of the whole image covered
    // by the current tile and are used to set the projection
    // matrix
    const float		dispFactor; // 216, 54
};


//
// SECTION: required inlines
//

inline int g3dCamera::operator!=(const g3dCamera& object) const
{
    return !operator==(object);
}

inline const g3dXForm& g3dCamera::GetVOM() const
{
    if (m_bNeedVOM && !m_bLayerXForm)
        GenerateVOM();

    return m_sVOM;
}
inline const g3dXForm& g3dCamera::GetPM() const
{
    if (m_bNeedPM)
        GeneratePM();

    return m_sPM;
}

inline const g3dPoint& g3dCamera::GetPosition()    const { return m_sEyePos; }
inline const g3dPoint& g3dCamera::GetTarget()      const { return m_sTarget; }
inline const g3dVector& g3dCamera::GetUpVector()    const { return m_sUp; }

inline g3dProjectionEnum g3dCamera::GetProjection() const
{
    return m_bPerspective ? g3d_Perspective : g3d_Parallel;
}

inline g3dVector g3dCamera::GetViewDirection() const
{
    return (m_sTarget-m_sEyePos).Normalize();
}

inline float g3dCamera::GetViewDistance() const
{
    return (m_sTarget-m_sEyePos).Length();
}

inline g3dCamera& g3dCamera::SetMovieMode(bool bMovieMode) 
{
    m_bMovieMode = bMovieMode; return *this; 
}
inline g3dCamera& g3dCamera::SetFarPlaneLock(bool bLockFarPlane) { m_bLockFarPlane = bLockFarPlane; return *this; }

inline bool  g3dCamera::GetMovieMode()	    const { return m_bMovieMode; }
inline bool  g3dCamera::GetFarPlaneLock()  const { return m_bLockFarPlane; }
inline float g3dCamera::GetNear()	    const { return m_fNearV; }
inline float g3dCamera::GetFar()	    const { return m_fFarV; }
inline float g3dCamera::GetWidth()	    const { return m_fWidth; }
inline float g3dCamera::GetHeight()	    const { return m_fHeight; }
inline float g3dCamera::GetViewOffsetX()   const { return m_fEyeFrameX; }
inline float g3dCamera::GetViewOffsetY()   const { return m_fEyeFrameY; }
inline bool  g3dCamera::IsVPCamera()	    const { return m_bVPCamera; }
inline bool  g3dCamera::IsLayerXForm()	    const { return m_bLayerXForm; }

inline const g3dXForm& g3dCamera::GetLayerXForm() const
{
    assert(m_bLayerXForm); return m_sVOM;
}


#endif  // #ifdef g3dCamera_h
