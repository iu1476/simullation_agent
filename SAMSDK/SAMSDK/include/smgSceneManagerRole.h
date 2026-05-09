/* -*- mode: c++ -*- */
#ifndef smgSceneManagerRole_h
#define smgSceneManagerRole_h

//
// Begin Local Includes
//

#include <omuPrimType.h>

#include <cowMap.h>
#include <cowListString.h>
#include <cowListInt.h>

#include <g3dTypes.h>
#include <g3dCamera.h>
#include <g3dPoint.h>
#include <g3dColorArray.h>
#include <g3dStudio.h>

#include <gdrImage.h>

#include <sesCCompassOptions.h>
#include <sesCGraphicsOptions.h>
#include <sesCTriadOptions.h>
#include <sesCViewAnnCTX.h>

#include <smgLayer.h>
#include <smgLayerRepository.h>
#include <smgSavedView.h>
#include <smgTypes.h>

//
// Forward Declarations
//
class QString;
class medMonitor;
class medPrinter;
class medCanvasDO;

class smgSceneManager;
class smgScene;
class smgCanvasDO;
class omuInterfaceObj;
class gdrRenderer;

COWMAP_ITER_DECL(QString, g3dCamera, ObjViewMap)
COWMAP_ITER_DECL(int, ObjViewMap, Vp2ObjViewMap)

// The following declaration is for an additional cow list since we chose
// to use the cowKeys and cowValues methods in a class template rather then
// as function templates.
COWLIST_DECL(ObjViewMap, ObjViewMaLST);


// KK add a saved view structure to smgViewport for use with reset
// and redo


//
// Class definition
//

class smgSceneManagerRole
{
public:
    smgSceneManagerRole();
    ~smgSceneManagerRole();

    //
    // Message methods for this role.
    //
    void Initialize();        // Initialiaze the role.

    //////////////////////
    // Get the singleton
    static smgSceneManagerRole& TheSceneManagerRole();

    //////////////////////
    // Set the medMonitor and medPrinter (used for drawing).
    void SetMonitor(medMonitor*);
    void SetPrintHandler(medPrinter*);

    //////////////////////
    // Add and remove a scene manager. The name
    // passed in should be the (python) type name displayable object
    // that the scenemanger deals with. The setDisplayedObject command
    // relies on the fact that the sceneManager is registered with the
    // same name as will be returned from the typeName() on the
    // Interface Object of the displayed object.
    //
    // DNOTE: WARNING: This infrastructre component does NOT own the 
    //                 smgSceneManager instance.
    void AddSceneManager(omuPrimType name, smgSceneManager*);
    void RemoveSceneManager(omuPrimType name);
    smgSceneManager* GetSceneManager(omuPrimType name);

    //////////////////////
    // CanvasDO
    void SetCanvasDO(int vp, const smgCanvasDO* = 0);
    const smgCanvasDO* GetCanvasDO(int vp) const;

    //////////////////////
    // High level scene mapping
    void SetWidth(float w) { m_fCurWidth = w; }
    void SetHeight(float h) { m_fCurHeight = h; }
    void Map(omuPrimType name, int vp);
    void Map(omuObjectToDisplayTypeEnm name, int vp);
    void Delete(int vp);
    void Reset(int vp);
    void Refresh(int vp);
    void RefreshOverlay(int vp);
    void Resize(int vp);
    void ExposeVP(int vp);
    void Flush();

    ///////////////////////////
    // Layers
    smgLayerRepository& GetLayers() { return layers; }
    const smgLayerRepository& ConstGetLayers() const { return layers; }
    smgLayer& GetDefaultLayer(int vp);
    const smgLayer& ConstGetDefaultLayer(int vp) const;
    void SetTypeToDisplay(omuPrimType name,
        int vp, const QString& layer);
    void SetTypeToDisplay(omuObjectToDisplayTypeEnm name,
        int vp, const QString& layer);

    void SetVisibleLayers(int vp, cowListString layers, bool checkOrder);
    const cowListString& GetVisibleLayers(int vp) const;
    void SetCurrentLayer(int vp, QString layerName);
    QString GetCurrentLayer(int vp, bool activeOnly = true) const;
    void SetLayerOffsetFactor(int vp, float fFactor);
    float GetLayerOffsetFactor(int vp) const;
    void SetDisplayMode(int vp, sesCDisplayModeEnm eMode);
    sesCDisplayModeEnm GetDisplayMode(int vp) const;
    void SetViewManipMode(int vp, sesCViewManipEnm eMode);
    sesCViewManipEnm GetViewManipMode(int vp) const;
    QString GetViewManipLayer(int vp) const;
    void SetPlotStateMode(int vp, sesCViewManipEnm eMode);
    sesCViewManipEnm GetPlotStateMode(int vp) const;
    QString GetPlotStateLayer(int vp) const;
    void SetPlotOptionsMode(int vp, sesCViewManipEnm eMode);
    sesCViewManipEnm GetPlotOptionsMode(int vp) const;
    QString GetPlotOptionsLayer(int vp) const;
    void SetAnimationMode(int vp, sesCViewManipEnm eMode);
    sesCViewManipEnm GetAnimationMode(int vp) const;
    QString GetAnimationLayer(int vp) const;
    void SetFieldOutputMode(int vp, sesCViewManipEnm eMode);
    sesCViewManipEnm GetFieldOutputMode(int vp) const;
    QString GetFieldOutputLayer(int vp) const;

    void ConstructLayer(int vp, const QString& layerName,
        const QString& copyViewLayerName);
    void DeleteLayer(int vp, const QString& layerName);
    void DeleteLayers(int vp);
    void MoveLayerUp(int vp, const QString& layerName);
    void MoveLayerDown(int vp, const QString& layerName);

    //////////////////////
    // High level media mode
    void Print() { m_eMediaMode = print; }
    void Display() { m_eMediaMode = display; }
    bool IsPrinting() { return (m_eMediaMode == print); }


    //////////////////////
    // Standard interface for the use of interface objects
    // newObject == false indicates exisitng object has been modified
    void UpdateDisplay(smgPrimaryObjectType,
        bool refitView = true,
        bool resetView = true);

    void DeletingModel(const QString& modelName,
        const QString& newModelName);
    void Refresh();
    void RefreshOverlay();

    //////////////////////
    // Directives to Media
    void  Sketch(int vp);
    void  Draft(int vp, int* mapId = 0, bool bInDynamics = false);
    void  Draft(const medCanvasDO* cdo);
    void  Paint(int vp, int* mapId = 0, bool bInDynamics = false);
    void  ASelectBox(smgScene*, const g3dPoint[2], g3dApertureTypeEnum);
    void  DSelectBox(smgScene*, const g3dPoint[2], g3dApertureTypeEnum);
    void  ASelectPolygon(smgScene*, const g3dListPoint&, g3dApertureTypeEnum);
    void  DSelectPolygon(smgScene*, const g3dListPoint&, g3dApertureTypeEnum);
    float GetVPWidth(int vp) const;
    float GetVPHeight(int vp) const;
    void  SetAmbiguousCursor(bool ambiguous);
    float GetPixelAspectRatio() const { return m_fPixelAspectRatio; }
    uint  Query(int nVisMapID, int nX, int nY, int nRange = 0);
    uint  Query(int nVisMapID, float fX, float fY, float fRange = 0.f);
    void  Release(int* pnVisMapID);


    //////////////////////
    // Read Previous View descriptors,etc.
    smgModelSpaceEnum GetPreviousSpace(int vp) const;
    const g3dCamera& GetPreviousCamera(int vp, smgModelSpaceEnum) const;

    //////////////////////
    // Current Viewport state
    void SetCurrentViewport(int);
    int  GetCurrentViewport() const { return m_nCurVP; }

    smgScene* getScenePtr(int) const;
    smgScene* getScenePtr(int, const QString& layerName);
    void UpdateCompositeExtent(int);

    cowListInt GetAnimatedViewports(bool currentLayerOnly = true);
    //////////////////////
    // Save scenes for reset and redo
    void GetPreviousViewportView(int nViewportId, g3dCamera&);
    void GetNextViewportView(int nViewportId, g3dCamera&);
    void SaveCurrentViewportView(int nViewportId, g3dCamera& camera,
        bool bRemoveOthers = false);
    // These are the per viewport views that allow the user to move
    // back and forward within the list of views he has specified

//////////////////////
// Save and Restore User Views
    bool  IsSavedView(g3dSavedViewIdEnum eId) const
    {
        return m_aSavedViews[eId].IsValid();
    }
    // returns true if the specified view has been saved
    // false otherwise
    const smgSavedView& GetSavedView(g3dSavedViewIdEnum eId) const
    {
        return m_aSavedViews[eId];
    }
    // Returns the smgSavedView with the specified id (these are the 
    // session based views, not viewport based views)
    void SetSavedView(g3dSavedViewIdEnum eSavedViewId, const g3dCamera&, bool bAutoFitAfterRotate);

    omuPrimType GetSceneManagerName(int vpIdx, const QString& layerName);
    enum { userViewMax = 15, viewMax = 8 };


    bool GetDefaultViewportLayerCamera(int nViewportId, g3dCamera* const) const;
    // Copies the camera on the default layer of the specified viewport into the 
    // variable pointed to by the second argument.

    omuPrimType GetSceneManagerName(int vpIdx);

    //////////////////////
    // Single VP support in View Manipulation Click types
    int GetNumViewports() const { return m_nViewportCount; };

    int GetSingleViewportID() const { return m_pTableVP[0]->vp; };

public:

    //////////////////////
    // Manage user drawing objects
    bool AddDrawings(int vp, cowListString& drawings);
    bool RemoveDrawings(int vp, cowListString& drawings);
    const cowListString& ConstGetDrawings(int vp) const;
    void RenderDrawings(int vp, gdrRenderer& renderer) const;
    // Expose all viewports showing these drawing
    void ExposeDrawings(cowListString& drawings);
    void AddDrawingsToRange(int vp, g3dBoundingVolume& boundingVol) const;


    //////////////////////////////////////////
    // set the viewAnn, and Display options
    void  SetViewAnnCTX(int vp, sesCViewAnnCTX& context, bool bRefresh = true);
    void  SetDefaultViewAnnCTX(sesCViewAnnCTX& context);

    void  SetDefaultGraphicsOptions(const sesCGraphicsOptions& graphicsOptions)
    {
        m_DefaultGraphicsOptions = graphicsOptions;
    }
    void  SetCurrentGraphicsOptions(const sesCGraphicsOptions&);

    void  SetCompassOptions(int nViewportId, const sesCCompassOptions&);
    void  SetDefaultCompassOptions(const sesCCompassOptions& ref)
    {
        m_DefaultCompassOptions = ref;
    }

    void  SetDefaultLightOptions(const g3dStudio& ref) { m_DefaultLightOptions = ref; }
    void  SetViewportLightOptions(int nViewportId, const g3dStudio& ref);

    void  SetDefaultTriadOptions(const sesCTriadOptions&);
    void  SetViewportTriadOptions(int nViewportId, const sesCTriadOptions&);

    void  SetDefaultImageOptions(const gdrImage& ref) { m_DefaultImageOptions = ref; }
    void  SetViewportImageOptions(int nViewportId, const gdrImage&);

    void  SetDefaultMovieOptions(const gdrImage& ref) { m_DefaultMovieOptions = ref; }
    void  SetViewportMovieOptions(int nViewportId, const gdrImage&);
    void  SetPreviewMovieOptions(const gdrImage& movieOptions)
    {
        m_PreviewMovieOptions = movieOptions;
    }
    void  SetPreviewMovieOnly(bool movieOnly)
    {
        m_bPreviewMovieOnly = movieOnly;
    }

    //////////////////////////////////////////
    // get the viewAnn, and Display options
    const sesCViewAnnCTX& ConstGetViewAnnCTX(int vp)     const;
    const sesCViewAnnCTX& ConstGetDefaultViewAnnCTX()      const;

    sesCCompassOptions& GetCompassOptions(int vp);
    const sesCCompassOptions& ConstGetCompassOptions(int vp)   const;
    const sesCCompassOptions& ConstGetDefaultCompassOptions()  const
    {
        return m_DefaultCompassOptions;
    }

    const sesCGraphicsOptions& ConstGetCurrentGraphicsOptions() const;
    const sesCGraphicsOptions& ConstGetDefaultGraphicsOptions() const
    {
        return m_DefaultGraphicsOptions;
    }

    const g3dStudio& ConstGetViewportLightOptions(int vp) const;
    // WARNING: Calling this will break the link with the default options!
    //          It is only available for compatibility with old test scripts.
    g3dStudio& GetViewportLightOptions(int vp, bool bBreakFromDefault = true);
    const g3dStudio& ConstGetDefaultLightOptions() const { return m_DefaultLightOptions; }
    g3dStudio& GetDefaultLightOptions() { return m_DefaultLightOptions; }

    const sesCTriadOptions& ConstGetViewportTriadOptions(int vp) const;
    const sesCTriadOptions& ConstGetDefaultTriadOptions()          const
    {
        return m_DefaultTriadOptions;
    }

    const gdrImage& ConstGetViewportImageOptions(int vp) const;
    const gdrImage& ConstGetDefaultImageOptions()          const
    {
        return m_DefaultImageOptions;
    }

    const gdrImage& ConstGetViewportMovieOptions(int vp) const;
    const gdrImage& ConstGetDefaultMovieOptions()          const
    {
        return m_DefaultMovieOptions;
    }
    gdrImage& GetViewportMovieOptions(int vp);
    const gdrImage& ConstGetPreviewMovieOptions() const
    {
        return m_PreviewMovieOptions;
    }
    gdrImage& GetPreviewMovieOptions()
    {
        return m_PreviewMovieOptions;
    }
    bool PreviewMovieOnly() const
    {
        return m_bPreviewMovieOnly;
    }
    //////////////////////////////////////////
    // maintain the primary object view map

    void SetObjView(const QString& obj, g3dCamera& view, int vid);
    void ResetObjView(const QString&, const QString&);

    bool ObjHasView(const QString& obj, int vid) const;

    //  Make sure to check  ObjHasView first
    const g3dCamera& GetObjView(const QString& obj, int vid)
    {
        return m_vp2ObjViewMap.ConstGet(vid).ConstGet(obj);
    }

    void RemoveObjView(const QString& obj);

    void RenameModel(const QString&, const QString&);

    void NewObjViewMap();

    void OldCameraUsage(bool bUseOldCamera = true) { m_bUseOldCamera = bUseOldCamera; }
    bool UseOldCamera() { return m_bUseOldCamera; }

    void UpdateShowCamera(int vid, g3dCamera& camera);
    const g3dCamera* GetShowCamera(int vid,   // ID of VP drawing the frustum(s)
        int& idx,  // IN: Start index for search  OUT: index where found
        g3dColor&) const; // OUT: Color to use
    bool SetShowFrustum(int vidDrawn,     // VP that having its' frustum drawn
        int vidDrawing);  // VP drawing the frustum 
    int  GetShowFrustum(int vidDrawn);    // VP drawn.  Returns VP drawing the frustum

    enum { viewMaxInternal = (viewMax + 1) };

    const g3dColorArray* ConstColor() const { return &m_colorArray; }
    g3dColorArray* Color() { return &m_colorArray; }

    unsigned int CheckColor(g3dColor col) { return m_colorArray.CheckColor(col); }

    void GetColor(unsigned int colorId, float& r, float& g, float& b)
    {
        m_colorArray.GetColor(colorId, r, g, b);
    }
    g3dColor GetColor(unsigned int colorId) { return m_colorArray.GetColor(colorId); }
    unsigned int Color(unsigned int colorId) const { return m_colorArray.Color(colorId); }

    int  GetViewportIdByIndex(int nIdx);
    bool IsViewportLinked(int vp) const;
    void SetViewportLinked(int vp, bool bLinked);

    bool FirstLinkedViewport(int& vp, smgScene** ppScene = 0, bool bLayerOK = true, bool bRequireVM = true);
    // Input 'vp' identifies type of view (XYPlot or not) to accept
    bool NextLinkedViewport(int& vp, smgScene** ppScene = 0, bool bLayerOK = true);

    void PurgeDisplayLists();// easy accesse to gdr method

private:

    void ClearViewportViews(int nViewportId) const;

    static smgSceneManagerRole* theSceneManagerRole;

    enum { display = 0, print } m_eMediaMode; // 0, 0
    medMonitor* m_pMonitor; // 8, 1
    medPrinter* m_pPrinter; // 16, 2

    float                m_fCurWidth; // 24, 6
    float                m_fCurHeight; // 28, 7

    g3dStudio           m_DefaultLightOptions;  // 32

    sesCGraphicsOptions m_DefaultGraphicsOptions; // 824

    sesCCompassOptions  m_DefaultCompassOptions; // 1000

    sesCTriadOptions    m_DefaultTriadOptions; // 1016

    sesCViewAnnCTX      m_DefaultViewAnnCTX; // 1096

    gdrImage            m_DefaultImageOptions; // 1344

    gdrImage            m_DefaultMovieOptions; // 1432
    gdrImage            m_PreviewMovieOptions; // 1520
    bool                 m_bPreviewMovieOnly; // 1608

    ////////////////////////////
    // Fixed size table of entries

    struct SMEntry
    {
        omuObjectToDisplayTypeEnm name;
        smgSceneManager* sm;
    };

    struct smgViewport
    {
        int                     vp; // 0
        float                   width; // 4
        float                   height; // 8
        smgLayer               defaultLayer; // 16
        cowListString          visibleLayers; // 144
        QString              currentLayer; // 176, 22; 184, 23
        sesCViewManipEnm       viewManipMode; // 192, 48
        sesCViewManipEnm       plotStateMode; // 196, 49
        sesCViewManipEnm       plotOptionsMode; // 200, 50
        sesCViewManipEnm       animationMode; // 204, 51
        sesCViewManipEnm       fieldOutputMode; // 208, 52
        float                   layerOffsetFactor; // 212, 53
        const smgCanvasDO* canvasDO; // 216, 27
        smgModelSpaceEnum      prevSpace; // 224, 56
        g3dCamera              prevCamera[smgNumSpaces]; // 228
        int                     nextSaveSlot; // 1108, 277
        int                     nextRedoSlot; // 1112, 278
        smgSavedView           saveQ[viewMaxInternal]; // 1116
        smgSavedView           redoQ[viewMaxInternal]; // 3132
        sesCViewAnnCTX         viewAnnCTX; // 5152
        g3dStudio* pLightOptions; // 5400, 675
        gdrImage* pImageOptions; // 5408, 676
        gdrImage* pMovieOptions; // 5416 , 677
        cowListString          drawings; // 5424
        sesCCompassOptions     compassOptions; // 5456

        int                     showCameraVP;  // 5468
        g3dCamera              showCamera; // 5472
        bool                    applyLinkedCommand;
    };

    void CopyAnnotationOptions(smgViewport* destVP, const smgViewport& srcVP) const;

    SMEntry* m_pTableSM; // 1616, 202
    int             m_nNumSM; // 1624, 406
    int             m_nMaxSM; // 1628, 407

    smgViewport** m_pTableVP; // 1632, 204
    int             m_nViewportCount; // 1640, 410
    int             m_nMaxVP; // 1644, 411
    int             m_nCurVP; // 1648, 412
    float           m_fPixelAspectRatio; // 1652, 413

    int             FindSM(omuObjectToDisplayTypeEnm  name) const;
    smgViewport* FindVP(int vp, int* pIdx = NULL) const;
    int             viewModIdx(int i) const;

    smgSavedView   m_aSavedViews[userViewMax]; // 1656, 

    smgLayerRepository layers; // map<vpid, map<name,layer>>. // 4120

    Vp2ObjViewMap   m_vp2ObjViewMap; // 4144
    void            RemoveModel(const QString&);

    bool            m_bUseOldCamera; // 4168

    g3dColorArray  m_colorArray; // 4176, 522

    int             m_nLinkVpIdx; // 4200, 1050
    bool            m_bLinkXYOnly; // 4204
};

#endif  // #ifdef smgSceneManagerRole_h