#ifndef oglRenderer_h
#define oglRenderer_h

// begin local includes
#include <QElapsedTimer>

#include <gdrASelector.h>
#include <g3dXForm.h>
#include <g3dRay.h>
#include <g3dStudio.h>
#include <graFeedbackHandler.h>

#include <oglTarget.h>
#include <oglUtils.h>
#include <oglGlyphServer.h>
#include <oglDisplayListManager.h>

#include <QOpenGLFunctions>

#define OGL_SELECT_BUFFER_SIZE 32

//
// Forward declarations
//

class QString;
class oglDisplayListManager;
class sesCGraphicsOptions;
class graFeedbackHandlerData;
class oglTranslArray;
class oglShader;


struct oglMetrics
{
	bool bCountPrimitives; // 0 
	int	 nTriangles; // 4, 1
	int	 nLines; // 8, 2
	int	 nPoints; // 12, 3
	int	 nBitmaps; // 16, 4 Markers or characters
	int	 nVCount; // 20, 5 Count vertices between begin/end
	g3dPrimitiveEnum ePrim; // 24, 6 
	QElapsedTimer tTimer; // 32
	double dDuration;
};

//
// Class definition
//


class oglRenderer : public gdrASelector, public graFeedbackHandler
{
public:

	oglRenderer(
		oglTarget& oglTarget,
		oglGlyphServer& oglGlyphServer,
		sesCGraphicsOptions& graphicsOptions,
		OGLFeatureModes eVertexArrayMethod,
		OGLFeatureModes ePolygonOffsetMethod
	);
	~oglRenderer();

	//////////////////////////////////////////////////////////////////////
	// Directives

	virtual void SetRenderMode(gdrRenderMode eMode);
	virtual void SetRenderFlags(unsigned int uFlags);

	void SetSketchColors(
		bool bIndexedSketchColors,
		bool bRestrictSketchToWhite,
		unsigned int redIdx,
		unsigned int yellowIdx,
		unsigned int whiteIdx,
		unsigned int orangeIdx
	);

	static void SetByteSwap(bool bSwap);

	// Call this function whenever the graphics options change to 
	// notify this class and allow it to use the new options
	void SetGraphicsOptions(const sesCGraphicsOptions& rGraphicsOptions);

	// Buffer Control
	void ClearColorBuffer(bool bRamp = false);
	void ClearDepthBuffer();
	void ClearAllBuffers(); // Except overlay
	void ClearOverlay();

	// Camera, Studio and ModelXForm
	void Camera(const g3dCamera&);
	void Studio(const g3dStudio&);
	void ModelXForm(const g3dXForm& m, float fScale = 1.f, int nFlag = 1);

	// Geometric Primitive definition - proceedural
	void Begin(g3dPrimitiveEnum);
	void Color(const g3dColor&);
	void Normal(const g3dVector&);
	void Vertex(const g3dPoint&);
	void TextureElement(gdrGLDataEnum eType, int nNumCoords, void* data);
	// Special case to allow textures when unwrapping vertex arrays
	void EdgeFlag(const uchar&);
	void SetObjectId(const uint& uOID);
	void End(bool bQuiet = false);

	// Contrasting Color
	void SetContrastMode(ContrastModeEnum);

	// Extra control needed for ID Buffer when color depth is not at least 32
	void PhaseIDMap(unsigned int uRedBits,
		unsigned int uGreenBits,
		unsigned int uBlueBits,
		unsigned int uAlphaBits,
		unsigned int uShiftBits);
	bool PhasedIDMapComplete();

	//////////////////////////////////////////////////////////////////////
	// Start of Vertex Array support

	// Enable/Disable Vertex Arrays.
	void SetEnableClientState(gdrGLArrayEnum array);
	void SetDisableClientState(gdrGLArrayEnum array);

	void SetNormalPointer(gdrGLDataEnum eType,
		int nStride,
		int nCount,
		void* pData);
	void SetTexCoordPointer(int nSize,
		gdrGLDataEnum eType,
		int nStride,
		int nCount,
		void* pData);

	// Draw Methods for Vertex Arrays.
	void ArrayElement(int nIndex);
	void DrawArrays(g3dPrimitiveEnum ePrim, int nStart, int nCount);
	void DrawElements(g3dPrimitiveEnum ePrim,
		int nCount,
		gdrGLDataEnum eType,
		void* pIndices);
	void DrawArrays(const g3dMarker&, int nStart, int nCount);
	// End of Vertex Array Methods.
	//////////////////////////////////////////////////////////////////////

	// Geometric Primitive definition - proceedural
	void Primitive(g3dPrimitiveEnum,
		int,
		const g3dPoint*,
		const g3dVector* = 0,
		const g3dColor* = 0);

	// Glyph Primitives
	void String(const QString&, const g3dPoint&, gdrPositionEnum);
	void Marker(const g3dMarker&, const g3dPoint&, gdrPositionEnum);
	void Markers(const g3dMarker&, const g3dListPoint&,
		int nStart, int nCount, gdrPositionEnum);
	void Image(const gdrImage&);


	// Attributes
	void MarkerSize(float sizeMM, int minPixels);
	void PointSize(float);
	void LineSize(float);
	void LineStyle(g3dLineStyleEnum);
	void TextFont(const QString&);
	void ColorBF(const g3dColor&);
	void ShininessFF(float);
	void ShininessBF(float);
	void SpecularFF(const g3dColor&);
	void SpecularBF(const g3dColor&);
	void SketchColor(g3dSketchPaletteEnum);
	void HalftoneFaces(bool bOn);

	// Attribute queries
	virtual float GetPointSize() const;
	virtual float GetLineSize() const;
	virtual g3dLineStyleEnum GetLineStyle() const;

	// General Options
	void Lighting(bool);
	void Normalize(bool);
	bool DistinguishBF(bool);
	bool TwoSidedLighting(bool);
	gdrFacetModeEnum FacetMode(gdrFacetModeEnum);
	bool ShadeModel(bool); // true for GL_SMOOTH and false for GL_FLAT
	bool CullBF(bool);
	bool FrontFace(bool counterClockWise); // Returns previous value
	bool GetFrontFace();
	void DepthTest(bool);
	void DepthFunc(g3dCmpFuncEnum);
	void PushAntiAliasLines(bool bReverse = false);
	void PopAntiAliasLines();
	bool AntiAliasFacets(bool);
	void PrecisionText(bool);
	bool TextAngle(float);
	bool AllowAngleText(bool b); // Returns previous value
	void PolygonOffset(bool requirePolygonOffsetIfFilled,
		gdrRenderer::OffsetScalar polygonOffsetScalar = gdrRenderer::MaximumOffset);
	void WriteDepth(bool);
	void WriteColor(bool);

	// Clip range specified in model units. Does not include Z (near/far) clip.
	bool ClipBox(const g3dPoint& p1, const g3dPoint& p2);
	// Set clip range back to entire viewport
	bool DisableClipBox();

	// Clip plane specified by model unit vector and value. Up to 4 planes can be
	// active so the 0 <= nPlane <= 3. WARNING: Must be enabled separately!
	bool ClipPlane(int nPlane, const g3dVector& v, float fVal);
	// Enable the specified clip plane. Pass -1 (default) to enable all declared clip planes.
	bool EnableClipPlane(int nPlane = -1);
	// Disable the specified clip plane. Pass -1 (default) to disable all declared clip planes.
	bool DisableClipPlane(int nPlane = -1);
	// Disable and remove the specified clip plane. Pass -1 (default) to affect all clip planes.
	bool EndClipPlane(int nPlane = -1);

	// Clip caps use declared clipping planes
	bool BeginClipCap(int nPlane = -1); // Pass -1 (default) to cap all declared clip planes.
	bool PauseClipCaps(); // Always acts on all active clip cap planes
	bool ResumeClipCaps(); // Always acts on all active clip cap planes
	bool EndClipCaps(const g3dColor* pclrCap = NULL); // Current color used by default


	// The float is a value between 0.0 (transparent) and 1.0 (opaque) that
	// specifies the opacity of the object. A value less than 1.0 tells the
	// renderer to force all subsequent calls to Color() to use this value. A
	// value of 1.0 tells the renderer to not perform this service and it will
	// be up to the client to specify the desired value in the alpha values of
	// the colors passed to Color().
	bool Translucency(bool bOn, float fAmountVisible = 1.0f,
		bool bPassThrough = false); // Dangerous to use


	bool GetDistinguishBF() const;
	bool GetTwoSidedLighting() const;
	bool GetCullBF() const;
	bool GetCullBFAllowed() const;

	//////////////////////////////////////////////////////////////////////
	// Display List Management
	bool ExecuteDL(gdrDLId cId, unsigned int uCounter, bool bCached);
	gdrDLId BeginDL(gdrDLId cId, unsigned int uCounter, bool bCache);
	bool EndDL();
	bool BuildingCachedDL();

	static void DeleteTranslDL(gdrDLId cId);
	static void PurgeTranslDLs();

	//////////////////////////////////////////////////////////////////////
	// Queries

	virtual const g3dCamera& GetCamera() const;
	virtual g3dXForm GetModelXForm(int nFlag = 1) const;
	virtual float GetLayerScale() const;
	virtual g3dRay GetWCRay(const g3dPoint& p) const;
	virtual g3dPoint GetViewportPos(const g3dPoint& p) const;
	virtual g3dPoint GetViewportPosMM(const g3dPoint&) const;
	virtual g3dPoint GetWorldPos(const g3dPoint&) const;
	virtual bool InViewport(float fX, float fY, float fZ, float fRadius, int nClipPlane);
	virtual bool IsVisible(const g3dPoint& point, bool* pbInView = 0);
	virtual bool IsVisible(const g3dPoint& point1,
		const g3dPoint& point2);
	virtual void ResetVisibilityBuffer();

	virtual float GetWidth(const QString& str) const;
	virtual float GetWidth(const g3dMarker& mk) const;
	virtual float GetHeight(const QString& str, float* descent = 0) const;
	virtual float GetHeight(const g3dMarker& mk) const;
	virtual float GetVPWidth() const;
	virtual float GetVPHeight() const;
	virtual float GetPixelResolutionX() const;
	virtual float GetPixelResolutionY() const;
	virtual float GetFontScaleX() const;
	virtual float GetFontScaleY() const;

	virtual g3dColor GetFGColor() const;
	virtual g3dColor GetBGColor() const;


	//////////////////////////////////////////////////////////////////////
	// Selection - NOT USED
	void SetBoxAp(const g3dPoint& min,
		const g3dPoint& max,
		g3dApertureTypeEnum a);
	bool HitDetected(float*, g3dPoint*);
	// WARNING: SetBoxApBuffer MUST be called BEFORE final ModelXForm()
	//  and AFTER Camera()
	// Currently only implemented in sgr_ASelector
	void SetBoxApBuffer(const float xMM, const float yMM) {}
	//////////////////////////////////////////////////////////////////////


	// Enable computation frame rate and primitive counts 
	void BeginMetrics(bool bCountPrimitives);
	const oglMetrics& GetMetrics();
	void CountMetrics();


	// Enable and disable print specific (texture and polygon offset) factors.
	bool Printing(bool bPrinting) {
		bool b = m_bPrinting;
		m_bPrinting = bPrinting;
		return b;
	}


	bool SetPrintSketch(bool bPrintSketch) {
		bool b = m_bPrintSketch;
		m_bPrintSketch = bPrintSketch;
		return b;
	}

	//////////////////////////////////////////////////////////////////////
	// Internal methods to support Translucency
	//

	// This is called by the contexts and not by clients
	void FlushTranslucencyBuffer();
	virtual void PointImpl(const g3dPoint&, const g3dColor&);
	virtual void LineImpl(const g3dPoint[2], const g3dColor[2]);
	virtual void PolygonImpl(const g3dPoint*, const g3dColor*,
		int nNumPoints, const g3dVector* normal = 0,
		unsigned int uTexture = 0, int nTexCoords = 0,
		const float* pTex = 0);
	virtual void StringImpl(const QString&, const g3dPoint&,
		const g3dColor&);
	virtual void MarkerImpl(const g3dMarker&, const g3dPoint&,
		const g3dColor&);

	bool DrawTranslucentFacets(bool bUsingShader);


	//////////////////////////////////////////////////////////////////////
	// Feedback
	//
	// Feedback supports vector output (such as for printing)

	// initializes a feedback buffer for use by the client. This
	// buffer is filled via the open gl feedback mechanism during 
	// rendering
	void BeginFeedbackMode(graFeedbackHandler*, bool bInWCS,
		bool bFeedbackNormals = false);

	// end the feedback mode and check if the buffer overflowed
	void EndFeedbackMode();

	// reset feedback buffer after use.
	void ResetFeedbackBuffer();

	// walk the feedback buffer - to process the data via the handler
	void FlushFeedbackBuffer(const int count);

	void ValidateFeedbackBuffer(g3dPrimitiveEnum prim = g3d_Points,
		int nCount = 0, int nAddCount = 0,
		bool bForceFlush = false);


	//////////////////////////////////////////////////////////////////////
	// Texture
	// 
	bool TexturesAllowed(); // Returns false if driver known to be broken
	void MapTexture(unsigned int texName,
		gdrGLTextureDimEnum textureDim,
		float scaleS,
		float scaleT,
		float scaleR,
		float shiftS,
		float shiftT,
		float shiftR);
	void DisableTexture(gdrGLTextureDimEnum textureDim);
	void EnableTexture(gdrGLTextureDimEnum textureDim);
	void DeleteTexture(unsigned int texName);
	unsigned int CreateColorTexture(int numColors, int Height,
		g3dColor* colorMap);


	//////////////////////////////////////////////////////////////////////
	// Special depth buffer handling for tiled EPS or vector PS/EPS putput.
	// - These calls should only be used by fmd_Printer
	void PrepareStoredDepthBuffer(); // Turn off color and only draw facets
	bool LockStoredDepthBuffer(); // Save depth buffer memory
	void SetStoredDepthBufferTile(float fOffsetX, float fOffsetY,
		float fScaleX, float fScaleY);
	// Release saved depth buffer
	void UnlockStoredDepthBuffer();

	bool IsLightLocked() const { return m_bLockLight; }
	void LockLight(bool bLock) { m_bLockLight = bLock; }

	// Added to disable IsVisible check in VRML
	void SetVisibleCheck(bool bVis) { m_bIsVisibleCheck = bVis; }
	bool GetVisibleCheck() { return m_bIsVisibleCheck; }
	//
	//////////////////////////////////////////////////////////////////////

protected:
	graFeedbackHandler* m_handler; // 6656, 832
	bool m_bInWCS; // 6664
	int m_nLastFlushSize; // 6668, 1667
	int m_nAvailableSize;// 6672, 1668
	bool m_bFeedbackNormalsRequired;// 6676
	bool m_bInFeedbackTextures; // 6677 todo, check name
	bool m_bFeedbackTextureRequired; // 6678
private:

	void EvaluateContext(); // Determine capabilities for the context
	void SetState(g3dPrimitiveEnum prim);
	void UnsetState(bool bReset = true);
	// Ensure state variables echo GL state
	void SetColor(const g3dColor&);
	// utility shared by Color and SetObjectId
	// since object id's are encoded as colors
	// this routine helps organize the code
	// so that use of Color or SetObjectId remains
	// mutually exclusive.
	void SetSpecular(const g3dColor& c, GLenum eFace);
	void VertexArrayMethod(OGLFeatureModes e);
	void ResetVertexArrays();
	bool FastMarker(g3dMarkerEnum em);
	bool Blend(int nState);

	oglTranslArray* StartTranslBlock(g3dPrimitiveEnum ePrim, int nCount);
	bool CopyTranslArray(g3dPrimitiveEnum ePrim, int nStart, int nCount);
	bool CopyTranslElements(g3dPrimitiveEnum ePrim, int nCount,
		gdrGLDataEnum eType, void* pIndices);
	static void DeleteTranslBlock(bool bKeepDL = true, gdrDLId* puId = 0);
	// If puId is NULL, delete all transl blocks
	int GetTextureDim() const { return m_textureDim; }
	int GetTextureWidth() const { return m_textureWidth; }
	int m_textureDim; // 6680, 1670
	int m_textureWidth; // 6684, 1671

	oglUtils& m_utils; // 6688, 836
	oglTarget& m_target; // 6696, 837
	oglGlyphServer& m_glyphSrv; // 6704, 838
	oglDisplayListManager& m_displayListMgr;// 6712, 839

	g3dCmpFuncEnum 	m_eAfunc; // 6720, 1680

	g3dXForm	 	m_xformLayerAndModel; // 6724, 1681
	g3dXForm	 	m_xformLayer; // 6788, 1697
	g3dXForm	 	m_xformModel; // 6852, 1713
	float		m_fLayerScale; // 6916, 1729

	bool		m_bInBegin; // 6920
	g3dPrimitiveEnum m_eBeginPrim; // 6924, 1731

	bool m_bDrawingWires; // 6928

	bool m_bIndexedSketchColors; // 6929
	// If true, the sketch is drawn on the overlay plane and 
	// we use a color palete. Otherwise, sketch is drawn in the
	// normal plane, and we use glColor.
	// This value may change whenever the overlay technique changes
	unsigned int m_aunColorIdxs[4]; // 6932, 1733; 6936, 1734; 6940, 1735; 6944, 1736; 
	// Pixel values to be used on the hardware overlay (if the 
	// previous value is true)
	// 0=Red, 1=Yellow, 2=White, 3=Orange
	bool m_bRestrictSketchToWhite; // 6948
	// If true, the only color that will be used on the overlay
	// plane is white. This is required for blending emulation of
	// the overlay plane
	bool m_bTexturesAllowed; // 6949
	bool m_bPrintTexturesAllowed; // 6950
	unsigned char* m_pTextureBuffer; // 6952, 869
	// From graphicsOptions. False if someone decided that
	// textures are broken in the graphics (or print) driver.
	bool m_bBackfaceCullingAllowed;// 6960
	// From graphicsOptions. False means do not honor requests to
	// enable backface culling. This is just a debug tool.
	bool m_bSWBackfaceCullingAllowed;// 6961
	// software backface culling boolean
	bool m_bVArraysAllowedInDLs;// 6962
	// From graphicsOptions. False if someone decided that vertex
	// arrays are broken only when they are in a display list.
	bool m_bDLsAllowed;// 6963
	// From graphicsOptions. False if someone decided display
	// lists are broken.
	int m_nDynDlLimit; // 6964, 1741, Max primitive to consider for dynamics display list.
	int m_nTranslucencyMode; // 6968, 1742, User speed vs. accuracy request for transl.
	int m_nTranslucencyLayers; // 6972, 1743
	bool m_bPhongShading; // 6976

	bool m_bAntiAliasAllowed;// 6977
	bool m_bAntiAliasLines;// 6978
	bool m_bAntiAliasFacets; // 6979

	bool m_bAntiAliasPushed; // 6980
	bool m_bAntiAliasPushedAllowed; // 6981, m_bAntiAliasAllowed value when pushed
	bool m_bAntiAliasPushedLines; // 6982, m_bAntiAliasLines value when pushed

	int m_nDefinedClipPlanes; // 6984, 1746
	int m_nActiveClipPlanes; // 6988, 1747
	int m_nBeganClipCaps; // 6992, 1748, All clip planes requeted to be capped
	int m_nActiveClipCaps; // 6996, 1749, Front facing clip planes that actually will be capped
	int m_nClipCapsPaused; // 7000, 1750, 0-NotPaused, 1-ClientPaused, 2-InternallyPaused
	g3dVector m_vClipDir[4]; // 7004 - 
	g3dPoint m_ptClipPos[4]; // 7052, Closest point on clip plane to the camera target point

	bool m_abClipWantsCap[4]; // 7116, Is clip plane front facing?

	GLuint m_uBeginLineDL; // 7120, 1780, This DL will be called before drawing lines
	// It hides the current anti-alias state from the
	// user display lists.
	bool m_bLineDLForAA; // 7124, Does m_uBeginLineDL need to be rebuilt?

	float m_fAntiAliasMinWidth; // 7128, 1782
	float m_rMinFontSize; // 7132, 1783
	/* maybe lost
	g3dPoint	 	m_ptMinSel; // 7120, Minimum for selection range
	g3dPoint	 	m_ptMaxSel; // 7136, Maximum for selection range
	*/
	// Are features extensions or internal?
	const OGLFeatureModes m_eAvailableVertexArrayMethod; // 7136, 1784
	OGLFeatureModes m_eCurrentVertexArrayMethod; // 7140, 1785
	const OGLFeatureModes m_ePolygonOffsetMethod; // 7144, 1786

	// Hold depth buffer since we call IsVisible often
	bool	 ReadDepthBuffer();
	GLfloat* m_pfDepthBuffer; // 7152, 894
	int		 m_nDepthBufferSize; // 7160, 1790
	bool	 m_bDepthBufferValid;// 7164
	bool	 m_bDepthBufferLocked;// 7165
	bool	 m_bCreatingDepthBufferToLock;// 7166
	bool	 m_bSkipPrimitive;// 7167

	float	 m_fDepthTileOffsetX; // 7168, 1792
	float	 m_fDepthTileOffsetY;// 7172, 1793
	float	 m_fDepthTileScaleX;// 7176, 1794
	float	 m_fDepthTileScaleY;// 7180, 1795
	int m_nDepthBufferWidth;// 7184, 1796
	int m_nDepthBufferHeight;// 7188, 1797

	int		 m_nIsVisibileCount; // 7192, 1798 How many times was IsVisible called
	bool	 m_bVisibilityCaching; // 7196
	// False means do not read the entire depth buffer at once.
	// Read a pixel from the depth buffer each time IsVisible
	// is called.

	float m_fDepthResolution; // 7200, 1800

	// Controls for applying polygon offset.
	unsigned int m_uPolygonOffsetFlag;// 7204, 1801
	bool m_bRequirePolygonOffsetIfFilled; // 7208
	bool m_bPolygonOffsetEnabled; // 7209 Has polygon offset been enabled?
	float m_fPOSlopeFactor; // 7212, 1803
	float m_fPOConstFactor; // 7216, 1804
	float m_fPrintPOSlopeFactor; // 7220, 1805
	float m_fPrintPOConstFactor; // 7224, 1806
	// These 4 variables are a local copy of the values in 
	// session.graphicsOptions object and are copied here
	// for performance reasons.

	bool m_bPrinting; // 7228
	// Indicates to use print polygon offset factors
	bool m_bPrintSketch; // 7229, This flag is to identify printing sketch.

	void EnablePolygonOffset(); // Used by ApplyPolygonOffset() and SetState()
	void ApplyPolygonOffset();

	unsigned int m_uSelectBuffer[OGL_SELECT_BUFFER_SIZE]; // 7232

	//////////////////////
	// Status of gl State.
	typedef union
	{
		struct GLSettingsControl
		{
			unsigned short bBlend : 1; // 1u
			unsigned short bColor : 1; // 2u
			unsigned short bCullBF : 1; // 4u
			unsigned short bDepth : 1; // 8u
			unsigned short bDither : 1; // 0x10u
			unsigned short bLighting : 1; // 0x20u
			unsigned short bPolygonOffset : 1; // 0x40u
			unsigned short bTwoSidedLighting : 1; // 0x80u
			unsigned short bFacetMode : 1; // 0x100u
			unsigned short bFrontCCW : 1; // 0x200u
		} need;	 // Data
		short override; // Override
	} GLSettingsUnion;
	GLSettingsUnion		m_uGLSettings; // 7360

	// Remember some stuff about contexes to avoid querying them
	enum { m_eCtxMax = 10 };
	struct
	{
		void* ctx; // 0
		float	 fDepthResolution; // 8, 2
		bool	 bCanAntialias; // 12
		bool	 bIsMSOpenGL; // 13
		bool	 bDither; // 14 For low color res. or printing
		float	 fPointGranularity; // 16, 4
		float	 fPointSizeMax; // 20, 5
		float	 fLineWidthMax; // 24, 6
		bool bColorIndex; // 28 Only true for H/W overlay context
		bool bLineDLForAA; // 29
		GLuint uBeginLineDL; // 32, 7
		int nNumStencil; // 36, 8
		oglShader* pShader; // 40, 5
	} m_aCtxList[m_eCtxMax]; // 7368

	g3dColor	 m_sActiveColor; // 7848, 1962; 7852, 1963; 7856, 1964; 7860, 1965
	gdrDLId m_sActiveDL; // 7864, 1966; 7868, 1967; 7872, 1968; 7880, 985
	GLfloat m_afColorBF[4]; // 7888, 1972; 7892, 1973; 7896, 1974;7900, 1975
	GLenum m_eActiveTexDim; // 7904, 1976
	int		 m_nActiveTexture; // 7908, 1977 Negative iff disabled
	int m_nAntiAliasState; // 7912, 1978 0=off, 1=Line, 2=Poly, 4=traslucent
	unsigned short m_bCanAntialias : 1; // 7916 & 1u
	unsigned short m_ucDitherState : 2; // 7916 & 6u 0=off, 1=on, 2=on but turned off
	unsigned short m_ucLightingState : 2; // 7916 & 0x18u 0=off, 1=on, 2=on but turned off
	unsigned short m_bIsMSOpenGL : 1; // 7916 & 0x20u
	unsigned short m_bTwoSidedLighting : 1; // 7916 & 0x40u
	unsigned short m_ucCullBFState : 2; // 7916 & 0x180u 0=off, 1=on, 2=on but turned off
	unsigned short m_bShadeModel : 1; // 7916 & 0x200u
	unsigned short m_bDepthTest : 1; // 7916 & 0x400u
	unsigned short m_bFrontCCW : 1; // 7916 & 0x800u
	unsigned short m_bTranslucency : 1; // 7916 & 0x1000u
	unsigned short m_bColorIndex : 1; // 7916 & 0x2000u, Only true for H/W overlay context
	GLenum	 m_eDistinguishBF; // 7920, 1980

	float	 m_fPointGranularity; // 7924, 1981
	float	 m_fPointSizeMax;// 7928, 1982
	float	 m_fLineWidthMax; // 7932, 1983

	int m_nNumStencil; // 7936, 1984

	gdrFacetModeEnum m_eFacetMode; // 7940

	float m_fTranslucentAlpha; // 7944, 1986 1 is opaque, 0 is transparent, (2 is OFF)

	// Values to control phased (multi-pass) approach for SetObjectId
	unsigned int m_uRedBits;	 // 7948, 1987 Number of bits stored for current pass
	unsigned int m_uGreenBits; // 7952, 1988 Number of bits stored for current pass
	unsigned int m_uBlueBits; // 7956, 1989 Number of bits stored for current pass
	unsigned int m_uAlphaBits; // 7960, 1990 Number of bits stored for current pass
	unsigned int m_uUsableBits; // 7964, 1991 Amount to shift for current pass
	unsigned int m_uShiftBits; // 7968, 1992 Amount to shift for current pass
	bool	 m_bNeedNextPhase; // 7972 False if all IDs satisfied
	OGLFeatureModes m_eActualVertexArrayMethodID; // 7976, 1994 For ID Maps
	OGLFeatureModes m_eActualVertexArrayMethodDL; // 7980, 1995 For DLs

	oglShader* m_pShader; // 7984, 998
	bool m_bShaderActive;// 7992

	// Track some statistics
	oglMetrics m_sMetrics; // 8000
	int m_nMetricsCount; // 8088, 2022

	bool m_bLockLight; // 8092
	bool m_bIsVisibleCheck; // 8093
	bool m_bFlatShading; // 8094

	bool m_bUpdateCamera; // 8100
	g3dCamera m_camera; // 8104
	// These members are used to package transluscent facets and pass
	// them on to a feedback handler. At the end of the rendering,
	// the feedback handler will sort the facets and send them through
	// for rendering.
	g3dPrimitiveEnum m_eTranslPrim; // 8324, 2081
	g3dPoint	 	m_aTranslVerts[4]; // 8328
	g3dVector	 	m_aTranslNorms[5]; // 8392, ; 8404, ; 8416, ; 8428, ; 8440 
	g3dColor		m_aTranslColors[4]; // 8452, 
	float		m_aTranslTex[10]; // 8516, 2129; positions w/up to 2 tex coords each
	int 		m_nTranslNumVerts; // 8556, 2139
	int 		m_nTranslNumTex; // 8560, 2140
	g3dXForm 	m_xTranslXFormP; // 8564, Projection
	g3dXForm 	m_xTranslXFormM; // 8628, Modelview
	g3dXForm 	m_xTranslXFormMV; // 8692, Modelview and model for manual transform or coords
	g3dXForm 	m_xTranslXFormN; // 8756, Normal xform (for m_xTranslXFormMV)
	g3dXForm 	m_xTranslXFormT; // 8820 Texture
	graFeedbackHandlerData* m_pTranslHandler; // 8888,1111
	int			m_nTranslMaxTextures; // 8896, 2224
	int			m_nTranslNumTextures;// 8900, 2225 
	GLuint* m_puTranslTextures; // 8904, 1113
	oglTranslArray* m_pTranslArray;// 8912, 1114

	//////////////////////
	// an auxiliary data structure used to hold the attribute data for
	// graphics entities that are not handled directly in the OpenGL
	// feedback buffer. A tagged union is used to keep this representation
	// compact. However, care must be taken in memory management - 
	// in particular we must be careful about destructor calls on members
	// of the union - therefore a pointer to QString is used to provide
	// more explicit control.
	struct GLFeedbackAttribute
	{
		enum
		{
			pointSizeAttr,
			lineSizeAttr,
			markerSizeAttr,
			depthTestAttr,
			precisionTextAttr,
			textFontAttr,
			lineStyleAttr,
			stringAttr,
			markerAttr,
			xformAttr,
			flatShadingAttr,
			annotationAttr,
			clockwiseAttr,
			normalsAttr,
			textAlignAttr,
			stippleStartAttr,
			stippleEndAttr,
			textureAttr
		} tag; // 0, 0
		union
		{
			float pointSize;
			float lineSize;
			struct { float sizeMM; int minPixels; } markerSize;
			bool depthTest;
			bool precisionText;
			QString* textFont;
			struct { g3dXForm* projectionXForm; g3dXForm* camMdlXForm; } xform;
			g3dLineStyleEnum lineStyle;
			struct { QString* s; g3dPoint* p; g3dColor* c; } string;
			struct { g3dMarker* m; g3dPoint* p; g3dColor* c; } marker;
			bool flatShading;
			bool isAnnotation;
			bool isClockwise;
			bool isNormalNeeded;
			float fTextAngle;
			bool stippleFace;
			int textureDim;
		} u; // 8, 1; 16, 2; 24, 3
		struct GLFeedbackAttribute* next; // 32, 4
	};

	// utilities to manage the feedback attribute list
	GLFeedbackAttribute* PopFeedbackAttribute();
	void AppendFeedbackAttribute(GLFeedbackAttribute*);
	void DeleteFeedbackAttribute(GLFeedbackAttribute*);

	// utility for calculation of string and marker positions in feedback mode
	g3dPoint GetFeedbackPosition(const QString& s, const g3dPoint& p,
		gdrPositionEnum position);
	g3dPoint GetFeedbackPosition(const g3dMarker& m, const g3dPoint& p,
		gdrPositionEnum position);

	// the head and tail of the attribute list
	GLFeedbackAttribute* m_pglFeedbackAttributeHead; // 8920, 1115
	GLFeedbackAttribute* m_pglFeedbackAttributeTail; // 8928, 1116

	// the actual OpenGL feedback buffer
	GLfloat* m_pFeedbackBuffer; // 8936, 1117

	// the current, and initial sizes of the feedback buffer
	int m_nCurFeedbackBufferSz; // 8944, 2236
	int m_nInitFeedbackBufferSz; // 8948, 2237

	// the number of elements in the feedback buffer
	int m_nFeedbackBufferCount; // 8952, 2238

	// the feedback mode flag
	bool m_bAllowTextAngle;// 8956

	float m_fTextAngle; // 8960

	// Feedback Flush mechanism
	typedef struct {
		g3dPoint fVertex; // 8964, 2241; 8968, 2242; 8972, 2243; 8976, 2244
		int	index; // 8980, 2245
		bool bFlush; // 8984
		bool bLineLoop; // 8985
	} FeedbackFlushData;

	FeedbackFlushData m_flushData; // 8960

	void FeedbackFlushDataUpdate(const g3dPoint& v);
	void FeedbackFlushVertexArrayEnd();

	// These methods applicable only to feedback data
	void FacetNormalsNeeded(bool bVertexNormalsNeeded = false);

	bool m_bFeedbackClockwise; // 8988
	bool m_bStippleFace; // 8989

	//////////////////////
	// Hidden
	oglRenderer(const oglRenderer&);
	oglRenderer& operator=(const oglRenderer&);
	int operator==(const oglRenderer&) const;
	int operator!=(const oglRenderer&) const;
};


#endif // #ifdef oglRenderer_h