/* -*- mode: c++ -*- */
#ifndef visKSceneManager_h
#define visKSceneManager_h

//
// Begin local includes
//
#include <smgSceneManager.h>
#include <visCPlotModeCTX.h>
#include <odmScalarSetRange.h>
#include <cowListInt.h>
#include <utlBtreeInt2Ptr.h>

//
// SECTION: Forward declarations
//
class visKScene;
class odpCBasicOptionsCTX;
class odaOdbIntObj;
class omuArguments;
class odmModel;
//
// SECTION: Class definition
//
struct visKPrimVarRange
{
    odmScalarSetRange m_primVarRange;
    float m_animPVarMin; // 96, 24
    float m_animPVarMax; // 100, 25
    bool m_usingActualMin; // 104
    bool m_usingActualMax; // 105
    bool m_isInsigRange; // 106

    QString m_minLyr; // 112, 14; 120, 15
    QString m_maxLyr; // 128, 16; 136, 17

    visKPrimVarRange()
        : m_primVarRange(),
        m_animPVarMin(FLT_MIN),
        m_animPVarMax(FLT_MAX),
        m_usingActualMin(true),
        m_usingActualMax(true),
        m_isInsigRange(false),
        m_minLyr(),
        m_maxLyr()
    {}
    ~visKPrimVarRange()
    {}

    void reset(const visKPrimVarRange& obj, const QString& lyrName);

private:
    visKPrimVarRange(const visKPrimVarRange& copy);
};

class visKSceneManager : public smgSceneManager
{
public:
    visKSceneManager();
    ~visKSceneManager();

    enum visKOptionEnm 
    {
        visK_PLOT_STATE,
        visK_COMMON,
        visK_SUPERIMPOSE,
        visK_CONTOUR,
        visK_SYMBOL,
        visK_ORIENT,
        visK_DISPLAY_BODY,
        visK_FIELD_OUTPUT_PRIM,
        visK_FIELD_OUTPUT_DEFO,
        visK_FIELD_OUTPUT_SYMB
    };


    bool IsAllocated(int vpId, const QString& layerName = "") const;
    // Fetch the default scene for the viewport
    visKScene* Scene(int vpId);   // Asserts that scene of `vpId` is allocated.
    // Fetch the named layer scene for the given viewport
    visKScene* Scene(int vpId, const QString& layerName);
    // if the name is the empty string, then the default scene will be 
    // returned.

    int NumScenes() const { return numScenes; }
    int ViewportId(int sceneId) const;

    // Refresh all viewports
    void Refresh();
    void RefreshOverlay();

    // Method to clean up scenes referencing the specified model
    void CleanupScenes(const QString&, const QString&);

    // Method to remove odm datasets that not in use by any scenes
    void SetDatasetCache(bool deformation, bool primary, bool cutPlane);

    // Method to return list of viewports referring to a model
    cowListInt AssocViewports(const odmModel*) const;

    const visCPlotModeCTX& ConstDefaultPlotModeCTX() const { return defaultPlotModeCTX; }
    void SetDefaultPlotModeCTX(const visCPlotModeCTX& defaultContext);

    void SetDefaultBasicOptionsCTX(const odpCBasicOptionsCTX& defaultContext);

    void updateVPs(int, omuArguments&, visKOptionEnm);
    void updateVPLayers(int, const QString&, omuArguments&, visKOptionEnm, bool checkAvail);
    void updateVPCurLayer(int);

    void synchLayers(int, sesCSynchTypeEnm typeEnm);

    bool linkLayerLegends(int);

protected:
    smgScene* AllocScene(int vpId);
    void FreeScene(int vpId);
    void FreeLayer(int vp, const QString& layerName);

    smgScene* AllocScene(int vpId, const QString& layerName);

    void NewCurrentViewport();

private:
    visKScene** scene; // 40, 5 scenes for default layer
    int* viewport; // 48, 6
    int maxScenes; // 56, 14
    int numScenes; // 60, 15

    // Used to ensure we are not already in the process of allocating a scene.
    // This is possible because of the changes made to the Scene() method
    // in which a scene is allocated if it does not already exist. This would mean
    // that if this method is called while we are allocating the scene, all hell
    // would break loose and we'd end up infinitely allocating scenes.
    bool allocatingScene; // 64

    int prevVP; // 68, 17
    int currVP; // 72, 18

    int Find(int vpId) const;

    // This holds the default settings
    visCPlotModeCTX defaultPlotModeCTX; // 80

    utlBtreeInt2Ptr m_vp2PVarRangeMap; // 4528

    ////////////////
    // Hidden
    visKSceneManager(const visKSceneManager&);
    visKSceneManager& operator=(const visKSceneManager&);
    int operator==(const visKSceneManager&) const;
    int operator!=(const visKSceneManager&) const;
};

#endif  // #ifdef visKSceneManager_h