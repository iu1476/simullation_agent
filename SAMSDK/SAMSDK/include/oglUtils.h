/* -*- mode: c++ -*- */
#ifndef oglUtils_h
#define oglUtils_h

//
// Includes
//
#define SAM_OGL_TRACE	false
#define SAM_OGL_FINISH	false

// OpenGL includes
//
// Begin local includes
//
#include <QOpenGLContext>
#include <omiSingleton.h>

#define XSTATE_VALID	    	0x0000
#define XSTATE_NEED_PROJ    	0x0010
#define XSTATE_NEED_MVIEW    	0x0020
#define XSTATE_NEED_MODEL    	0x0040
#define XSTATE_NEED_ALL    	    0x0070
#define XSTATE_VPORTHO	    	0x1000

//
// Forward declarations
//
class g3dCamera;
class g3dStudio;
class g3dXForm;
class g3dBitmap;
class g3dPoint;

////////////////////////////////////////////////////////////////////////////////
// OGLFeatureModes

enum OGLFeatureModes { OGL_Unknown = -1, OGL_Missing = 0, OGL_Extension = 1, OGL_Internal = 2 };

////////////////////////////////////////////////////////////////////////////////
// oglUtils

//
// Singleton class definition
//

class oglUtils : public omiSingleton<oglUtils>
{
    friend class omiSingleton<oglUtils>;
    oglUtils();

public:
    ////////////////////////
    // Utilities.
    //
    // WARNING: These set state in whatever rendering context has
    //          been made current. Be Careful!
    void InitSketching(uint transparentIndex, bool bIndex);
    void InitRendering();

    void InitViewing();
    void SetViewport(int x, int y, int width, int height);
    void SetCamera(g3dCamera&,
        const g3dPoint* pMin = NULL,
        const g3dPoint* pMax = NULL);
    void SetStudio(const g3dStudio&, const g3dCamera&, bool);
    void SetModelXForm(const g3dXForm&, int nFlag, bool bForce = false);
    void SetClipPlane(int nPlane, float x, float y, float z, float fV);
    void ClearClipPlane(int nPlane);

    void PushVPOrtho();
    void PopVPOrtho();

    g3dPoint Project(const g3dPoint&);   // Convert model coord to vp pixel
    g3dPoint UnProject(const g3dPoint&);   // Convert vp pixel to model coord

    // These methods return the indicated transform
    void GetProjectionXForm(g3dXForm& projXForm);  // camera projection
    void GetMdlViewXForm(g3dXForm& mdlVwXForm); // camera modelview ONLY
    void GetModelXForm(g3dXForm& mdlXForm);   // camera modelview AND model xform

    // Is the model transform (excluding layer transform) an identity matrix?
    bool HasIdentityModelX() { return m_bIdentityModelXform; }
    // Is the layer transform (by itself) an identity matrix?
    bool HasIdentityLayerX() { return m_bIdentityCVOM; }

    // Get a valid raster position (one within the current glViewport)
    g3dPoint GetValidRasterPosition() const;

    void Bitmap(const g3dBitmap&, int xoff = 0, int yoff = 0);

    // This accepts a model coordinate and radius (i.e. a sphere in model space)
    bool InViewport(float fX, float fY, float fZ, float fRadius, int nClipPlane,
        g3dXForm& mdlXForm); // Does NOT include camera modelview xform

// This accepts a 2D screen (pixel) coordinate
    bool InViewport(int x, int y) const 
    {
        return x >= m_anVP[0] && x < (m_anVP[0] + m_anVP[2]) &&
            y >= m_anVP[1] && y < (m_anVP[1] + m_anVP[3]);
    }

    const GLint* GetViewport() const { return m_anVP; }

    static void SetGLContext(QOpenGLContext* ctx) { m_glContext = ctx; }
    static QOpenGLContext* GetGLContext() { return m_glContext; }

private:

    bool        m_bIdentityModelXform; // 0, 0
    bool        m_bIdentityCVOM; // 1, 1

    // Store GL transform to avoid multiple retreiveals
    ushort    	m_uTransformsState;   // 2, 1, See XSTATE_ defines
    GLint   	m_anVP[4];	      // 4,1 X, Y, Width, Height of GL viewport
    GLdouble	m_adProjection[16];   // 24, 3; camera projection               
    GLdouble	m_adModelview[16];    // 152, 19;  camera modelview ONLY           
    GLdouble	m_adModel[16];        // 280, 35; camera modelview AND model xform
    GLdouble    m_adValidRasterPosition[3]; // 408, 51; 416, 52; 424, 53

    bool m_bNeedFrustumPlanes; // 432
    float  m_afFrustumPlanes[6][4]; // 436

    int m_nActiveClipPlanes; // 532, 133
    float m_afClipPlanes[6][4]; // 536

    static QOpenGLContext* m_glContext;
};

////////////////////////////////////////////////////////////////////////////////
// Trace & Error Checking

#define SafeGLBool(s)   s
#define SafeGL(s)       s;
#define SafeGLRet(s)    s
#define ClearGL()
#define TraceGL(s)      s

#endif  //#ifdef oglUtils_h