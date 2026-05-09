/* -*- mode: c++ -*- */
#ifndef prtKPartModule_h
#define prtKPartModule_h

//
// Includes
//

// Begin local includes

#include <mduKModule.h>

#include <caxEnum.h>
#include <dtuDatum.h>
#include <bmeTypes.h>
#include <QString>
#include <cowMapString2ListString.h>
#include <ptsKSymConst.h>
#include <gmlIFace.h>
#include <skcKSymConst.h>
#include <omiSingleton.h>

//
// Forward declarations
//

class prtKSessionFragment;
class prtKMdbFragment;
class prtKPytModule;
class gmlGeometricModel;
class gmlInterestingPoint;
class ftrFeatureList;
class ftrFeature;
class gmlCellGI;
class gmlFaceGI;
class gmlCoedgeGI;
class gmlVertexGI;
class dtuDatum;
class dtuDatumPlane;
class dtuDatumAxis;
class dtuDatumPoint;

class gslPoint;
class gslVector;

class gslPlane;
class gslStLine;
class gslDot;

class prtFDot;
class ptsKScene;
class ptsKOdbToolsetClient;
class sctKSectionToolsetClient;

class ftrFeatParam;

class gmlGeometricModel;
class ptsKPartCmd;
class ptoKPart;

class bmeElementClass;
class pslPickStep;
class pslPickStep;

class skcSketch;

//
// Class definition
//

class prtKPartModule : public mduKModule, public omiSingleton<prtKPartModule>
{
    friend class omiSingleton<prtKPartModule>;
    prtKPartModule();
public:

    enum PathOrSection 
    {
        Path = 0,
        Section
    };

    // Constructor and destructor

    ~prtKPartModule();

    void ClearSOL();
    ptsKScene& GetScene();

    // Added for CleanSheet manipulations
    const skcSketch* GetCleanSheetSketch(const QString& name);

    const skcSketch* GetSectionSketch() { return featureSketchp; }
    const skcSketch* GetSweepSketch() { return pathSketchp; }

    // hacked place to return a value from a sketch command to its caller
    int& LastCommand() { return lastCommand; }
    int GetLastCommand() const { return lastCommand; }

    // interface for visualization picking expression
    void SetPickingExpression(cowMapString2ListString& pickExp)
    {
        pickingExpression = pickExp;
    }

    const cowMapString2ListString& GetPickingExpression()
    {
        return pickingExpression;
    }

private:

    // Copy constructor and operators with no definitions:
    prtKPartModule(const prtKPartModule&);
    prtKPartModule& operator=(const prtKPartModule&);
    int operator==(const prtKPartModule&) const;
    int operator!=(const prtKPartModule&) const;

    bool SceneExists();

    // return the command proxy for the current part
    ptsKPartCmd& GetPartCmd();

public:

    void Initialize();
    void New();        // respond to New menupick and reinit held state

private:

    prtKSessionFragment* sessionFragment; // 80, 10
    prtKMdbFragment* mdbFragment; // 88, 11
    prtKPytModule* thePythonModule; // 96, 12

    ptsKOdbToolsetClient* odbToolsetClient;   // 104, 13 Client for ODB toolset
    sctKSectionToolsetClient* sectionToolsetClient; // 112, 14

public:

    ///////////////////////////////////
    // Rules for Scene Management.
    void ApplyModuleToCurScene() const;

    void AddToScenes(gmlGeometricModel&);          // GM to add
    void ClearScene();
    int FindSceneIndex(const skcSketch&);               // scene with sketch

    bool FeatureRegenerate();

    const ptoKPart*        // Can be NULL.
        GetCurrentPart() const;
    QString CurrentPartName() const;

    ptsKPartCmd* NewPartCmd(       // send a command to create a new part with
        const QString&, // name
        int,             // dimn type
        int,             // analytic type
        bool twistDof);

    void SetCameraDefaults();    // This method now just refits to scene.

    void DisplayCurrentPart();
    void ClearDisplay();

    const skcSketch* FeatureBeginBase(           // start a base sketch
        double);                                  // sheet size

    const skcSketch* FeatureBeginBaseRev(        // start a revolve sketch
        double);                                  // sheet size

    const skcSketch* FeatureBeginBaseAxisym(     // start an axisym sketch
        double);                                  // sheet size

    const skcSketch* FeatureBeginSweepPath(      // start sweep path sketch
        double);                                  // sheet size

    const skcSketch* FeatureBeginSweepProf(      // start sweep prof sketch
        const skcSketch*,                        // path sketch
        double,                                   // sheet size
        const gslStLine& up_dirn,
        skcKOrientationEnm orient,
        bool flip_if_cut,                         // is this a Cut feature?
        bool reverse = false);

    const skcSketch* FeatureBeginSweepProfile(  // start sweep prof sketch
        const gslPlane&,                         // profile Plane
        const gslStLine& up_dirn,
        skcKOrientationEnm orient,
        double);                                   // sheet size


    const skcSketch* FeatureBeginModifier(       // start a cut/prot sketch
        const char* sketch_name,
        pslPickStep* plane_step,
        const gslPlane&,                                 // target face
        bool flipped,
        pslPickStep* up_step,
        const gslStLine&,                                // up direction
        skcKOrientationEnm orient,                       // Left, Right, Top..
        const gslPoint* centroid = NULL);

    const skcSketch* FeatureBeginModifierFlat(); // start a planar modification
    const skcSketch* FeatureBeginModifierAxisym();
    // start an axisym modification

    void FeatureAbort();                          // scrap the feature
    void FeatureProfAbort();                      // scrap the prof sketch
    void FeaturePathAbort();                      // scrap the path sketch

    bool SectionPathShow(                           // add a transient
        const skcSketch* sketch,                   // path or section
        PathOrSection oneOrOther,
        bool showCenterLine = false,
        int centreLineId = 0,
        bool reversePath = false);

    void SectionPathClear();                        // clear the transient

    void FeatureModifySet(int fid);          // set/get the feature
    int FeatureModifyGet() const;               // being modified

    bool ShowArrow(const gmlFaceGI&,                 // planar face
        const gslPoint&,                   // hit point
        bool,                               // flipped
        bool);                             // is cut feature?

    bool ShowArrow(const dtuDatumPlane&,             // datum plane
        const gslPoint&,                   // hit point
        bool,                               // flipped
        bool);                             // is cut feature?

// as above but arrow base point is at center of datum plane
    bool ShowArrow(const dtuDatumPlane&,             // datum plane
        bool,                               // flipped
        bool);                             // is cut feature?

    bool DrawArrow(const gslPoint&,                  // start
        const gslVector&,                 // direction
        double);                          // size

    void RemoveArrow();

    void SetPrecisionWarningRatio(float ratio);
    float GetPrecisionWarningRatio() const { return precisionWarningRatio; }

    // Member functions for the class instance identification:

    // Member:


protected:

    // Member functions for module-specific operations:

    void SpecificActivation();
    void SpecificDeactivation();

private:

    // Members:

    // the id of a feature being modified
    int modifiedFeatureId; // 120, 30

    const skcSketch* featureSketchp;   // 128, 16 feature sketch pointer
    const skcSketch* pathSketchp;      // 136, 17 sketch ptr for sweep path

    gmlGeometricModel* sectionPathWfp;  // 144, 18 WF for transient path or section

    bool refitScene; // 152

    // hacked place to return a value from a sketch command to its caller
    int lastCommand;  // 156, 39 obsolete

    // the current picking expression
    // maps strings (part instance ids)
    // to string lists (selected faces/nodes/elems exp list)
    cowMapString2ListString pickingExpression; // 160

    // Issue a warning message on outlying parts which exceed a given ratio
    float precisionWarningRatio; // 184, 46

};

#endif  // #ifdef prtKPartModule_h