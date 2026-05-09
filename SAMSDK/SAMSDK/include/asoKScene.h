/* -*- mode: c++ -*- */
#ifndef asoKScene_h
#define asoKScene_h

//
// Includes
//

// begin local includes

#include <dgpKScene.h>

#include <g3dSphere.h>
#include <bdoTypes.h>
#include <bmgDraftGC.h>
#include <asoKSceneColor.h>

//
// Forward declarations
//

class asoKAssembly;
class brpDisplayEditor;
class gdyEditor;
class gdyGeomEditor;
class gdyPageGeomEditor;
class gdyDisplayRep;
class gslBBox;
class asoKSceneManager;
class smgSceneColor;
class kloKContourLegend;

//
// Class declaration
//

class asoKScene : public dgpKScene
{
public:

    asoKScene(int vp);
    asoKScene(int vp, const QString& layerName, const asoKScene&);
    ~asoKScene();

    void SetAssembly(const ftrPrimaryObjShortcut& sc, bool updateVp = true);

    //////////////////
    // Generic Directives
    void Map();
    void Unmap();
    bool Mapped() const { return mapped; }

    //////////////////
    // med_Scene Callbacks. Renderers are delivered here.
    void SketchCB(gdrRenderer&);
    void DraftCB(gdrRenderer&);
    void PaintCB(gdrRenderer&);
    void ASelectCB(gdrASelector&);
    void DSelectCB(gdrASelector&);
    void RenderCB(gdrRenderer&, bool bViewDynamicsOn);

    //////////////////
    // Viewing control
    // This method sets the bouding volume passed in with
    // a set of vertexes in world coordinates that define
    // a bounding box enclosing the model

    bool BestFitOverride();

	void setContourRange(float minVal, float maxVal) {
		contourMinValue = minVal;
		contourMaxValue = maxVal;
	}
	void setContourSpectrumName(QString name) {
		spectrumName = name;
	}

	void setEnableRenderingLoad(bool enable) {
		enableRenderingLoad = enable;
	}


    // Get the model space for this scene
    smgModelSpaceEnum GetModelSpace() const;

    //////////////////
    // Editor access
    void RegisterGeomEditor(const gdyGeomEditor&);
    void RegisterGeomEditor(gdyGeomEditor*);

    //////////////////
    // Access display rep
    gdyEditor* AssemblyEditor() const { return _editor; }
    const ftrPrimaryObject* GetPrimaryObject() const;
    ftrPrimaryObjShortcut GetAssemblyShortcut() const { return assemblySC; }
    gcuGeomCommandObj* GetCmdObj(InitTemporary v = DoNoInitBaseVar);
    ftrPrimaryObjShortcut GetPOShortcut() const { return assemblySC; }

    ////////////////
    // Model access
    const basNewModel& FetchModel() const;

    //////////////////
    // Assembly access
    const asoKAssembly* FetchAssembly() const; // can be NULL

    //////////////////
    // Update notifications
    void UpdateScene();
    void RefreshScene();
    void ResetView();
    void Update(bool refitView, bool resetView, bool doRefresh = true);
    void DeletingModel(const QString& modelName,
        const QString& newModelName);
    void LoadPageToEditor(gdyPageGeomEditor* editor) const;

    //////////////////
    // Set scene manager.  Called by asoKSceneManager when creating scene.
    void SetSceneManager(asoKSceneManager* m);

    void Refit(bool tf) { needRefit = tf; }
    void Flush();
    void ClearScene() {}; // no-op for assembly (called by sketch clean sheet)

    // Stuff common to the constructors
    virtual void InitEditors();

    void RecomputeExtent();
    smgSceneColor* SceneColor() { return _sceneColor; }

    virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);
    virtual modCToolsetStep* getSketchStep(const omuPrimTuple& args, int seq, QString& tempVar);
    virtual void endSketchStep(bool saveEditSketch);
    void ShowDisplayGroup(omuArguments& args) const;

	void FinishRendering(gdrRenderer&, bool bDrawMovie = false, int nStage = 0);

protected:
    virtual void AppendSketchBBox(gslBBox& bbox) const;

    virtual void UpdateSceneDisplay();
    virtual void FireQuery();

    virtual void AddInstanceLeaf(dgbKDisplayGroup*,
        const dgpKDisplayGroupInstance*,
        const ftrPrimaryObjShortcut&);

private:

    bool IsFlat() const;
    // These are called by the xxxCB methods.
    void DrawAnnotation(gdrRenderer&);    // Viewport annotation.
    void AddDisplaySettings();
    void UpdateInstanceListInDisplayOptions(const asoKAssembly& assy);
    void UpdateInstanceListInDisplayRep(const asoKAssembly& assy);

    bool AreLightweightInstancesOutOfDate()const;

    void InitSelectionControl();

    ///////////////////////
    // g3d utility objects
    bool needRefit; // 1656
    bool mapped; // 1657

    void FlushAll();
    void FlushBasics(
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds
    );


    // private refresh
    friend class asoKSceneManager;
    void Refresh();

    asoKSceneColor* _sceneColor; // 1664, 208
    asoKSceneManager* mgr; // 1672, 209

    ftrPrimaryObjShortcut assemblySC; // 1680 Object to display
    bool doingSketchProfile; // 1704
    bool doingSketchEdit; // 1705
    QString editSketchName; // 1712, 214; 1720, 215

	// bool 
	// minVal;
	// maxVal;
	kloKContourLegend *contourLegend; //
	bool enableRenderingLoad = false;
	float contourMinValue; 
	float contourMaxValue;
	QString spectrumName;


    //////////////////
    // Hidden
    asoKScene(const asoKScene&);
    asoKScene& operator=(const asoKScene&);
    int operator==(const asoKScene&) const;
    int operator!=(const asoKScene&) const;
};

inline void asoKScene::SetSceneManager(asoKSceneManager* m) { mgr = m; }

#endif  // #ifdef asoKScene_h
