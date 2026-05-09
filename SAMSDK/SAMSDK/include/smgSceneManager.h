/* -*- mode: c++ -*- */
#ifndef smgSceneManager_h
#define smgSceneManager_h


//
// Includes
//

// begin local includes

#include <smgTypes.h>
#include <smgLayerRepository.h>

//
// Forward declarations
//

class smgScene;
class QString;

//
// Class definition
//

#ifndef SMG_SCENE_INC
#define SMG_SCENE_INC 15
#endif


class smgSceneManager
{
    friend class smgSceneManagerRole;

public:

    smgSceneManager();
    virtual ~smgSceneManager();

    int GetCurrentViewport() const { return m_nCurVP; }

    ////////////////////////////////////////////////////////////////////////////
    // Standard interface for all scene-managers
    //
    virtual void Update(smgPrimaryObjectType,
        bool refitView,
        bool resetView) {} // update model data
    virtual void DeletingModel(
        const QString& modelName,
        const QString& newModelName) {}
    virtual void Refresh() {}
    virtual void RefreshOverlay() {}
    virtual void Flush() {}

    // To be obsoleted
    virtual void UpdateDisplay() {} // update model data

    virtual smgScene* AllocScene(int vp) = 0;

protected:

    ////////////////////////
    // High level directives
    //
    // DNOTE: The SceneManagerRole will call these methods when necessary
    //
    // DNOTE: WARNING: The SceneManagerRole does not own the smg_Scene
    //                 returned. It will only use it (thus the 'Free' method.
    //                 Derivatives are responsible for tracking their
    //                 currently allocated scenes.
    virtual smgScene* AllocScene(int vp, const QString& layerName) = 0;
    virtual void FreeScene(int vp) = 0;
    virtual void FreeLayer(int vp, const QString& layerName);

    // Current Viewport "Callback"
    virtual void NewCurrentViewport() {}


    virtual void DeleteLayers();

    smgLayerRepository layers; // 8 scenes used in the layers for each vp.

private:

    void SetCurrentViewport(int vp) { m_nCurVP = vp; NewCurrentViewport(); }
    int m_nCurVP; // 32, 8

    //////////////////
    // Hidden
    smgSceneManager(const smgSceneManager&);
    smgSceneManager& operator=(const smgSceneManager&);
    int operator==(const smgSceneManager&) const;
    int operator!=(const smgSceneManager&) const;
};

#endif  // #ifdef smg_SceneManager_h