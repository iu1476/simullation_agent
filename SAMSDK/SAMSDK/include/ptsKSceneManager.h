/* -*- mode: c++ -*- */
#ifndef ptsKSceneManager_h
#define ptsKSceneManager_h

//
// Includes
//

// begin local includes

#include <smgSceneManager.h>

#include <cowList.h>
#include <cowArrayCOW.h>

//
// Forward declarations
//

class ptsKScene;
class g3dCamera;

// List used for registration of geom editors
class gdyGeomEditor;
COWARRAYCOW2_DECL(gdyGeomEditor, cowVirtual);
COWLIST_DECL(gdyGeomEditorCOW, ptsKListGeomEditor);

//
// Class definition
//
class ptsKSceneManager : public smgSceneManager
{
public:

    // Access, Destructor
    ~ptsKSceneManager();
    static ptsKSceneManager* TheInstance(); // Get the singleton instance 

    static void Finalize();

protected:

    smgScene* AllocScene(int vp);
    void FreeScene(int vp);

    smgScene* AllocScene(int vpId, const QString& layerName);

    // virtual from smgSceneManager
    void NewCurrentViewport();

public:

    ptsKScene* GetNthScene(int n, QString layerName = "");
    int Find(int vp) const;

    //////////////////////////////////////////////////////////////////////////
    // Virtuals from smgSceneManager
    //
    void Refresh();
    void RefreshOverlay();
    void UpdateDisplay();
    void Update(smgPrimaryObjectType, bool refitView, bool resetView);
    void DeletingModel(const QString& modelName,
        const QString& newModelName);
    void UpdateTimestamp();

    //////////////////////////////////////////////////////////////////////////
    // Module specific functions
    //
    void SetCamera(const g3dCamera& c);
    void RefreshScene(int vp); // Refresh single scene
    void UpdateSceneDisplay(int vp);
    void Flush();

    // Registration mechanism to support "extendable" scenes.
    void RegisterGeomEditor(const gdyGeomEditor&);

private:

    ptsKScene** scene; // 40, 5
    int* viewport; // 48, 6
    int             maxScenes; // 56, 14
    int		    numScenes; // 60, 15
    ptsKListGeomEditor registration_table; // 64

    // Private constructor
    ptsKSceneManager();
    static ptsKSceneManager* theInstance;

    //////////////////
    // Hidden
    ptsKSceneManager(const ptsKSceneManager&);
    ptsKSceneManager& operator=(const ptsKSceneManager&);
    int operator==(const ptsKSceneManager&) const;
    int operator!=(const ptsKSceneManager&) const;
};

#endif  // #ifdef ptsKSceneManager_h