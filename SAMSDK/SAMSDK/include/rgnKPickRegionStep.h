/* -*- mode: c++ -*- */
#ifndef rgnKPickRegionStep_h
#define rgnKPickRegionStep_h

//
// Begin Local Includes
//
#include <sesCPickGC.h>
#include <cowListInt.h>
#include <gcuGeomCommandObj.h>
#include <modCCompositeStep.h>
#include <rgnCTypes.h>
#include <rgnCSpaceDimBits.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <gdyCompositeHitSet.h>
#include <sesCCanvasEnums.h>
//
// Forward Declarations.
//
class bmgMeshEditor;
class pslPickStep;
class ftrEvaluatedRep;
class ftrFeatureList;
class gcuScene;
class gdyDisplayRep;
class gdyEditor;
class modCYesNoStep;

//
// Class definition
//

class rgnKPickRegionStep : public modCCompositeStep
{
public:

    // Constructors, Destructor
    rgnKPickRegionStep(
        modCProcedure* proc,
        const QString& name,
        int seqNum,
        rgnCRegionTypeEnum en,
        gcuScene* scene,
        bool askGeomMeshType = true,
        bool align_picked_ents = false,
        bool allow_nodes_by_domian = false,
        bool allowed_on_linked_part = false
    );

    virtual ~rgnKPickRegionStep();
    void SetUnhighlightOnConfirm(bool tf);
    void SetPickOne(bool tf);
    void SetNativePickPermission(bool tf);
    void BypassSurfaceSideStep(bool tf, bool show_surf_shading = true);

    // use the following method only if the askGeomMeshType flag in the
    // constructor is set to false
    void SetGeomMeshType(bool pickGeom, bool pickMesh);

    // avoid use of following two if possible
    void SetPickGeom(bool tf) { pickGeom = tf; }
    void SetPickMesh(bool tf) { pickMesh = tf; }

    void SetComputeSeq(bool flag) { computeSeq = flag; }
    void AllowAnalyticRigidPicks(bool tf) { allowAnalyticRigidPicks = tf; }

    virtual void StepValueChanged(const modCStep&);
    void StepTerminated(const modCStep&);
    virtual void Done(modCMethod*);
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);

    // Command string
    QString GetTempCommandString() const { return tmpCmdString; }
    QString GetCommandString() const { return cmdString; }

    // Bit flages showing space & dim of picked entities
    rgnCSpaceBits RegionSpace() const { return space; }
    rgnCDimBits   RegionDim() const { return dim; }
    rgnCDimBits GetParentDim() const;
    cowListInt GetUniqueInstanceIds() const;
    bool IsDisjoint() const;

    // Methods for clearing arrows/highlights
    void ClearArrows();     // Method to remove arrows only

    void AddPrevSelections(omuVarrayPtr& hitrecs);

    const omuVarrayPtr& GetSelections() const;        // hit records

    const gdyCompositeHitSet* ConstPickHitSet() const;

    void SetCircumferential(bool circum) { needCircumferential = circum; }
    bool GetCircumferential() { return needCircumferential; }

    // mesh picking option based on feature angle
    void AllowPickFacesByAngle(bool trf); // T = enable, F = disable

    // double-sided surfaces on 3D shell regions
    void AllowDoubleSidedSurface(bool trf) {
        isDoubleSidedSurfaceAllowed = trf;
    }

    void SetHighlightLevel(int level);

    // give more control to caller
    pslPickStep* GetPickEntityStep() { return pickEntityStep; }

    // Be VERY carefule calling this. Bad things can occur if you call
    // it out of sequence, or call the wrong functions after it.....
    void CreateSurfaceBasedRegion();

    // Override base class to set prompt for pick step which can vary
    void setPrompt(const QString& prompt);

    // Method to set different prompts if picking mesh or geometry
    void setPickPrompt(const QString& geomPrompt, const QString& meshPrompt);

    // Method to set the prompt that will be displayed when the user has
    // to select for picking geometry or mesh
    void setGeomMeshPrompt(const QString& prompt);

    // Utility functions to create sequences..
    void CreateSetBasedRegion(const pslPickStep*);
    void CreateGeometrySequences(const pslPickStep*); // todo remove

    void RemoveArrows();

    void Highlight(bool tf);

    // Debuging only??? Remove me -- JRW
    QString GetPickMeshPrompt() { return pickMeshPrompt; }
    QString GetPickGeomPrompt() { return pickGeomPrompt; }

    // Apply translucency to the model when user is selecting brown/purple in the Viewport
    void ApplySurfTranslucency(bool tf = true) { surfTranslucency = tf; }
    void SetHighlightSurfaceEntities(bool tf = true) { highlightSurfaceEntities = tf; }

    // Space
    void ComputeGeomSpaceAndDim(const pslPickStep*);
    void ComputeMeshSpaceAndDim(const pslPickStep*);

private:
    int NumSideEntities() const;
    int NumEndEntities() const;

    void SetGeomMeshType();

    // Create steps
    void AddPickStep();
    void CreateSideStep(bool replace = false);
    void CreateEndTypeStep(bool replace = false);


    // Set sidedness information on pick steps.
    void SetSurfaceSides(rgnKSurfaceSideColorCode color);
    void SetSurfaceEnds(rgnKSurfaceEndColorCode endId);

    // sidedness and related functions
    bool NeedsEndInfo();
    bool ComputeSidednessNeed(); // compute which hits need sidedness

    // Private Draw methods
    void DrawArrows();
    void DrawEdgeEnds(bool tf = true);

    // This temporary storage is needed since both the sidedness and
    // endids are computed in one call but may need to be cleared
    // separately during backup.
    void CopyEndIds();
    omuVarrayInt tempEndIds; // 168


private:

    // Double-sided surfaces on 3D shell regions but tests if certain
    // additional considerations are met:
    //   only in a 3D deformable assembly
    //   only during an Explicit step (not Standard) however cannot enforce
    //    this while the user creates a named multi-use surface
    bool IsDoubleSidedAnOption() const;


    // Data members
    modCProcedure* proc; // 200, Owner procedure

    QString pickMeshPrompt; // 208, 26; 216, 27
    QString pickGeomPrompt; // 224, 28; 232, 29

    gcuScene* scene; // 240, 30 client scene
    const ftrFeatureList* flist; // 248, 31 owner featurelist

    // command strings
    QString cmdString;     // 256, 32; 264, 33 command string 1
    QString tmpCmdString;  // 272, 34; 280, 35 command string 2
    omuVarrayInt sideIds;  // 288 ids of hits that need sidedness
    omuVarrayInt endIds;   // 320 ids of hits that need end surf info

    // pick context
    rgnCRegionTypeEnum regionFilter; // 352, 88 region type being picked
    bool pickGeom; // 356 Are we picking geometry or mesh
    bool pickMesh; // 357 Are we picking geometry or mesh
    bool needCircumferential; // 358 circumferential button displayed

    bool errorFlag; // 359

    rgnCSpaceBits space; // 360, 90 Space info for selected region
    rgnCDimBits dim; // 364, 91 dimension info

    pslPickStep* pickEntityStep; // 368, 46 pick any entity
    pslPickStep* pickFlipSurfStep; // 376, 47 flip surf step

    modCYesNoStep* typeStep; // 384, 48 type of object(geom/mesh/mixed)
    modCYesNoStep* sideStep; // 392, 49 sidedness info
    modCYesNoStep* endTypeStep; // 400, 50 end info

    bool flipFlag; // 408, 51 flag for flipping
    cowListInt flipHitFlag; // 416 array of flags for flipping

    bool disablePickFacesByAngle; // 448 explicit flag to indicate choice
    bool disablePickElementsByTopology; // 449,
    bool disablePickFacesByLayer; // 450
    bool disablePickElementFacesByAnalytic; // 451

    mutable omuVarrayPtr geomHitList; // 456
    mutable omuVarrayPtr junkList; // 488 this is used to pass off errors or single gdyCompositeHitSets
    // without leaking memory using the ugly Varray interface
    gdyCompositeHitSet sideSet; // 520 mesh side list
    gdyCompositeHitSet endSet; // 584 mesh end list
    gdyCompositeHitSet flipSet; // 648 mesh surfaces needing a flip

    bool isDoubleSidedSurfaceAllowed; // 712 enable/disable both sides of a surface
    bool isFlipSurfaceAllowed; // 713

    bool computeSeq; // 714 allow user to disable computing sequences

    bool alignPickedEnts; // 715 when writing out surfaces write them in an order so normals are aligned

    bool allowAnalyticRigidPicks; // 716

    // todo, shell body options
    // todo, bool 717
    // todo, bool 718
    // todo, bool 719

    // if true user can select nodes by picking elements, element edges,
    // element faces
    bool allowPickNodesByDomain; // 720

    // if true the user can selected a linked part
    bool allowedOnLinkedPart; // 721

    // bool to indicate if the selections require user to select a side
    bool needsSideInfo; // 722

    sesCRenderStyleEnm originalRenderStyle; // 724, 181

    bool bypassSideStep;  // 728 Allows color selection to be delegated elsewhere

    bool showSurfShading; // 729

    // Perhaps cache a entire display options structure???

    bool dispNativeMeshCache; // 730

    bool surfTranslucency; // 731
    bool highlightSurfaceEntities; // 732
    bool userSurface; // 733

};

#endif  // #ifdef rgnKPickRegionStep_h