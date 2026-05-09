/* -*- mode: c++ -*- */
#ifndef smgScene_h
#define smgScene_h

//
// Includes
//

// begin local includes

#include <smgTypes.h>
#include <smgSavedView.h> 
#include <smgCutDict.h>
#include <medScene.h>
#include <g3dTypes.h>
#include <g3dPoint.h>
#include <g3dCamera.h>
#include <g3dSphere.h>
#include <typTypeTag.h>

//
// Forward declarations
//

class smgRBO;
class smgCanvasDO;
class smgCutDict;
class sesCTriadOptions;
class sesCPickGC;
class smgSceneColor;
class smgSceneManagerRole;
class smgSelectionControl;
class smgTriad;
class smgLogo;

class gdrRenderer;

class g3dStudio;
class g3dVector;
class g3dXForm;
class g3dBoundingVolume;

class gruHitList;
class gruViewer;
class modCPickStep;
class modCToolsetStep;

class omuInterfaceObj;
class omuPrimTuple;

template <class T1>
class cowList;
typedef cowList<g3dPoint> g3dListPoint;


//
// Class definition
//


class smgScene : public medScene
{
public:

    smgScene(int vp);
    smgScene(int vp, const QString& layerName, const smgScene&);
    virtual ~smgScene();

    // Type identification (not for messaging)
    virtual typTypeTag      DynTypeId() const;
    static typTypeTag       TypeId();

    ////////////////// Generic Directives
    //
    // These are high level system directives to a
    // scene. 'SetAndDisplayObject' is called to set the object that
    // should be shown in a scene.'Map' is called whenever a scene
    // becomes visible in its associated viewport. 'Unmap' is called
    // when it is no longer visible.  'ExposeVP' requests that a 'Refresh'
    // be scheduled for the viewport.  It is useful to avoid multiple-
    // refreshes for a single command. 'Refresh' requests that the 
    // scene redraw its base graphics (i.e. the principle objects visible 
    // such as a part, etc.). Implementations of refresh can chose between 
    // Drafting the scene (lightweight wireframe  rendering) and Painting 
    // the scene (heavyweight, depth buffered, shaded rendering).
    // 'RefreshOverlay' triggers a traversal for graphics that should be
    // "Sketched". 'DisplayOptionsUpdate' , 'ViewAnnOptionsUpdate' can be 
    // used to keep any cached state in sync. And finally, 'Resize' can be 
    // used to keep certain transforms in sync when the viewport size changes.

    virtual void SetAndDisplayObject(const omuInterfaceObj*);
    virtual void Map();
    virtual void Unmap();
    virtual void ExposeVP();
    virtual void Refresh();
    virtual void RefreshOverlay();
    virtual void DisplayOptionsUpdate();
    virtual void ViewAnnOptionsUpdate(bool bRefresh = true);
    virtual void Resize(float width, float height);

    //////////////////
    // medScene Callbacks. 
    //
    // Renderers are delivered here in a controlled manner. The AnnotateCB
    // callback will be called after any normal plane traversal ('Draft' or
    // 'Paint') so that special graphics can be captured with maximal
    // precision (e.g. Annotation Text).
    //
    // TODO: Should AnnotateCB be any option?

    virtual void SketchCB(gdrRenderer&);
    virtual void DraftCB(gdrRenderer&);
    virtual void PaintCB(gdrRenderer&);
    virtual void RenderCB(gdrRenderer& r, bool bViewDynamicsOn = false);
    virtual void Highlight(gdrRenderer& r);

    //////////////////
    // Viewing control
    //
    // This is the kernel of an interface required for view manipulation.

    virtual void SetCamera(const g3dCamera&);
    virtual void SetCameraNoRefresh(const g3dCamera&);
    virtual void SetExtent(const g3dSphere&);
    virtual void GetCamera(g3dCamera&) const;
    virtual void GetExtent(g3dSphere&) const;

    virtual void SetCameraProjection(g3dProjectionEnum eProjection);
    // Change the projection while attempting to maintain the 
    // scene aspect

// Set the renderer's camera to the current scene camera
    virtual void UseSceneCamera(gdrRenderer& renderer, bool bSetStudio = false);
    void FitVolume(g3dCamera* pCamera, g3dBoundingVolume* pBoundingVolume = NULL);
    void SetAllowFitVolumeForLayer(bool tf) { m_allowFitVol4Lyr = tf; }

    virtual void GetBoundingVolumeWorldCoords(g3dBoundingVolume* pBoundingVolume) const;
    // This method sets the bouding volume passed in with
    // a set of vertexes in world coordinates that define
    // a bounding box enclosing the model
    // 
    // TO DO: The GetExtent method retrieves the scene bounding sphere
    // which might not be the same as the model 'bounding sphere'
    // It is necessary to check whether that scene bounding sphere 
    // can be replaced by a g3dPoint representing the scene center.

// This is used as an hack until the real camera has
// the correct model extents and projection type up to 
// date at all times.
// The camera returned by this method is the one that
// is given to the renderer
    g3dCamera GetModifiedCamera(float r32VPWidth = 0.0) const;

    // api for controlling rotation center
    virtual void setRotationCenter(const g3dPoint& pick, omuPrimTuple& node);
    void clearRotationCenter() { m_bUseRotationCenter = false; }
    bool usingRotationCenter() const { return m_bUseRotationCenter; }
    virtual g3dPoint getRotationCenter() const;

    // helper method for mouse-wheel zoom handling
    virtual bool GetZoomAt(float fXmm, float fYmm, float fPct,
        g3dCamera& cameraStart, g3dCamera& cameraEnd,
        bool bApply, bool bRefresh);

    virtual void SetViewer(gruViewer* = NULL);
    virtual void ResetViewer();
    virtual bool BestFitOverride() { return false; }

    virtual bool ApplySavedView(g3dSavedViewIdEnum eSavedViewId);

    virtual smgSavedView GetAdjustedSavedView(g3dSavedViewIdEnum eSavedViewId) const;
    // Retrieves the saved view, adjusted as appropriate for this scene
    // (the adjustments are necessary if this scene is on a layer of a composite
    // scene)

// Support for layers

    bool IsLayer() const { return m_bIsLayer; }
    virtual void SetLayerState(bool bSetLayer) { m_bIsLayer = bSetLayer; }
    // smgCompositeScene sets this state on its' sub-scene's (layers)
    void GetLayerXForm(g3dXForm& xformLayer, float* pfScale = NULL) const;
    void LayerXForm(g3dBoundingVolume* pBoundingVolume) const;
    void LayerXForm(g3dSphere& extent) const;
    const QString& GetLayerName() const { return m_sLayerName; }
    void ComputeLayerXForm();

    // Support for Viewport Annotations

    void DrawTriad(gdrRenderer& r, float ratio = 0.07f);

	void DrawLogo(gdrRenderer& r);

    // This will draw the image assigned to the viewport background (in any).
    virtual void DrawImage(gdrRenderer& r, bool bBackground = true);

    /// This will draw the movie frame assigned to the viewport (if any).
    /// returns true if the drawing is delayed (image is translucent
    /// while drawTranslucent = false)
    virtual bool DrawMovieFrame(gdrRenderer& r, bool drawTranslucent);
    bool HasMovie() const;

    // These next methods collect the descriptors used in view sharing.

    virtual smgModelSpaceEnum GetModelSpace() const;


    //////////////////
    // Animation Control
    bool IsAnimOn() const { return m_bAnimOn; }
    void ConnectAnim() { m_bAnimOn = true; }
    void DisconnectAnim() { m_bAnimOn = false; m_bDrawMovieOnly = false; }
    bool IsDrawMovieOnly() { return m_bDrawMovieOnly; }
    void DrawMovieOnly(bool drawMovie) { m_bDrawMovieOnly = drawMovie; }
    bool MoviePreview();
    virtual bool FrameInc(int);
    virtual bool FrameDec(int);
    virtual bool Frame(int, float);
    virtual bool SceneInc();
    virtual bool SceneDec();
    virtual void CheckCurrentFrame();

    // end animation callback. Warn scene that animations
    // using play once have ended.
    virtual void AnimationEndCB();
    virtual bool GetAnalysisPeriod(float&, float&) const;
    virtual int GetNumActiveFrames() const;

    //////////////////
    // RBO
    //
    // This is the hook for setting basic rubber banded objects like
    // a drag box. An argument of '0' disables the hook.

    void SetRBO(const smgRBO* r = 0) { m_pRBO = r; }

    //////////////////
    // Query

    bool IsCurrentVP()  const;

    int   GetVP()       const { return m_nVP; }
    float GetVPWidth()  const;
    float GetVPHeight() const;

    gruHitList* GetDSelHitList() { return m_pDSelHitList; }


    //////////////////
    // Media Directives.
    //
    // These are public utility methods available for generating a new
    // graphics frame on a medium. The particular medium (screen, hardcopy
    // or animation) is chosen orthogonal to these utilities (i.e. there is
    // no exposure of media at this level). Most of the time, a module
    // will invoke these methods for purposes of updating the picture in
    // the viewport on a screen.
    //
    // Someone must chose which kind of update is required. Often a 
    // scene derivative will make the decision (between 'Draft' and 'Paint')
    // via an implementation of the virtual 'Refresh' method above.
    //
    // NOTE: There is no need for an 'Annotate' directive.

    virtual void Flush();
    void Sketch();
    void Draft(bool bInDynamics = false, int* mapId = 0);
    void Paint(bool bInDynamics = false, int* mapId = 0);
    void ASelectBox(const g3dPoint bbox[2], g3dApertureTypeEnum);
    void ASelectPolygon(const g3dListPoint&, g3dApertureTypeEnum);
    void DSelectBox(const g3dPoint bbox[2], gruHitList* hl);
    void DSelectBox(const g3dPoint bbox[2], g3dApertureTypeEnum);
    void DSelectPolygon(const g3dListPoint&, g3dApertureTypeEnum);
    void DSelectPolygon(const g3dListPoint&, gruHitList* hl);

    void RenderDrawings(gdrRenderer& renderer, sesCRenderStyleEnm e);
    void RenderDrawings(gdrRenderer& renderer);

    //
    QString GetDGObserverName() const;
    //
    virtual void DeleteDisplayLists() {};

    virtual bool IsTextureRequired() const { return false; }

    virtual smgSceneColor* SceneColor() { return 0; }

    virtual smgSelectionControl* GetSelectionControl();

    smgCutDict& CutDict() { return m_cutDict; }
    const smgCutDict& ConstCutDict() { return m_cutDict; }

    // Pick step interface
    virtual void pickPointStepDone();
    virtual modCPickStep* getPickPointStep(int seq);
    virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);
    virtual modCToolsetStep* getSketchStep(const omuPrimTuple& args, int seq, QString& tempVar);
    virtual void endSketchStep(bool saveEditSketch);

    virtual void SetRigidBodyColor();
protected:

    // Perform any common rendering operations before/after scene drawing
    virtual bool BeginRendering(gdrRenderer&, bool bDrawMovie = false);
    virtual void FinishRendering(gdrRenderer&, bool bDrawMovie = false, int nStage = 0);
    // Stage: 0-All, 1-drawings and images, 2-annotations

    void UpdateCompositeExtent() const;

    ////////////////////////
    // Canvas and General RBO Hook.
    //
    // These are auxiliary objects useful for handling certain interactive
    // graphics requirements such as overlapping canvas annoations (not to
    // be confused with viewport annotations which are module dependent) 
    // as well as simple rubber banded objects like a drag box.
    //
    // If the pointer returned == 0 (NULL), do nothing. Otherwise call the
    // appropriate 'Draw' method on the object.

    const smgRBO* RBO()      const { return m_pRBO; }
    const smgCanvasDO* CanvasDO() const;

    ////////////////////////
    // Read access to the Global Display options for the viewport
    // associated with this scene. These can be read at any time.

    const sesCTriadOptions& GetViewportTriadOptions() const;

    ////////////////////////
    // Read access to the scene descriptors that were previously mapped
    // to the viewport associated with this scene. These should be
    // read upon a Map call and used to facilitate view sharing decisions.
    // Scene descriptors are queried automatically when a scene is unmapped.

    smgModelSpaceEnum GetPreviousSpace() const;
    const g3dCamera& GetPreviousCamera(smgModelSpaceEnum) const;


    ////////////////////////
    // Static Utilities
    //
    // These are helpful for some common high level scene traversal
    // operations.

    static g3dCamera  VPCamera(float width, float height);
    static g3dCamera  MakeParallel(const g3dCamera&);
    static g3dCamera  DefaultCamera(const g3dSphere& extent);
    static const char* DefaultFont();

    const smgSceneManagerRole& GetSceneManagerRole() const { return m_smr; }
    // Provide derived classes read only access to the scene manager role

    gruViewer* m_pgruViewer; // 16, 2
    g3dCamera m_camera; // 24, 3
    g3dSphere m_sphereExtent; // 244
    smgCutDict m_cutDict; // 264

private:
    smgSceneManagerRole& m_smr; // 288, 36

    int m_nVP; // 296, 74
    QString m_sLayerName; // 304,38; 312,39
    bool m_bIsLayer; // 320, 320

    const smgRBO* m_pRBO; // 328, 41
    gruHitList* m_pDSelHitList;// 336, 42

    g3dPoint		  m_rotationCenter; // 344, 86; 348,87; 352,88; 356,89;
    bool                  m_bUseRotationCenter; // 360, 360

    bool                  m_bAnimOn; // 361, 361
    bool                  m_bDrawMovieOnly;// 362, 362
    bool                  m_bDrawingsRendered;// 363, 363

    bool                  m_allowFitVol4Lyr;// 364, 364

    // Hidden
    smgScene(const smgScene&);
    smgScene& operator=(const smgScene&);
    int operator==(const smgScene&) const;
    int operator!=(const smgScene&) const;
};


#endif  // #ifdef smgScene_h

