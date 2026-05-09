/* -*- mode: c++ -*- */
#ifndef ptsKScene_h
#define ptsKScene_h

//
// Includes
//

// begin local includes

#include <dgpKScene.h>
#include <g3dPoint.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <ptsKSceneColor.h>
//
// Forward declarations
//

class gdrRenderer;
class gdyEditor;
class gdyGeomEditor;
class ptoKPart;
class smgSceneColor;
class kloKContourLegend;

//
// Class definition
//

class ptsKScene : public dgpKScene
{
public:

    ~ptsKScene();

    ///////////////////////////////////////
    // Enums and the component record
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
    bool PreferSolidBackground();

    //////////////////
    // Editor Access
    gdyEditor* Editor() const { return _editor; }
    void RegisterGeomEditor(const gdyGeomEditor&);

    const ftrPrimaryObject* GetPrimaryObject() const;
    gcuGeomCommandObj* GetCmdObj(InitTemporary v = DoNoInitBaseVar);

    void ClearSOL();
    void ClearScene();   // for sketcher
    void UpdateScene();  // for feature toolset
    void RefreshScene(); // for feature toolset
	void FinishRendering(gdrRenderer&, bool bDrawMovie = false, int nStage = 0);

    //////////////////
    // Viewing control
    bool BestFitOverride();
    bool ApplySavedView(g3dSavedViewIdEnum eSavedViewId);

    smgModelSpaceEnum GetModelSpace() const;

    void RecalculateExtent();
    void ParallelProjection(bool);
    void ShowFrontView() { m_camera.Canned(m_sphereExtent, g3d_Front); }
    void ShowIsoView() { m_camera.Canned(m_sphereExtent, g3d_Iso); }
	void ShowIso2View() { m_camera.Canned(m_sphereExtent, g3d_Iso2); }

    void SetShadedMode(bool onoff) { shadedMode = onoff; }

    //////////////////
    // Update notifications
    void Flush();
    void NotifyNewPart(bool always_reload = false);
    void SetPart(const ftrPrimaryObjShortcut& part, bool updateVp = true);
    ftrPrimaryObjShortcut GetPOShortcut() const { return partSC; }
    ftrPrimaryObjShortcut GetPartShortcut() const { return partSC; }
    void DeletingModel(const QString& modelName, const QString& newModelName);


    //////////////////
    // Arrow direction indicator
    void AddArrow(const gslPoint&,         // base
        const gslVector&,        // dirn
        double);                  // size
    void RemoveArrow();

    void PreSelect(const g3dPoint& cursor);

    //////////////////
    // snap & pre-select
    void SetPreSelectOn(bool onoff);
    void DisablePreSelect();
    void ReEnablePreSelect();

    bool GetPreSelectOn() const;

    void SetAnchorOn(bool onoff) { anchorOn = onoff; }
    void AnchorPoint(const g3dPoint& p) { anchorPos = p; }
    void Motion(const g3dPoint& cp) { cursorPos = cp; }

    ////////////////
    // Selected GM Component picking & management
    void SetPickFilter(uint cf, uint type = 0);
    uint GetPickFilter() const { return pickFilter; }

    double GetSetsTimeStamp() const { return setsTimestamp; }
    void SetSetsTimeStamp();

    smgSceneColor* SceneColor() { return _sceneColor; }

    //////////////////
    // Part access
    const ptoKPart* FetchPart() const;

    ////////////////
    // Model access
    const basNewModel& FetchModel() const;
    virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);
    virtual modCToolsetStep* getSketchStep(const omuPrimTuple& args, int seq, QString& tempVar);
    virtual void endSketchStep(bool saveEditSketch);
    void ShowDisplayGroup(omuArguments& args) const;

	/////////////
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
protected:
    virtual void AppendSketchBBox(gslBBox& bbox) const;

    virtual void UpdateSceneDisplay();
    virtual void FireQuery();

private:
    const gruViewer* viewer; // 1656, 207
    bool              mapped;//1664

    bool              shadedMode;//1665

    bool              preSelect;//1666

    bool              appendToSOL;// 1667
    bool              selectAll;//1668

    void FlushAll();
    void FlushBasics(
        const omiBlkBitVect& geoChangedIds,
        const omiBlkBitVect& dtmChangedIds,
        const omiBlkBitVect& mshChangedIds
    );


    //////////////////
    // snap & pre-select
    bool              preSelectOn;// 1669
    bool              disablePreSelect;// 1670
    uint            pickFilter;//1672, 418

    //////////////////
    // rubberbanding
    bool              anchorOn;//1676
    g3dPoint         anchorPos;// 1680, 420
    g3dPoint         cursorPos;// 1696, 424 

    // ctors and Refresh made private since all the calls should be made through 
    // the scenemanager 
    friend class ptsKSceneManager;
    ptsKScene(int vp);
    ptsKScene(int vp, const QString& layerName, const ptsKScene&);
    void Refresh();

    bool modelDeleted;//1712

    // Stuff common to the constructors
    void InitEditors();
    void InitSelectionControl();

    //////////////////
    // Scene drawing helpers
    void DrawArrow(gdrRenderer&) const;


    //////////////////
    // secret
    ptsKScene(const ptsKScene&);
    ptsKScene& operator=(const ptsKScene&);
    int operator==(const ptsKScene&) const;
    int operator!=(const ptsKScene&) const;

    //////////////////
    // arrow stuff
    int nmr_arrow_points;//1716, 429
    g3dPoint* arrow_points;// 1720, 215

    //////////////////
    // feature highlighting stuff
    int nmr_features;// 1728, 432
    int* feature_ids; // 1736, 217

    //////////////////
    // part
    ftrPrimaryObjShortcut partSC; // Object to display, 1744, 218

    ////////////////////////////////
    // save points passed in to create arrow
    gslPoint arrowPoint; // 1768,221;1776,222,1784,223;1792,224;1800
    gslVector arrowDirn;//1808,226
    ////////////////////////////////////////
    // scale factory for drawing the corporate arrow
    float arrowScaleFactor; // 1840, 460

    double setsTimestamp; // 1848,231

    ptsKSceneColor* _sceneColor; //1856,232
    bool doingSketchProfile; // 1864
    bool doingSketchEdit;// 1865
    QString editSketchName;// 1872, 234

	kloKContourLegend *contourLegend; //
	bool enableRenderingLoad = false;
	float contourMinValue;
	float contourMaxValue;
	QString spectrumName;
};


inline bool ptsKScene::GetPreSelectOn() const { return preSelectOn; }

#endif  // #ifdef ptsKScene_h
