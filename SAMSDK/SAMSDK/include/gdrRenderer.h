/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// gdrRenderer.h
// 
//

#ifndef gdrRenderer_h
#define gdrRenderer_h

//
// Includes
//

// begin local includes
#include <gdrTypes.h>
#include <gdrBaseRenderer.h>
#include <g3dColor.h>
#include <g3dTypes.h>
#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dXForm.h>

//
// Forward Declarations
//

class QString;
class g3dCamera;
class g3dMarker;
class g3dRay;
class g3dStudio;
class gdrImage;

// This size nicely holds 3 (4K) pages worth of float tuples
#define GDR_MAX_SILHOUETTE_VALUES  (512*3)


//
// Class definition
//

struct gdrDLId
{
public:
    gdrDLId(unsigned int id = 0, void* pc = NULL) 
        :   uId(id),  
            uGLId(0),
            uCounter(0),
            pContext(pc) 
    {
        // do nothing
    }

    void operator=(const gdrDLId& rhs)
    {
        uId = rhs.uId;
        uGLId = rhs.uGLId;
        uCounter = rhs.uCounter;
        pContext = rhs.pContext;
    }

    bool operator==(const gdrDLId& rhs) const
    {
        return rhs.uId == uId && rhs.pContext == pContext;
    }

    bool operator!=(const gdrDLId& rhs) const
    {
        return rhs.uId != uId || rhs.pContext != pContext;
    }

    unsigned int  uId; // 0, 0
    unsigned int  uGLId; // 4, 1
    unsigned int  uCounter; // 8, 2
    void* pContext; // 16, 2
};

class gdrDisplayListManager
{
public:
    virtual void  DeleteDL(gdrDLId cId);
    virtual void  PurgeDisplayLists(); // Deletes all DLs

    // AbandonDisplayLists should only be called at shutdown to avoid deleting
    // display lists. The issue is that ABQcaeG closes shared resources before
    // ABQcaeK gets a chance to cleanly delete the display lists.
    virtual void  AbandonDisplayLists();
};


class gdrRenderer : public gdrBaseRenderer
{
public:

    gdrRenderer();
    virtual ~gdrRenderer();

    //////////////////////////////////////////////////////////////////////
    // Directives
    enum OffsetScalar 
    {
        MaximumOffset = 0,
        SolidOffset,
        PlanarOffset,
        ViewerOffset,
        MesherOffset
    };

    virtual void SetRenderMode(gdrRenderMode eMode);
    virtual void SetRenderFlags(unsigned int uFlags);

    //////////////////////////////////////////////////////////////////////
    // Directives

    // Buffer control
    virtual void ClearColorBuffer();
    virtual void ClearDepthBuffer();
    virtual void ClearAllBuffers();

    // Camera, Studio, ModelXForm
    virtual void Camera(const g3dCamera&);
    virtual void Studio(const g3dStudio&);
    virtual void ModelXForm(const g3dXForm&, float fScale = 1.0f, int nFlag = 1) = 0;
    // fScale: The additional scale applied to the layer for uniformity
    // nFlag:  0 - includes layer xform;  1 - only model xform

// Geometric Primitive definition - procedural
    virtual void Begin(g3dPrimitiveEnum) = 0;
    virtual void Color(const g3dColor& sColor) = 0;
    virtual void Normal(const g3dVector&) = 0;
    virtual void Vertex(const g3dPoint&) = 0;
    void DegenerateVertex(const g3dPoint&);
protected:
    virtual void TextureElement(gdrGLDataEnum eType, int nNumComponents, void* data);
    // Special case to allow textures when unwrapping vertex arrays
    virtual void EdgeFlag(const unsigned char&);    // TODO: Not truely supported yet!
public:
    virtual void SetObjectId(const uint& uOID);
    virtual void End(bool bQuiet = false) = 0;

    // Start of Vertex Array support
    // Set Vertex Array Pointers.
    virtual void SetEdgeFlagPointer(int nStride,
        int nCount,
        unsigned char* pData);
    virtual void SetTexCoordPointer(int nSize,
        gdrGLDataEnum eType,
        int nStride,
        int nCount,
        void* pData);
    virtual void SetColorPointer(int nSize,
        gdrGLDataEnum eType,
        int nStride,
        int nCount,
        void* pData);
    virtual void SetIndexPointer(gdrGLDataEnum eType,
        int nStride,
        int nCount,
        void* pData);
    virtual void SetNormalPointer(gdrGLDataEnum eType,
        int nStride,
        int nCount,
        void* pData);
    virtual void SetVertexPointer(int nSize,
        gdrGLDataEnum eType,
        int nStride,
        int nCount,
        void* pData);

    // Enable/Disable Vertex Arrays.
    virtual void SetEnableClientState(gdrGLArrayEnum array);
    virtual void SetDisableClientState(gdrGLArrayEnum array);

    // Draw Methods for Vertex Arrays.
    virtual void ArrayElement(int nIndex);
    virtual void DrawArrays(g3dPrimitiveEnum ePrim, int nStart, int nCount);
    virtual void DrawElements(g3dPrimitiveEnum ePrim,
        int nCount,
        gdrGLDataEnum eType,
        void* pIndices);
    virtual void DrawArrays(const g3dMarker&, int nStart, int nCount);
    // End of Vertex Array Methods.

    // Geometric Primitive definition - bulk
    virtual void Primitive(g3dPrimitiveEnum,
        int nv,
        const g3dPoint* vert,
        const g3dVector* normal = 0,
        const g3dColor* color = 0);

    // Glyph Primitives
    virtual void String(const QString&, const g3dPoint&,
        gdrPositionEnum ep = gdr_LowerLeft) = 0;
    virtual void Marker(const g3dMarker&, const g3dPoint&,
        gdrPositionEnum ep = gdr_Default) = 0;
    // Also see vertex array overloads to draw multiple markers at once!
    virtual void Markers(const g3dMarker&, const g3dListPoint&,
        int nStart = 0, int nCount = -1, // default to draw entire list
        gdrPositionEnum ep = gdr_Default);

    virtual void Image(const gdrImage&) = 0;

    virtual void HalftoneFaces(bool bOn);

    virtual bool TextAngle(float fTextAngle);

    // Attributes not from gdrBaseRenderer
    virtual void SketchColor(g3dSketchPaletteEnum);
    virtual void ColorBF(const g3dColor&);
    virtual void ShininessFF(float);
    virtual void ShininessBF(float);
    gdrSpecularMode SpecularMode(gdrSpecularMode eMode)
    {
        gdrSpecularMode e(m_eSpecularMode); m_eSpecularMode = eMode; return e;
    }

    // The SpecularFF and SpecularBF calls are obsolete.  They are only kept around
    // to enable the generation of old-style QA images.  Outside of running 'runqa',
    // it is difficult to get them to have any effect.  DO NOT USE!
    virtual void SpecularFF(const g3dColor&);
    virtual void SpecularBF(const g3dColor&);

    // Attribute queries
    virtual float GetPointSize() const;
    virtual float GetLineSize() const;
    virtual g3dLineStyleEnum GetLineStyle() const;

    // Silhouette edges support
    void   Silhouette(bool bEnable) { m_bSilhouette = bEnable; }
    void   SilhouetteInit();   // Initializes the list
    void   SilhouetteColor(const g3dColor& c);
    void   SilhouetteDraw();   // Does not reset list!
    float  SilhouetteDimPct(float fPct) {
        float fOldPct = m_fSilhouetteDimPct;
        m_fSilhouetteDimPct = fPct;
        return fOldPct;
    }
    // 0<=fPct<=1  Percentage to dim silhouette edges
    float  GetSilhouetteDimPct() { return m_fSilhouetteDimPct; }

    // Modes
    virtual void Lighting(bool);
    virtual void Normalize(bool);
    virtual bool DistinguishBF(bool);	            // Returns previous state
    virtual bool TwoSidedLighting(bool);            // Returns previous state
    virtual gdrFacetModeEnum FacetMode(gdrFacetModeEnum); // Returns previous mode
    virtual bool ShadeModel(bool bShade = true);	    // Pass false for FLAT shade model
    virtual bool CullBF(bool);		            // Returns previous state
    virtual bool AntiAliasFacets(bool);                    // Returns previous state
    virtual void PolygonOffset(bool, OffsetScalar os = MaximumOffset);
    virtual void WriteDepth(bool);
    virtual void WriteColor(bool);

    // The base state for AA Lines depends on the render flags, the GL context, and
    // the value of session.graphicsOptions.antiAlias.  In general, anti-aliased lines
    // are rendered if session.graphicsOptions.antiAlias is TRUE, the context supports
    // the feature (not h/w overlay), and an ID Map is not being created.
    virtual void PushAntiAliasLines(bool bReverse = false);  // Temporarily force AA lines to be OFF
    // If bReverse is TRUE, force AA to be ON even if session.graphicsOptions.antiAlias is FALSE.
    virtual void PopAntiAliasLines();   // Restore AA line state

    // Clip range specified in model units.  Does not include Z (near/far) clip.
    virtual bool ClipBox(const g3dPoint& p1, const g3dPoint& p2);
    // Set clip range back to entire viewport
    virtual bool DisableClipBox();

    // Clip plane specified by model unit vector and value.  Up to 4 planes can be
    // active so the 0 <= nPlane <= 3. WARNING: Must be enabled separately!
    virtual bool ClipPlane(int nPlane, const g3dVector& v, float fVal);
    // Enable the specified clip plane. Pass -1 (default) to enable all declared clip planes.
    virtual bool EnableClipPlane(int nPlane = -1);
    // Disable the specified clip plane. Pass -1 (default) to disable all declared clip planes.
    virtual bool DisableClipPlane(int nPlane = -1);
    // Disable and remove the specified clip plane. Pass -1 (default) to affect all clip planes.
    virtual bool EndClipPlane(int nPlane = -1);

    // Clip caps use declared clipping planes
    virtual bool BeginClipCap(int nPlane = -1); // Pass -1 (default) to cap all declared clip planes.
    virtual bool PauseClipCaps();  // Always acts on all active clip cap planes
    virtual bool ResumeClipCaps(); // Always acts on all active clip cap planes
    virtual bool EndClipCaps(const g3dColor* pclrCap = NULL); // Current color used by default

    // The float is a value between 0.0 (transparent) and 1.0 (opaque) that specifies
    // the opacity of the object. A value less than 1.0 tells the renderer to force
    // all subsequent calls to Color() to use this value.  A value of 1.0 tells the
    // renderer to not perform this service and it will be up to the client to specify
    // the desired value in the alpha values of the colors passed to Color().
    virtual bool Translucency(bool bOn, float fAmountVisible = 1.0f, bool bPassThrough = false);
    // PLEASE DO NOT USE 'bPassThrough' without permission from owner of this facility!!!
// May need to flush tranlucency buffer before automatic flush at end of
// rendering pass.
    virtual void FlushTranslucencyBuffer();

    virtual bool GetDistinguishBF() const;
    virtual bool GetTwoSidedLighting() const;
    virtual bool GetCullBF() const;
    virtual bool GetCullBFAllowed() const;

    void SetDynamicsState(bool b) { m_bDynamicsOn = b; }
    bool InDynamics() { return m_bDynamicsOn; }
    bool InFeedback() { return m_bInFeedbackMode; }

    // FrontFace 
    virtual bool FrontFace(bool counterClockWise); // Returns previous value
    virtual bool GetFrontFace();
    virtual void FacetNormalsNeeded(bool bVertexNormalsNeeded = false);

    // Functions
    virtual void DepthFunc(g3dCmpFuncEnum);

    //////////////////////////////////////////////////////////////////////
    // Display List Management
    virtual bool ExecuteDL(gdrDLId cId, unsigned int uCounter = 0, bool bCached = true);
    virtual gdrDLId BeginDL(gdrDLId cId, // 0 for new DL to create, !0 for old DL to replace
        unsigned int uCounter = 0,
        bool bCache = true); // Associated with a cache?
   // Returns uId to pass to other calls
    virtual bool EndDL();   // If returns false, DL was NOT created!
                // Users of 'Alternate' DL API (below) should NOT store the
                // gdrDLId returned from BeginDL() if EndDL() returns false.
    virtual bool BuildingCachedDL();
    static  void DeleteDL(gdrDLId cId);

    static  void PurgeDisplayLists();   // Anyone can call this.
    static  void AbandonDisplayLists(); // Only ker_KernelActor should ever call this!

    //////////////////////////////////////////////////////////////////////
    // Queries

    //Render Mode
    virtual gdrRenderMode GetRenderMode() const;

    // View and transform related utilities
    virtual const g3dCamera& GetCamera() const = 0;
    virtual g3dXForm	GetModelXForm(int nFlag = 1) const;
    // nFlag: 0 - includes layer xform;  1 - only model xform
    virtual float	GetLayerScale() const = 0;
    virtual g3dRay	GetWCRay(const g3dPoint&) const;
    virtual g3dPoint	GetViewportPos(const g3dPoint&) const;
    virtual g3dPoint	GetViewportPosMM(const g3dPoint&) const;
    virtual float	GetViewportToWorldScale(const g3dPoint point);
    virtual g3dPoint	GetWorldPos(const g3dPoint&) const;
    virtual bool        InViewport(const g3dPoint&, float fRadius, int nClipPlanes = -2);
    // nClipPlanes : -2 for ignore clip planes, -1 for all defined clip planes, or plane number for single clip plane
    virtual bool        InViewport(float fX, float fY, float fZ, float fRadius, int nClipPlanes = -2);
    virtual bool	IsVisible(const g3dPoint& point, bool* pbInView = 0);
    // Return true if EITHER point is visible.
    virtual bool	IsVisible(const g3dPoint& point1, const g3dPoint& point2);
    virtual void	ResetVisibilityBuffer();
    virtual g3dVector	GetPartViewDirection();


    // Dimension utilities
    virtual float	GetVPWidth() const;
    virtual float	GetVPHeight() const;
    virtual float	GetWidth(const QString&) const = 0;
    virtual float	GetWidth(const g3dMarker&) const = 0;
    virtual float	GetHeight(const QString&, float* descent = 0) const = 0;
    virtual float	GetHeight(const g3dMarker&) const = 0;
    virtual float	GetPixelResolutionX() const;
    virtual float	GetPixelResolutionY() const;
    virtual float	GetFontScaleX() const;
    virtual float	GetFontScaleY() const;

    // Color utilities
    virtual g3dColor	GetFGColor() const;
    virtual g3dColor	GetBGColor() const;

    //////////////////////////////////////////////////////////////////////
    // Contrasting Color

    enum ContrastModeEnum 
    {
        INACTIVE,
        BACKGROUND_COLOR,
        CONTRAST_COLOR
    };

    virtual void     SetContrastMode(ContrastModeEnum);
    ContrastModeEnum GetContrastMode() const { return m_eContrastMode; }
    //
    // The 'Color' method behaviour is affected by the current constrast mode.
    // Specificaly, if the contrast mode is not INACTIVE the color that is
    // used is not exactly the one passed in to the 'Color' method but 
    // rather a color that is:
    //
    // . as similar as possible to the color passed in, and,
    // 
    // . visible against either the background color or the contrast color
    //   (depending on the mode)
    //
    // The table below presents the color that is established depending on 
    // the Contrast Mode and assuming that in_color is the color specified.
    //
    // Contrast Mode		Color established
    // ---------------------------------------------------------------------
    // INACTIVE				in_color
    // BACKGROUND_COLOR		in_color.GetContrastingColor( GetBGColor() )
    // CONTRAST_COLOR		in_color.GetContrastingColor( GetContrastColor() )
    // 
    // The current color is not changed when the contrast mode changes.
    // Contrasting colors are not supported for pointer versions of
    // primitive drawing methods.
    //

    virtual void 	SetContrastColor(const g3dColor&);
    virtual g3dColor	GetContrastColor() const;
    g3dColor	    	ContrastColor(const g3dColor& sColor);
    // and true for SMOOTH shade model

// Texture definition
    virtual void MapTexture(unsigned int texName,
        gdrGLTextureDimEnum textureDim,
        float scaleS,
        float scaleT,
        float scaleR,
        float shiftS,
        float shiftT,
        float shiftR);
    virtual void DisableTexture(gdrGLTextureDimEnum textureDim);
    virtual void EnableTexture(gdrGLTextureDimEnum textureDim);
    virtual void DeleteTexture(unsigned int texName);
    virtual unsigned int CreateColorTexture(int numColors, int Height,
        g3dColor* colorMap);
    virtual bool TexturesAllowed();  // Returns false if driver known to be broken   


protected:
    void    	    	SilhouetteAdd(int nLen);
    void    	    	SilhouetteBegin(g3dPrimitiveEnum e);
    void    	    	SilhouetteNormal(const g3dVector& normal);
    void    	    	SilhouetteVertex(const g3dPoint& vertex);
    void    	    	SilhouetteVertex(const g3dPoint& vertex, const g3dVector& normal);

    bool    	    	m_bSilhouette; // 8,  quadratic
    bool    	    	m_bSilhouetteOnly; // 9, only quadratic
    bool    	    	m_bSilhouetteUseXForm; // 10
    bool    	    	m_bSilhouetteDegenerate; // 11
    int   	    	m_nSilhouetteVertexCount; // 12, 3
    g3dPoint	    m_aSilhouetteVerts[4]; // 16
    g3dVector	    m_aSilhouetteNorms[5]; // 80
    bool	    	m_aSilhouetteDegen[4]; // 140
    g3dPrimitiveEnum m_eSilhouettePrim; // 144, 36
    int   		m_nSilhouetteNumVerts; // 148, 37
    g3dXForm   	m_xSilhouetteXForm; // 152

    gdrRenderMode    	m_eRenderMode; // 216, 54
    unsigned int	m_uRenderFlags; // 220, 55 See gdrRenderMode for possible values

    gdrSpecularMode    m_eSpecularMode; // 224, 56

    bool                m_bDynamicsOn; // 228
    bool                m_bInFeedbackMode; // 229

    static void SetDisplayListManager(gdrDisplayListManager* pDLManager);
    static gdrDisplayListManager* m_pDLManager;


private:
    bool    	    	SilhouetteGrow(int nSize);

    // Contrasting color variables
    ContrastModeEnum	m_eContrastMode; // 232, 58
    g3dColor		m_colorBackgroundToContrast; // 236, 59; 240, 60; 244, 61; 248, 62

    // Silhouette edges variables
    g3dPoint	    	m_sSilhouetteEye; // 252, 63; 256, 64; 260, 65; 264, 66
    g3dVector	    	m_sSilhouetteVDir; // 268, 67; 272, 68; 276, 69
    bool    		m_bSilhouettePerspective; // 280
    bool    		m_bSilhouetteNewColor; // 281

    struct SilhouetteLines
    {
        float	    	aData[GDR_MAX_SILHOUETTE_VALUES]; // 0, 0 - 6140, 455
        unsigned int   	uLength; // 6144, 456
        SilhouetteLines* pNext; // 6152, 769
    };
    SilhouetteLines 	m_sSilhouetteLines;	// 288 SilhouetteLines linked list header
    SilhouetteLines* m_pSilhouetteLines; // 6448, 806 Active SilhouetteLines structure
    unsigned int* m_puSilhouetteCounter; // 6456, 807 Counts vertices (line segments*2)
    g3dColor	    	m_sSilhouetteColor; // 6464, 1616; 6468, 1617; 6472, 1618; 6476, 1619
    float  	    	m_fSilhouetteDimPct; // 6480, 1620

protected:

    // Vertex array variables
    int           	m_nEdgeFlagStride; // 6484, 1621
    int           	m_nEdgeFlagArrayCount; // 6488, 1622
    unsigned char* m_pEdgeFlagPointer; // 6496, 812

    int   	    	m_nTexCoordNumComp; // 6504, 1626
    gdrGLDataEnum  	m_eTexCoordDataType; // 6508, 1627
    int   	    	m_nTexCoordStride; // 6512, 1628
    int   	    	m_nTexCoordArrayCount; // 6516, 1629
    void* m_pTexCoordPointer; // 6520, 815

    int   	    	m_nColorNumComp; // 6528, 1632
    gdrGLDataEnum   	m_eColorDataType; // 6532, 1633
    int   	    	m_nColorStride; // 6536, 1634
    int   	    	m_nColorArrayCount; // 6540, 1635
    void* m_pColorPointer; // 6544, 818

    gdrGLDataEnum	m_eIndexDataType; // 6552, 1638
    int			m_nIndexStride; // 6556, 1639
    int			m_nIndexArrayCount; // 6560, 1640
    void* m_pIndexPointer; // 6568, 821

    gdrGLDataEnum	m_eNormalDataType; // 6576, 1644
    int			m_nNormalStride; // 6580, 1645
    int			m_nNormalArrayCount; // 6584, 1646
    void* m_pNormalPointer; // 6592, 824

    int   	    	m_nVertexNumComp; // 6600, 1650
    gdrGLDataEnum   	m_eVertexDataType; // 6604, 1651
    int   	    	m_nVertexStride; // 6608, 1652
    int   	    	m_nVertexArrayCount; // 6612, 1653
    void* m_pVertexPointer; // 6616, 827

    unsigned char	m_nVertexArrayEnabled : 1; // 6624 & 1u
    unsigned char	m_nNormalArrayEnabled : 1; // 6624 & 2u
    unsigned char	m_nIndexArrayEnabled : 1; // 6624 & 4u
    unsigned char	m_nColorArrayEnabled : 1; // 6624 & 8u
    unsigned char	m_nTexCoordArrayEnabled : 1; // 6624 & 0x10u
    unsigned char	m_nEdgeFlagArrayEnabled : 1; // 6624 & 0x20u
};


#endif  // #ifdef gdrRenderer_h