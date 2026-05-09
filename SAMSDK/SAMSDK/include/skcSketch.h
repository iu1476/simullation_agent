/* -*- mode: c++ -*- */
#ifndef skcSketch_h
#define skcSketch_h

// Begin local includes

#include <gmlBaseSketch.h>
#include <skcDisplayOptions.h>
#include <skcTypes.h>
#include <omiIntTablePtr.h>
#include <omiIntTableInt.h>
#include <omuVarrayPtr.h>
#include <gslPersistentMatrix.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <typTypeTag.h>
#include <gslBBox.h>
#include <gslVector.h>
#include <caxStruct.h>
#include <cowMapInt2ListInt.h>
#include <omiBlkBitVect.h>
#include <skcGeom.h>
#include <skcConstraint.h>
#include <skcVertex.h>
#include <skcDim.h>
#include <cowCountedHld.h>
#include <skcCountedHld.h>
#include <clsxcUintTable.h>
#include <clsxc1DArrayList.h>
#include <skcParameter.h>
#include <clsUid.h>
#include <omuPrimEnum.h>

COWCOUNTEDHLD_DECL(skcGeom, skcGeomHld);
COWCOUNTEDHLD_DECL(skcVertex, skcVertexHld);
COWCOUNTEDHLD_DECL(skcConstraint, skcConstraintHld);
COWCOUNTEDHLD_DECL(skcDim, skcDimHld);
SKCCOUNTEDHLD_DECL(skcParameter, skcParameterHld);


CLSxcUINTTABLE_DECL(skcGeomHld, skcGeom, skcGeomHldTable);
CLSxcUINTTABLE_DECL(skcVertexHld, skcVertex, skcVertexHldTable);
CLSxcUINTTABLE_DECL(skcConstraintHld, skcConstraint, skcConstraintHldTable);
CLSxcUINTTABLE_DECL(skcDimHld, skcDim, skcDimHldTable);
CLSxc1DARRAYLIST_DECL(skcParameterHld, skcParameter, skcParameterHldList);

//#include <cowMap.h>
// End local includes
//
// Class definitions/

// Ranges for different ID spaces - start at zero
//COW_MAP_ITER_DECL( cowString,skcParameter*, cowMapString2Ptr);

enum skcViewEnm
{
    skc_NORMAL_VIEW = 100,
    skc_AXISYM_VIEW
};
typedef omuPrimEnum<skcViewEnm, 1> skcViewEnmConst;

enum skcEvalEnm
{
    skc_FULL_EVAL,
    skc_RE_EVAL,
    skc_RESET
};


enum skcSearchVertexType
{
    skc_OnlyForeground,
    skc_OnlyBackground,
    skc_PreferForeground
};

class skcGeomFactory;
class gmlGeometricModel;
class gmlToolGeometry;
class skcParameter;
class skcGeom;
class skcVertex;
class skcDim;
class skcConstraint;
class gslDot;

class skcSketch : public gmlBaseSketch
{
    friend class skcGeomFactory;
    friend class ptoKSketchConverter;

public:

    skcSketch(const gslMatrix* mat = NULL);
    ~skcSketch();

    skcSketch* Copy(bool recreateDcm)const;
    skcSketch& operator=(const skcSketch& object);

    virtual gmlBaseSketch* DeepCopy() const;
    virtual gmlBaseSketch* DeepCopy(int newid);

    virtual uint GetID() const { return _id; }
    virtual void SetID(uint id) { _id = id; }

    virtual bool IsConvertedFromOldFormat() const { return _isConvertedFromOldFormat; }
    virtual void SetIsConvertedFromOldFormat(bool tf) { _isConvertedFromOldFormat = tf; }

    void DummyCall();
    void GetDegreesofFreedom(int& degreesofFreedom, int& removedDegrees, int& rigidBodyDegrees)const;
    const skcDisplayOptions& DisplayOptions()const;
    skcDisplayOptions& DisplayOptions();

    double GetSheetSize() const;            // return sheet size

    const skcGeom* X_AXIS()const;
    const skcGeom* Y_AXIS()const;

    const skcParameter* ConstGetParameter(const QString& name)const;
    const skcGeom* ConstGetGeom(int geomId)const;
    const skcVertex* ConstGetVertex(int vertexId)const;
    const skcDim* ConstGetDimension(int dimId)const;
    const skcConstraint* ConstGetConstraint(int conId)const;

    skcParameter* GetParameter(const QString& name);
    skcGeom* GetGeom(int geomId);
    skcVertex* GetVertex(int vertexId);
    skcDim* GetDimension(int dimId);
    skcConstraint* GetConstraint(int conId);

    skcConstraint* FindConstraint(const skcEntity* e1, const skcEntity* e2, skcConstraintType cType) const;

    int NmrParameters()const;
    int NmrGeoms(bool includeInternal = true) const;
    int NmrForegroundGeoms(bool includeConstruction = false) const;
    int NmrVertices() const;
    int NmrDimensions()const;
    int NmrConstraints(bool includeInternal = true)const;

    // get id of the last geom created
    int GetLastGeomId()const { return _lastgeomid - 1; }
    int GetLastVertexId()const { return _lastvertexid - 1; }

    cowListInt GetGeomIds(bool includeInternal = true) const;
    void GetGeomIds(omiBlkBitVect& geomIds, bool includeInternal = true) const;
    void GetVertexIds(omiBlkBitVect& vertIds) const;
    cowListString GetParameterNames() const;
    cowListInt GetVertexIds() const;
    cowListInt GetDimensionIds()const;
    cowListInt GetConstraintIds(bool includeInternal = true)const;
    cowListInt GetReferenceVertexIds() const;
    cowListInt GetReferenceGeomIds() const;

    void SetXAxisId(int id) { _xAxisId = id; }
    void SetYAxisId(int id) { _yAxisId = id; }

    /// Given a point find the skcvertex at that location..if more than one return first found
    skcVertex* FindVertex(const gslPoint& pnt) const;

    skcVertex* FindVertex(const gslPoint& pnt, skcSearchVertexType stype) const;

    void FindVertex(const gslPoint& point, skcSearchVertexType stype, omiBlkBitVect& vertexIds) const;

    bool FindVertex(const int,                 // vertex id
        gslPoint&) const;           // point

/// as above but returns nearest vertex on specific geom
    skcVertex* LocateVertexOnGeom(                       // returned vertex id
        int geom_id,
        const gslPoint& near_pt) const;
    const skcGeom* FindGeom(const skcVertex* vtx1,
        const skcVertex* vtx2)const;

    //Fxns to add geom  vertex & dimension 
    bool ReInsertParameter(const QString& name, const QString& previous);
    bool AddParameter(skcParameter* param, const QString& previous);
    bool AddGeom(skcGeom* geom);
    bool AddVertex(skcVertex* vert);
    bool AddDimension(skcDim* dim);
    bool AddConstraint(skcConstraint* con);
    bool CompareGeoms(const skcGeom& geom)const;

    const skcGeomHldTable& GetGeoms()const { return _geoms; }
    const skcVertexHldTable& GetVertices()const { return _vertices; }
    const skcDimHldTable& GetDimensions()const { return _dimensions; }
    const skcConstraintHldTable& GetConstraints()const { return _constraints; }
    skcParameterHldList& GetParameters() { return _parameters; }
    skcGeomHldTable& GetGeoms() { return _geoms; }
    skcVertexHldTable& GetVertices() { return _vertices; }
    skcDimHldTable& GetDimensions() { return _dimensions; }

    void DeleteParameter(skcParameter*);
    void DeleteDimension(int dimId);
    void DeleteConstraint(int conId);
    void DeleteGeom(int geomId);
    void DeleteVertex(int vertexId);

    void Delete(const omiBlkBitVect& geomIds,
        omiBlkBitVect vertIds,
        const omiBlkBitVect& dimIds,
        const omiBlkBitVect& conIds);

    // Translate ,rotate and scale need not  do evaluate if makecopy is true
    // their caller should do evaluate.
    void Translate(const omiBlkBitVect& geomIds,
        const gslVector& vec,
        bool makeCopy,
        const omiBlkBitVect& vertIds = omiBlkBitVect());
    void Rotate(const omiBlkBitVect& geomIds,
        const gslPoint& center,
        double angle_in_degrees,
        bool makeCopy,
        const omiBlkBitVect& vertIds = omiBlkBitVect());
    void Scale(const omiBlkBitVect& geomIds,
        const gslPoint& scale_center,
        double scale,
        bool makeCopy,
        const omiBlkBitVect& vertIds = omiBlkBitVect());
    void Mirror(const omiBlkBitVect& geomIds,
        int geomId,
        bool makeCopy,
        const omiBlkBitVect& vertIds = omiBlkBitVect());

    virtual const gslMatrix* RigidTransform() const
    {
        return &_transform;
    }

    gslMatrix GetInverseTransform()const;

    void SetRigidTransform(const gslMatrix& transMat)
    {
        _transform = transMat;
    }
    // return origin in world coordinates
    gslPoint Origin() const
    {
        return gslPoint(_transform.NewOrigin());
    }

    // local grid shift/align
    void SetSketch2GridTransform(const gslMatrix& m)
    {
        _sketch2grid_transform = m;
    }

    // grid to sketch coords
    gslMatrix GetGrid2SketchTransform() const
    {
        return _sketch2grid_transform.InverseRigidTransform();
    }

    // sketch to grid coords
    gslMatrix GetSketch2GridTransform() const
    {
        return _sketch2grid_transform;
    }

    bool GetGridShiftOn() const
    {
        return !_sketch2grid_transform.IsIdentity();
    }

    skcViewEnm GetViewType() const { return (skcViewEnm)_viewType; }
    void SetViewType(skcViewEnm vt) { _viewType = vt; }

    void* GetDimensionSystemPtr()const { return _dsp; }
    bool TangentAtPoint(int owner_geom_id, const gslPoint& atpoint, gslVector& tangent)const;

    ///Delete Dimension system
    void DeleteDcmData();

    bool GetProfileHandle(gslPoint&)const;

    //Acis related fxns
    gmlToolGeometry* WireFromSketch1(int prof_index = 1,
        bool check_self_intersections = false,
        bool uniteIndvEdge = false);

    gmlGeometricModel* WireFromSketch(int prof_index = 1,
        bool check_self_intersections = true,
        bool uniteIndvEdge = false);

    gmlToolGeometry* ShellFromSketch(void);

    bool TangentAtProfileStart(gslPoint& start_pos, gslVector& tangent) const;
    bool TangentAtProfileEnd(gslPoint& end_pos, gslVector& tangent) const;

    bool BuildWires(bool check_self_xions = true,
        Failure* reason = NULL,
        bool seperated_profiles = false,
        bool add_id_attrib = false,
        const cowListInt* geomIds = NULL,
        bool includeBackgroundGeoms = false,
        bool buildProfiles = true)  const;   // check_self_int

    int NmrProfiles() const;

    bool MakeProfile(const int);                // geom id

    bool MakeSection(                             // closed section
        Failure* = NULL);                        // optional error indicator

    void FindOpenProfilePoints(gslArrayPoint& points) const;
    void FindProfileIntersections(gslArrayPoint& points) const;


    bool FindGeomsInProfile(cowMapInt2ListInt& map_geom_ids, const cowListInt* geomIds = NULL, omiBlkBitVect* aligned = NULL, caxPointArray* tangent_points = NULL, caxPointArray* profile_tangents = NULL) const;

    cowListInt BuildChainOfGeoms(int seedGeomId)const;


    bool MakePath(                                // precisely 1
        Failure* = NULL);                        // optional error indicator

    bool MakeSweepPath(                           // precisely 1
        Failure* = NULL);                        // optional error indicator
        // as above + if closed, path must be tangent continuous

        // makes N profiles (not necessarily connected)
    int MakePaths(                              // 1 or more, returns nmr
        MakePathsOptions opt = CheckForIntersections);

    bool GetCenterLine(gslPoint& start, gslPoint& end) const;

    bool IsUniqueCenterLine(
        Failure* = NULL) const;               // optional error indicator

    bool MakeCenterLine(gslPoint&,            // 1st point on line
        gslPoint&,            // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL,      // optional error indicator
        bool axiSym = false);

    bool TestValidCenterLine(const gslPoint&,      // 1st point on line
        const gslPoint&,      // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL) const; // optional error indicator


    bool FindPointNotOnLine(const gslStLine&, gslPoint& handle) const;

    bool DeleteProfiles()const;

    ///Support For twist

    bool MakeTwistCenter(gslPoint&, Failure* = NULL);

    bool IsUniqueTwistCenter(Failure* = NULL) const;

    //Check if sketch confirms to analytic rigid surf definition
    bool IsValidAnalyticRigidSurfSketch(QString& failure_reason,
        bool check_for_revolved_surfs = false) const;


    /// Timestamp allows a quick comparison of two versions of a sketch for
    /// a difference
    double GetTimeStamp() const;
    void UpdateTimeStamp();

    const gslBBox& GetBaseBBox()const { return _baseBBox; }
    void SetBaseBBox(const gslBBox& box) { _baseBBox = box; }

    /// Record information of projected entities, a.k.a. background entities,a.k.a. reference entities
    void AssociateVertexToBackground(int,          // vertex id
        gslDot*);  // GM vertex or coedge -center or ip or datum etc.

    void AssociateCoedgeToBackground(int,          // geom id
        gslStLine*); // GM coedge or datum axis etc..

    void DeleteAllBackgroundEntities();

    void DeleteUnusedReferences(        // delete any unused ref geoms
        int nmr_to_pardon = 0);        // pardon first N ref geoms

    void UnhookReferences();

    ///get/set skip eval

    void SetSkipEval(bool tf) { _skipEval = tf; }
    bool  GetSkipEval() { return _skipEval; }

    ///Evaluate constraints

    bool Evaluate(skcEvalEnm enm);

    // will ignore solution type stored in display options
    bool Evaluate(skcEvalEnm evalType,
        skcSolutionType solutionType,
        const omiBlkBitVect& geomIds,
        const omiBlkBitVect& vertexIds);


    bool DynamicEvaluate(const cowListInt& entity_ids,
        typTypeTag vertex_or_geom,
        const gslArrayVector& move_vectors);

    void Regenerate(bool bcheckOutOfDate);
    void RecreateDcmData();

    bool IsOverdefined()const;

    void CopyTransform(const skcSketch* other_sketch,
        const omiBlkBitVect& geomIds,
        const gslMatrix& transform,
        skcTransformOp operation,
        omiIntTableInt& vertexMap,
        omiIntTableInt& geomMap,
        omiBlkBitVect vertIds = omiBlkBitVect(),
        double dimensionScale = 1.0);

    ///parameter related functions
    bool IsVariableDimension(int dimId)const;
    skcParameter* GetParameterName(int dimId)const;

    // database related methods

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    //new constructor for database
    skcSketch(const clsReadVisitor& rv);
private:

    skcSketch(const skcSketch& obj, bool recreateDcm);
    void Clear(); // clear out the sketch
    gmlToolGeometry* BuildProfileWire(int prof_index = 1) const;

    void Transform(const omiBlkBitVect& geomIds,
        const gslMatrix& transform,
        skcTransformOp operation,
        omiBlkBitVect vertIds = omiBlkBitVect(),
        double dimensionScale = 1.0);

    void RecoverPointersFromIds();

    // cowMapString2Ptr _parameters;
    // omiIntTablePtr _parameters;
    skcParameterHldList  _parameters; // 24
    skcGeomHldTable _geoms; // 64
    skcVertexHldTable _vertices; // 104
    skcDimHldTable _dimensions; // 144
    skcConstraintHldTable _constraints; // 184
    mutable caxENTITY_LIST _profiles; // 224, 28; 232, 58
    uint _lastgeomid; // 240, 60
    uint _lastvertexid; // 244, 61
    uint _lastdimid; // 248, 62
    uint _lastconstraintid; // 252, 63
    uint _lastParameterid; // 256, 64

    int _xAxisId; // 260, 65
    int _yAxisId; // 264, 66

    double _timestamp; // 272, 34 timestamp


    gslPersistentMatrix _transform; // 280
    gslPersistentMatrix _sketch2grid_transform; // 432 sketch -> grid

    skcDisplayOptions _displayOptions; // 584
    skcViewEnm _viewType; // 744, 186 Normal or Axisym view

    // bounding box of face/model on which this sketch id drawn.
    // To be used if this is sketch is edited. Does not
    // include bbox of sketch itself - get this from the pdo
    gslBBox _baseBBox; // 752

    int    _id; // 848, 212
    void* _dsp; // 856, 107 dimension system pointer.

    bool _is_consistent; // 864

    bool _check_autoconstraint; // 865

    mutable int _skipEval; // 868, 217

    bool _isConvertedFromOldFormat; // 872

private:
    clsUid    m_ClsUid;
};

#endif  // #ifdef Sketch_h