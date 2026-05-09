#ifndef fmdOGLCtx_h
#define fmdOGLCtx_h

//
// Includes
//

// begin local includes

#include <fmdContext.h>

#include <g3dColor.h>
#include <oglUtils.h>
#include <fmdMonitor.h>
#include <fmdViewport.h>

#include <qopengl.h>
#include <qopenglext.h>
#include <qstackedwidget.h>
#include <omuPrimTuple.h>
//
// Forward declarations
//

class sesCGraphicsOptions;

class fmdGLXGlyphServer;
class fmdPrinter;

class oglTarget;
class oglRenderer;
class oglDisplayListManager;
class oglASelector;
class oglPipeline;
class oglClipper;

class fmdGLImage;
class fmdGLVisual;
class fmdGLContext;

class QApplication;

class sw_Plot2dInterface;
//
// Class definition
//


class fmdOGLCtx : public QObject, public fmdContext
{
	// DNOTE: The fmdPrinter class is now also a friend of this context
	friend class fmdPrinter;

	Q_OBJECT
public:

	fmdOGLCtx(QApplication* pAppContext, bool bAttachedToGui);
	~fmdOGLCtx();

	bool AllocateGraphicsStartupResources(const sesCGraphicsOptions& rDefaultGraphicsOptions);
	bool AllocateResources(const sesCGraphicsOptions& rDefaultGraphicsOptions);

	fmdPrinter* AllocPrinter();

	virtual void SetGraphicsOptions(const sesCGraphicsOptions&);

	virtual fmdGraphicsInfo* GetGraphicsInfo();

	// support the management of the open gl context used for print
	fmdGLImage* InitializePrintCtx(int nWidth = 0, int nHeight = 0, bool bForFeedback = false, fmdGLContext* pCtx = 0, fmdWindow pWin = 0);
	void FinalizePrintCtx();

	// support the management of an open gl context for a printer
	bool InitializeEmf(const char* psFilename, int nWidthPixels, int nHeightPixels);
	void FinalizeEmf();
	bool InitializePrinter(void* hdcPrinter);
	void FinalizePrinter();

public slots:
	void onExposeTimeout();

private:

	// The Resources

	bool SelectBestOverlayType();
	// Call this method to set the best overlay type, based on the 
	// graphicsOptions and on the allocated resources

	void SetOverlayPalette(fmdViewport* pVP = 0);

	bool SetOverlayContext(fmdViewport* pVP, fmdGLContext** ppActiveContext);

	bool DoNeedSwap();
	// Does data returned by glReadPixels need to correct for
	// endian differences between the client and server?
	void ComputeInitialGraphicsOptions();
	// Determine the initial graphics options given the allocated
	// resources

	void GetOpenGLRendererMethods(OGLFeatureModes* pPolygonOffsetMethod, OGLFeatureModes* pVertexArraysMethod);
	// Determines the Polygon Offset and Vertex Array methods
	// that will be used with the GLX context.
	// NOTE:
	// Retrieves the information from the GLX|WGL context

	fmdGLVisual* m_pDBVisual;	 // 408, 51 Visual for double-buffered context
	fmdGLVisual* m_pIVisual;	 // 416, 52 Visual for image context
	fmdGLVisual* m_pFVisual;	 // 424, 53 Visual for feedback context
	fmdGLContext* m_pDBContext;	 // 432, 54 Double-buffered OpenGL context
	fmdGLContext* m_pIContext;	 // 440, 55 Image OpenGL Context
	fmdGLContext* m_pFContext;	 // 448, 56 Image OpenGL Context
	/* todo
	void*	m_hdcPrinter; // 456, 57
	void*	m_hdcMetafile; // 464, 58
	HGLRC m_hrcPrinter; // 472, 59
	*/
	bool m_bDisplayOnSun; // 480
	bool m_bUsingMesa; // 481
	bool m_bDBisDoubleBuffered; // 482

	bool m_bPrinting;  // 483, Set to true during print operations
	bool m_bBackfaceCullingOnForPrinting; // 484

	bool m_bLockCurrentGLXContext; // 485
	// Set to true during 'atomic' drawing operations 
	// so that asynchronous events (like timeouts) do 
	// not change the OpenGL context in the middle of
	// such operatins; 

	bool    m_bClearedOV; // 486
	bool    m_bTiming; // 487

	fmdGLImage* m_pImage;  // 488, 61 The image used for printing
	fmdGLImage* m_pFImage; // 496, 62 The image used for feedback printing
	fmdGLImage* m_pActiveImage; // 504, 63
	int m_nRealImageWidth;  // 512, 128 If 0, image knows it's correct size
	int m_nRealImageHeight; // 516, 129 If 0, image knows it's correct size

	fmdWindow m_wndDrawBufferDisplayLists; // 520, 65// used for Display List Management needs

	fmdGraphicsInfo* m_pfmdGraphicsInfo; // 528, 66
	oglTarget* m_poglTarget; // 536, 67
	fmdGLXGlyphServer* m_pfmdGLXGlyphServer; // 544, 68
	oglRenderer* m_poglRenderer; // 552, 69
	oglASelector* m_poglASelector; // 560, 70
	oglPipeline* m_poglPipeline; // 568, 71
	oglClipper* m_poglClipper; // 576, 72
	oglDisplayListManager& m_oglDisplayListMgr; // 584, 73

	bool m_bBackBufferImageIsValid; // 592, 'true' if emulating overlays and back buffer
									// contains a copy of the correct GL_COLOR
					// values last Draft'ed or Paint'ed

	////////////////////
	// Methods

	// Release allocated resources
	void ReleaseResources();

	// Aquire & ReleaseResources invoked methods
	bool AllocateVisuals();
	// allocates the OpenGL visuals needed by this driver
	// returns true if successfully allocates enough visuals
	// false otherwise
	// (also sets m_bEmulateOverlayPlane)
	// This calls AllocatePrintVisuals()
	void ReleaseVisuals();
	// releases all OpenGL allocated visuals
	// This calls ReleasePrintVisuals()
	bool AllocatePrintVisuals(uint uOptions);
	// allocate print visual only
	void ReleasePrintVisuals();
	// release print visual only

	bool CheckPrintSetup();

	bool CreateSetOfWindows(
		ParentWindow wndParent,
		fmdViewport* vpOwner,
		unsigned int uWidth,
		unsigned int uHeight,
		fmdWindow* pwndDrawBuffer
	);
	// Creates a set of windows needed for a viewport
	// If there are no overlay visuals this set is composed
	// of only one double buffer window
	// if there are overlay visuals this set includes one
	// overlay window and one double buffered window.
	// The method returns true and the window handles if it can 
	// create all the windows; otherwise it returns false;
	// The window handles of non-created windows are always set 
	// to None;
	// The caller is responsible for releasing the created windows
	// with XDestroyWindow!
	void DestroyWindow(fmdWindow* pwnd);
	// Destroys the window if its handle is not None
	// and sets the handle to None

	WId CreateVP(int nViewportId);
	void CreateCurve(int nVPid, omuPrimTuple plotData, QString title, QString xLabel, QString yLabel, bool isLog);
	void ClearCurve(int nVPid);
	void SetVPStack(int nVPid, int stackId);
	void Parent(WId nParent);
	void SetVPHandle(int nVPid, WId wndViewport);
	void RebindVP(int nVPid);
	void DeleteVP(int nVPid);
	bool ExposeVP(int nVPid, bool bAsDynamic = false, bool bOverlayOnly = false);
	bool ExposeVP(int nVPid, bool bAsDynamic, bool bOverlayOnly, int nDelayMS);

	bool IsVPVisible(fmdViewport* pVP);

	void Draft(
		int,
		medScene&,
		int* pnVisMapID = NULL,
		int nVisMapFlags = 0
	);
	void Paint(
		int,
		medScene&,
		int* pnVisMapID = NULL,
		int nVisMapFlags = 0
	);
	void Sketch(int, medScene&);
	void ASelect(int, medScene&);
	void DSelect(int, medScene&);

	void DumpDisplayLists();

	void OGLSketch(fmdViewport*, medScene&, bool bInDynamics, bool bCalledFromOGLRender);
	void OGLRenderIdMap(uint uRenderMode, fmdViewport*, medScene&, int* pnVisMapID, int nFlags);
	void OGLRender(uint uRenderMode, fmdViewport*, medScene&, int nFlags);
	void OGLSelect(fmdViewport*);	// Disabled

	// Hidden

	fmdOGLCtx(const fmdOGLCtx&);
	fmdOGLCtx& operator=(const fmdOGLCtx&);
	int operator==(const fmdOGLCtx&) const;
	int operator!=(const fmdOGLCtx&) const;
};
///////////////////////////////////////////////////////////////////////
#endif  // #ifdef fmdOGLCtx_h