/* -*- mode: c++ -*- */
#ifndef pslPickStep_h
#define pslPickStep_h

// Begin local includes
#include <gdyCompositePickStep.h>
#include <cowListInt.h>
#include <gslPoint.h>
#include <omuVarrayPtr.h>
#include <sesCPickGC.h>
#include <dgbCEnums.h>

// Forward Declarations
class bmgMeshEditor;
class brpDisplayEditor;

class brpHitRecord;

class dtfDatumEditor;
class dtfHitRecord;

class refRefPointEditor;
class brpRefHitRecord;

class ipeIPEditor;
class ipeHitRecord;

class ftrFeatureList;
class ftrEvaluatedRep;

class gdyHitRecord;
class gslDot;

class gdyDisplayRep;

typedef enum
{
    psl_ANY_DATUM,     // any datum
    psl_DATUM_POINT,
    psl_DATUM_AXIS,
    psl_DATUM_PLANE,
    psl_DATUM_CSYS,

    psl_VERTEX,
    psl_IP,
    psl_VERTEX_IP,    // vertex or ip
    psl_ANY_EDGE,     // any edge
    psl_STRAIGHT_EDGE,
    psl_ANY_FACE,     // any face
    psl_PLANAR_FACE,
    psl_CONICAL_FACE,

    psl_REDUNDANT_VERTEX,
    psl_SHELL_EDGE,
    psl_WIRE_EDGE,
    psl_REDUNDANT_EDGE

} pslPickType;

class pslPickStep : public gdyCompositePickStep
{
public:

    pslPickStep(gdyEditor* e,
        int seqNum,
        bool = true);  // pick one only

    // Destructor not redefined.
    virtual ~pslPickStep();

    // Inherited from base calls base resume and resumes vertex/ip markers
    virtual void Resume();

    // Inherited from base check for instance picking and !displaying assembly returns
    // else calls base method
    virtual void ValueChanged(modCMethod*);

    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);

    // Pick settings for geometry
    void SetPickGeomPoints(pslPickType type = psl_VERTEX_IP, bool tf = true);
    void SetPickEdges(pslPickType type = psl_ANY_EDGE, bool tf = true);
    void SetPickFaces(pslPickType type = psl_ANY_FACE, bool tf = true);
    void SetPickShellFaces(pslPickType type = psl_ANY_FACE, bool tf = true);
    void SetPickWireEdges(pslPickType type = psl_ANY_EDGE, bool tf = true);
    void SetPickNonWireEdges(pslPickType type = psl_ANY_EDGE, bool tf = true);
    void SetPickCells(bool tf = true);
    void SetPickSkins(bool tf = true,
        uint entityFilter = sesC_GEOM_MESH_REINF,
        uint pickFilter = sesC_FULL_PARTIAL_REINF);
    void SetPickStringers(bool tf = true,
        uint entityFilter = sesC_GEOM_MESH_REINF,
        uint pickFilter = sesC_FULL_PARTIAL_REINF);

    void SetPickInstances(bool tf = true);
    void SetPickGeomSurfaces(bool tf = true);
    void SetPickIgnoredVertices(bool tf = true);
    void SetPickIgnoredEdges(bool tf = true);

    void SetMarkVertices(bool mark = true) { mark_vertices = mark; }

    void SetPickBodies(bool trf = true);
    void SetPickMaxDimEntities(bool tf = true);
    void DisallowRefPoints();
    void AllowRefPoints();

    // Non-meshable edges and vertices
    void AllowNonMeshableEdges(bool tf = true);
    void AllowNonMeshableVertices(bool tf = true);

    // AttachmentPoints and Lines
    void AllowAttachmentPoints(bool tf = true);
    void AllowAttachmentLines(bool tf = true);

    void SetPickRefPoints(bool trf);

    void SetPickThru(bool ext_flag, bool int_flag);

    // allows regular surfaces + 3d shell edges
    // should be called along with SetPickGeomSurfaces or SetPickMeshSurfaces
    void SetPick3DShellEdgeSurfaces();

    // allows surfaces that only contain 3d shell edges
    // should be called along with SetPickGeomSurfaces or SetPickMeshSurfaces
    void SetPickOnly3DShellEdgeSurfaces();

    void SetPickExcludeLowerDimEntities(bool tf = true);

    // Pick settings for meshes
    void SetPickNodes(bool tf = true);
    void SetPickElemEdges(bool tf = true);
    void SetPickElemFaces(bool tf = true);
    void SetPickMesh(bool trf = true);
    void SetPickMeshSurfaces(bool tf = true);
    void SetNativePickPermission(bool tf);

    void SetPickElements(bool tf = true);
    void SetPickSolidElements(bool tf);
    void SetPickShellElements(bool tf);
    void SetPickWireElements(bool tf);
    void SetPickPointElements(bool tf);

    void SetPickRefGeom(uint df = sesC_REF_REG_GEOM);

    /// Pick settings for datums
    /// Input is of the form sesC_PICK_DATUM_PLANE|sesC_PICK_DATUM_AXIS|...
    void SetPickDatums(int datumFilter);

    // Normally if there is > 1 filter, default is 'All'.
    // Use this method to set it to something else.
    // Argument is one of the filter masks (i.e. sesC_FILTER_XXXX)
    void SetCurrentPickFilter(int filter);

    void AllowPointKeyin(bool two_dim = false,
        double x = 0.0,
        double y = 0.0,
        double z = 0.0,
        bool display_default = true);


    ////////////////////////////////
    /// Gets the gsl_Dot corresponding to the picked point.
    /// The caller is responsible for deleting the dot
    gslDot* GetPoint()const;


    ////////////////////////////////
    /// Gets the g3d_Point corresponding to the picked point.
    g3dPoint getG3dPoint() const;

    virtual bool getPickData(omuPrimTuple&);

    // Selection Interface
    virtual uint NumSelections() const;  // total
    uint NumBrpHits() const;
    uint NumDatumHits() const;
    uint NumRefPointHits() const;
    uint NumIPHits() const;
    void GetInstances(cowListInt& instances);

    virtual bool MakeNonPickable(const modCPickStep* other);

    // only make slections in other pickable 
    // note other must gdycompositepickstep
    virtual bool MakePickable(const modCPickStep* other,
        bool exclusive = true);

    // Get First Hit (searches geom, mesh, datum and ip hits in that order)
    gdyHitRecord* GetHit() const;
    gdyHitRecord* GetNthHit(int i) const;

    brpHitRecord* GetBrpHit() const; // i = 0
    brpHitRecord* GetNthBrpHit(int i) const; // i = 0,1,2..,N-1

    dtfHitRecord* GetDatumHit() const;           // First datum hit
    dtfHitRecord* GetNthDatumHit(int i) const; // i = 0,1,2..,N-1

    brpRefHitRecord* GetNthRefPointHit(int i) const;  // i = 0,1,2..,N-1
    brpRefHitRecord* GetRefPointHit() const;

    ipeHitRecord* GetIPHit() const;            // Get first IP hit
    ipeHitRecord* GetNthIPHit(int i) const;  // i = 0,1,2..,N-1

    void AddPrevGeomSelections(omuVarrayPtr& hitrecs);

    /// Return true if selections are valid from set creation point of view.
    bool ValidAnalyticalRigidBodySelection(
        const gdyDisplayRep* dispRep);

    //overides of ambiguous virtual methods from CompositePickStep
    virtual int Backup();
    virtual void Cancel();
    void ClearVxAndIpDisplay();
    void ResumeVxAndIpDisplay();

    // Highlight or Unhighlight picked hits
    void Highlight(bool tf, bool doRefresh = true);
    bool GeometryPick() const;

    void RemoveAllSelections();
    void RemoveGeomSelections();
    void RemoveMeshSelections();

    /// exclude the entities form being pickable...
    /// returns false if for some reason it did not succeed
    virtual bool MakeNonPickable(const gdyCompositeHitSet* in);

    // Make only the given selections pickable, exclusive = true means that 
    // only entities in other can be picked 
    virtual bool MakePickable(const gdyCompositeHitSet* in,
        bool exclusive = true);
    bool areInternalEntitiesSelectable();
    void SetForQuikPick(int selected, bool isAsy = false); //1 based selected pick

    dgbCSelectTypeEnm GetSelectType() const { return selectType; }

    void ExpandSetPick(const gdyCompositeHitSet* pick,
        gdyCompHitType hit_type,
        gdyCompositeHitSet& expanded_picks,
        bool dragging);
    void ExpandCurvaturePick(const gdyCompositeHitSet* pick,
        gdyCompositeHitSet& expanded_picks,
        bool external,
        bool internal);

    virtual void ApplySettings();

protected:

    // Access to our brpEditor instance
    brpDisplayEditor* BrpEditor() const;
    bmgMeshEditor* MeshEditor() const;
    dtfDatumEditor* DatumEditor() const;
    refRefPointEditor* RefPointEditor() const;
    ipeIPEditor* IPEditor() const;


    virtual void ConfirmAction(modCPickMethod*);

    virtual void RepopulateHitlist();
    virtual bool ReadyToConfirm() const;

    //////////////////////////////
    // For allowing keyin of point coordinates
    //
    virtual bool StoreKeyinValue();
    virtual modCScalarMethod* SetKeyinMethod(const modCMethodFactory*);

    int num_picks_needed;

    void VerifyAndAddCompHit(const gdyCompositeHitSet* comp,
        gdyCompositeHitSet& out);
    void setQuikPickEntity(int entity);
    void quikPickUndo();
    void quikPickRedo();
private:
    bool UseCompositePicking() const;

    //mesh specific method for ExpandFeatureAngle
    void ExpandFeaturePick(
        double angle,
        const gdySingleCompHit& single_pick,
        gdyCompHitType hit_type,
        bool featAngleEnabled,
        bool limitingEnabled,
        gdyCompositeHitSet& expanded_picks
        );

    void InputPickToFeatureFaces(double angle,
        bool internal_flag,
        bool external_flag,
        const gdyCompositeHit& comphit,
        bool featAngleEnabled,
        gdyCompositeHitSet& grand_set,
        gdyCompositeHitSet& expanded_pick);

    // check in_set against sel_set and return any entities which are of
    // lower-dimension and bound those of the sel_set
    void FilterBoundingEntities(
        const gdyCompositeHitSet& in_set,
        const gdyCompositeHitSet& sel_set,
        gdyCompositeHitSet& out_set);

    bool mark_vertices; // 2020

    // For keying in points
    gslPoint _picked_point; // 2024, 253

    dgbCSelectTypeEnm selectType; // 2064, 516

};


#endif /* pslPickStep_h */