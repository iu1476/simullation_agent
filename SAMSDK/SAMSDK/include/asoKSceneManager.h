// asoKSceneManager.h
// Copied and modified from old asoKSceneManager.h

#ifndef asoKSceneManager_h
#define asoKSceneManager_h

// begin local includes

#include <ftrPrimaryObjShortcut.h>
#include <omiSingleton.h>
#include <smgSceneManager.h>
#include <omuTablePtr.h>
#include <cowList.h>
#include <cowArrayCOW.h>

class asoKScene;

// List used for registration of geom editors
class gdyGeomEditor;
COWARRAYCOW2_DECL(gdyGeomEditor, cowVirtual)
COWLIST_ITER_DECL(gdyGeomEditorCOW, asoKListGeomEditor)


typedef void (*asoKcreateEditorCB)(asoKScene*);

// Avoid Multiple Inheritance by aggregating the omi_Singleton and
// forwarding to member

class asoKSceneManager : public smgSceneManager, public omiSingleton<asoKSceneManager>
{
    friend class omiSingleton<asoKSceneManager>;

public:

    ~asoKSceneManager();

    void RegisterGeomEditor(const gdyGeomEditor&);

    // Registration mechanism to support "extendable" scenes.  This
    // interface is used by module which add attributes to the
    // assembly. This interface allows those modules to "teach" the
    // assembly scene how to draw the attribute. Foreaxample this
    // interface is used by the Load/BC/IC module to "teach" the
    // assembly scene how to draw loads, bcs, and ics. This method
    // as the effect of extending the asoKScene *CLASS* in that after
    // registration, all current and future asoKscenes are extended.

    //////////////////////////////////////////////////////////////////////////
    // Virtuals from smg_SceneManager
    //
    void Refresh();
    void RefreshOverlay();
    void Update(smgPrimaryObjectType t,
        bool refitView,
        bool resetView);

    void DeletingModel(const QString& modelName, const QString& newModelName);

    //////////////////////////////////////////////////////////////////////////
    // Module specific functions
    //

    // Access methods
    asoKScene* Scene(int vpid, QString layerName = "");
    smgScene* AllocScene(int vp);
    smgScene* AllocScene(int vpId, const QString& layerName);

    bool IsNotified() const;       // Do we need to redisplay assembly?
    void ResetNotifiedFlag();      // Called from asoKScene on redisplay.
    void Flush();
    void SetAssembly(const ftrPrimaryObjShortcut& sc);
    void SetDefaultAssembly(); // sets 'Model-1' assembly on all asoKScenes
    void UpdateDisplayTimestamp(const QString& modelName);

    // for now only one editor can be registered
    void RegisterCreateEditorCB(asoKcreateEditorCB);
    void ApplyGeomEditorCBToScenes();

protected:

    void FreeScene(int vp);

private:
    omuTablePtr scene_table; // 48 vp id --> asoKScene pointer
    bool notified_flag; // 80 TRUE means we need to redisplay assembly.
    asoKListGeomEditor registration_table; // 88
    asoKcreateEditorCB create_editor; // 120, 15

    // Private constructor
    asoKSceneManager() : notified_flag(false), create_editor(0) { }

    //////////////////
    // Hidden
    asoKSceneManager(const asoKSceneManager&);
    asoKSceneManager& operator=(const asoKSceneManager&);
    int operator==(const asoKSceneManager&) const;
    int operator!=(const asoKSceneManager&) const;
};



#endif  // #ifdef asoKSceneManager_h