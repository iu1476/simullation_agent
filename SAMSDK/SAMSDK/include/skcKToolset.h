/* -*- mode: c++ -*- */
#ifndef skcKToolset_h
#define skcKToolset_h

//
// Begin Local Includes
//
#include <g3dCamera.h>
#include <cowListString.h>
#include <skcSketch.h>
#include <skcTypes.h>
#include <omiSingleton.h>
#include <skcKSymConst.h>
#include <brpUtils.h>
#include <gslPoint.h>

enum skcKDoRefreshEnm
{
    skcK_NoRefresh,
    skcK_Refresh
};

enum skcKASelectEnm
{
    skcK_PickOnSketch,
    skcK_PickOnEditor
};

//
// Forward Declarations
//
class smgScene;
class gslPlane;
class gslStLine;
class gslMatrix;
class skcSketch;
class skcPDO;
class gdrRenderer;
class gdrASelector;
class skcKSketchCmd;
class ftrFeatureList;
class gslBBox;
class skcKLinearPatternProcedure;
class skcKRadialPatternProcedure;
//
// Class definition
//

class skcKToolset : public omiSingleton<skcKToolset>
{
    friend class omiSingleton<skcKToolset>;
    skcKToolset();           // Constructor

public:


    ~skcKToolset();

    // this method is used to return the profile name to the sketch procedure
    const char* ProfileName() { return "__profile__"; }
    const char* SweepName() { return "__sweep__"; }
    const char* EditName() { return "__edit__"; }

    ////////////////////////////////////////////////////////////////////////
    // The basics: StartUp, GetSketch and ShutDown
    // The sketcher may be started up in one of four modes:
    //
    //                     Model Projection            Orgasmatron?
    //    ------------------------------------------------------------------
    // 1. Clean sheet,        no                  no, always XY orientation
    // 2. Project,            yes                          yes
    // 3. Modify,             no                        optional
    // 4. Prof,               no                   yes,  the new prof sketch
    //                                              is oriented on the path
    //
    ///////////////////////////////////////////////////////////////////////////
    // Interface to use from the new Sketch module
    bool StartUp(const QString& name,         // name of sketch to create
        double sheet_size,        // clean sheet
        skcViewEnm view_type = skc_NORMAL_VIEW);

    // name of sketch to create
    // clean sheet
    bool StartUpClean(
        const QString& name,        
        double sheet_size,
        skcViewEnm view_type = skc_NORMAL_VIEW
    );

    // more-preferred StartUpProject method - uses transform recipe
    bool StartUpProject(const char* name,       // name of sketch to create
        const gslBBox box,
        const char* transform,  // name of transform var
        skcViewEnm view_type = skc_NORMAL_VIEW);

    // less-preferred StartUpProject method - no recipe
    bool StartUpProject(const char* name,       // name of sketch to create
        const gslPlane&,       // plane
        const gslStLine&,      // up dirn 
        gmlSketchOrientation,        // Right, Left, ...
        skcViewEnm view_type = skc_NORMAL_VIEW);

    bool StartUpModify(const QString& name,  // repos sketch to modify
        const skcKSketchCmd&,  // sketch command context.
        bool = false,            // orgasmatron in?
        int nmr_children = 0,    // nmr Child Features
        uint feature_id = 0);    // ID of the sketched feature

    bool StartUpProf(const char* name,          // name of sketch to create
        const skcSketch*,        // the sweep path sketch
        double sheet_size,         // new sheet size
        const gslStLine&,         // up dirn
        gmlSketchOrientation,           // Right, Left, ...
        bool flip_if_cut,
        bool reverse = false);         // Do it at start or end of the path

// return the current sketch, assuming start-up was successful
    const skcSketch* GetSketch() const;
    QString GetSketchName() const { return sketchName; }

    // return the command proxy for the current sketch
    skcKSketchCmd& GetSketchCmd() { return *currentSketchCmd; }

    // Send command to end the sketching session and remove the sketch
    void ShutDown();

    // Send Command but no orgasmatron..
    void ShutDownNoOrgasm();


    ////////////////////////////////////////////////////////////////////////

    // End the sketching session BUT DON'T DELETE the sketch
    // special shutdown called from prtK_PartModule::New
    void ShutDown(
        bool,
        bool);

    void Disappear();  // implements mechanics of ShutDown

    void ClearSketchScene(bool);


    ////////////////////////////////////////////////////////////////////////

    // picking
    void PreSelect(const g3dPoint& cursor);
    void ClearSOL(
        skcKDoRefreshEnm r = skcK_Refresh); // default is skcKRefresh);

        // display
    void LoadSketchPDO(          // rediscretize and draw the sketch
        skcKDoRefreshEnm r = skcK_Refresh); // default is skcKRefresh

    skcPDO* SketchPDO();
    void ASelect(gdrASelector&);
    void Draft(gdrRenderer&);
    void Paint(gdrRenderer&);
    void Sketch(gdrRenderer&);

    smgScene& GetScene();

    // Refresh
    void SetRefreshIsNeeded() { refreshIsNeeded = true; }
    bool GetRefreshIsNeeded() const { return refreshIsNeeded; }
    void Refresh();               // redraw the scene's base graphics
    void RefreshBaseAndOverlay(); // redraw both (optimized version)

    void ResetRefreshCounter();             // reset to zero
    int GetRefreshCounter() const;        // nmr refreshes

    // options
/*    void SetOptions( double sheet_size,
             bool sheet_auto,
             double grid_size,
             bool grid_auto,
             bool disp_grid,
             int grid_freq,
             bool show_cons,
             double dim_textHt,
             int dec_places,
             bool snap_grid,
             float snap_radius,
             bool preselect_on);
*/

// snapping & preselect options
    void SetPreSelectOn(bool onoff);
    void DisablePreSelect();
    void ReEnablePreSelect();

    void SetSnapToGrid(bool onoff);

    // interface to allow switching between pick-on-sketch and pick-on-editor
    void SetASelectSwitch(skcKASelectEnm v) { aselectSwitch = v; }
    skcKASelectEnm GetASelectSwitch() const { return aselectSwitch; }

    // Lets the user tailor the time of the orgsmatron (default is 1 sec)
    double GetOrgasmatronAnimationPeriod() const {
        return targetOrgasmatronTime;
    }
    void SetOrgasmatronAnimationPeriod(double v) {
        targetOrgasmatronTime = v;
    }

    // linear pattern procedure
    skcKLinearPatternProcedure* GetLinearProc() { return _linearProc; }
    void SetLinearProc(skcKLinearPatternProcedure* proc) { _linearProc = proc; }

    // radial pattern procedure    
    skcKRadialPatternProcedure* GetRadialProc() { return _radialProc; }
    void SetRadialProc(skcKRadialPatternProcedure* proc) { _radialProc = proc; }

    //
    void Orgasm(const QString& name,      // for dramatic replay
        bool animate);               // animated or sudden jump

    void FakeOrgasm(bool animate);

    void RecalculateExtent();

    //Add to PDO
    void GroupAddGeom(int id);
    void GroupClear();

    ///////////////////////////////////////////////////////////////////
    // non-const skcSketch methods which are pretty harmless and
    // do not go through the sktK command interface. 
    ///////////////////////////////////////////////////////////////////
    bool MakeSection(                             // closed section
        skcSketch::Failure*,
        bool show_error_loc,
        gslArrayPoint& pnt_array
    );

    bool MakeSection(skcSketch::Failure* = NULL);

    bool MakePath(                                // precisely 1
        skcSketch::Failure* = NULL);            // optional error indicator

    bool MakePath(skcSketch::Failure*,
        bool show_error_loc,
        gslArrayPoint& pnt_array);

    bool MakeSweepPath(                           // precisely 1
        skcSketch::Failure* = NULL);            // optional error indicator
        // as above + if closed, path must be tangent continuous

        // makes 1 profile for each geom (none are connected)
    int MakePaths();                            // 1 or more, returns nmr

    bool MakeCenterLine(gslPoint&,            // 1st point on line
        gslPoint&,            // 2nd point on line
        bool&,                 // is prof on left of line
        skcSketch::Failure* = NULL, // optional error indicator
        bool axiSym = false);
    bool MakeTwistCenter(gslPoint&,                   // Returned Point
        skcSketch::Failure* = NULL); // optional Error indicator
///////////////////////////////////////////////////////////////////

    int NmrChildFeatures() const { return nmrChildFeatures; }
    uint GetSketchFeatureID() const { return sketchFeatureId; }

    void ComputeOptions(
        const skcSketch* sketch,
        gslBBox bbox, // bounding box to be added to the base bbox
        double& sheetSize,
        double& gridSize,
        bool& sheetAuto,
        bool& gridAuto,
        int& dimensionPrecision,
        bool updateSketch = false);

    bool IsActive() const { return is_active; }

    void ShowFrontView();                      // Front view default

    const gslBBox& GetBaseBBox()const { return _bbox; }
    void SetBaseBBox(const gslBBox& box) { _bbox = box; }

    void UpdateScene(const QString& modelName, int sketchId);

    float GetViewportToWorldScale(const g3dPoint pntIn);
    bool GravitateToGrid(const gslPoint& nearPt, float screenDistMM, gslPoint& gridPoint);

private:


    void ClearSketchFromScene(bool);

    void SnapSceneToSketch(
        const skcSketch* sketch,
        bool,                                // snap scene using orgasmatron?
        bool fake = false);                    // fake = false implies no nested orgasms

    void SnapSceneBack(bool resetView);  // snap back

    void ShowPDO(bool use_orgasm);      // add current sketch to scene

    void ClearPDO();               // remove current sketch from scene

    void OrgasmIn(const skcSketch* sketch, bool fake = false);
    void OrgasmOut();

    void StartUpProject(const char*, const gslBBox, skcViewEnm, const char*, gslMatrix&);

    skcKSketchCmd* currentSketchCmd;          // 0, 0 command context for sketch

    g3dCamera cameraBeforeSketch;             // 8 save camera parameters

    bool orgasmatronOn; // 228
    bool alreadyOrgasmed; // 229
    bool cameraIsSnapped; // 230

    // nmr features affected by feature sketch modification
    int nmrChildFeatures; // 232, 58

    // record the ID of the sketch feature under edit
    uint sketchFeatureId; // 236, 59
    QString sketchName; // 240, 30; 248, 31 the name of the repos sketch

    double targetOrgasmatronTime; // 256, 32
    bool refreshIsNeeded; // 264
    bool refreshOverlayIsNeeded; // 265

    skcKASelectEnm aselectSwitch; // 268, 67

    skcKLinearPatternProcedure* _linearProc; // 272, 34
    skcKRadialPatternProcedure* _radialProc; // 280, 35

    gslBBox _bbox; // 288 Computed bounding box based on user selection

    // is the toolset active
    bool is_active; /// 384
};

#endif  // #ifdef skcKToolset_h