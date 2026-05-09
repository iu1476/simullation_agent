/* -*- mode: c++ -*- */
#ifndef gmlGeometricModel_h
#define gmlGeometricModel_h

//
// Includes
//
#include <assert.h>
#include <stddef.h>

// Begin local includes


#include <caxStruct.h>
#include <caxEnum.h>
#include <bdoTheory.h>
#include <bdoTypes.h>
#include <cowListInt.h>
#include <cowMap.h>
#include <omiIntTable.h>
#include <omiBlockedArrayPtr.h>
#include <QString>
#include <nexExceptionHandling.h>
#include <ftrPersId.h>
#include <gmlBody.h>
#include <gmlFacilityTag.h>
#include <gmlGeometricModelVarray.h>
#include <gmlToolGeomVarray.h>
#include <gmlListPoint.h>
#include <gslPersistentMatrix.h>
#include <gslBBox.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <gslUtils.h>
#include <idbUtils.h>
#include <omuObjVarray.h>
#include <omuTableInt.h>
#include <omuVarrayPtr.h>
#include <gmlListComponent.h>
#include <gmlCompType.h>
#include <gmlVirtualCompIntegrator.h>
#include <gmlIdChangeMaps.h>
#include <caxCoedgeMpTable.h>
#include <HashTable.h>
#include <clsUid.h>
#include <cowIntrusiveCountedBase.h>
#include <omiBlkBitVect.h>
#include <omuVarray.h>

// End local includes

class clsWriteVisitor;

class QString;
class gmlShellGeometry;
class gmlGeometricComponent;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlVertexGI;
class gmlCellGI;
class attAttrib;
class caxCoedgeMpTable;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

typedef gmlGeometricComponent* (*CompConstructor)(gmlGeometricModel&, void*);
//
// Constants
//

typedef gmlGeometricComponent* gmlGeometricComponentP;

typedef HashTable<ftrPersId, gmlGeometricComponentP> gmlComponentTable;

#define gmlCAX_TO_FTR_PERSID(c,f)\
 f._pers_id = c.pers_id; f._feature_id = c.feature_id; f._body_id = c.body_id;

#define gmlFTR_TO_CAX_PERSID(c,f)\
 f.pers_id = c._pers_id; f.feature_id = c._feature_id; f.body_id = c._body_id;


//_cax_good_body
// Class definition
//

class gmlGeometricModel : public cowIntrusiveCountedBase
{

	friend class gmlVirtualCompIntegrator;

public:

	gmlGeometricModel();

	// Destructor
	virtual ~gmlGeometricModel();

	// creates a model corr. to an body with caxBODY
	gmlGeometricModel(
		caxBODY* pCaxBdy,
		bool isGoodBdy,
		bool origGoodBdy,
		caxBodyPrecision caxPresTyp,
		int granularity = gsl_Coarse
	);

	bool Recreate();

	// Constructors for performing Midpoint Subdivision for meshing
	gmlGeometricModel(
		const gmlFaceGI*,
		caxCoedgeMpTable**,
		int,
		const gmlVertexGI**
	);

	gmlGeometricModel(caxBODY* pCaxBdy);

	// Operators 
	gmlGeometricModel& operator=(const gmlGeometricModel&);
	bool operator==(const gmlGeometricModel& obj) const {
		return &obj == this;
	}
	bool operator!=(const gmlGeometricModel& obj) const {
		return &obj != this;
	}

	// Member functions
	bool GetIfAuxGeom()const { return _is_an_aux_gm; }
	void SetBodyAndBBox(caxBODY* pCaxBdy, bool isGoodBdy, bool origGoodBdy,
		caxBodyPrecision caxPresTyp, bool bfacet, int nBody = 0);
	// BEGIN CODE GRABBER BLOCK
	// public query functions

	// domain represents an array of acis entity pointers
	// domain=0 implies that full gm will be the domain
	void SelectByFeatAngle(int seed, gmlCompType type, double angle,
		bool external, bool internal,
		gmlListComponent& out,
		const omuVarrayPtr* domainArray = 0) const;

	// *WARNING* supported only for faces
	void SelectByCurvature(int seed, gmlCompType type,
		bool external, bool internal,
		omiBlkBitVect& out) const;

	// does lower-dimension entity bound higher-dimension entity
	bool IsBoundingEntity(int lower_id, gmlCompType lower_type,
		int higher_id, gmlCompType higher_type) const;

	void MassProps(double* volume,
		gslPoint& cofg,
		gslMatrix& inertia,
		double accuracy = 1e-6,
		int nBody = 0) const;

	attAttrib* GetAttrib() const;

	void SetAttribHook(attAttrib*);

	int BodyDimension() const;

	int Granularity() const { return _granularity; }
	void SetGranularity(int granularity) { _granularity = granularity; }
	// caller owns list, components are appended to list

	bool GetInvalidEntityList(gmlListComponent& out,
		bool print_results = false,
		int level = 0,
		bool reportFacetErrors = false,
		bool includeRefRep = false) const;
	void GetTolerantEntityList(gmlListComponent& out) const;
	void GetTolerantToValueEntityList(double minValue, gmlListComponent& out) const;
	void GetFreeEdgeEntityList(gmlListComponent& out) const;
	void GetShortEdgeEntityList(double minLength, gmlListComponent& out) const;
	void GetMinAreaFaceEntityList(double minArea, gmlListComponent& out) const;
	void GetMinAngleEdgeFaceList(double minAngle, gmlListComponent& out) const;
	double GetMaxGapValue() const;

	//Dhiraj (10/08): this method currently works only for attachment lines
	//however, extend this as you need more from this method, feel free to
	//modify the signature and the client code
	bool GetEntsWithStringAttrib(const QString& iAttribName,
		gmlCompType, //filter to minimize the search
		gmlListComponent& oEnts,
		bool iIsAttachmentLines = false) const;



	static int gmlHASH_RANGE;

public:

	// *** TOPOLOGICAL INTERROGATION *** //

	void GetSolidCells(gmlListComponent& out, bool include_ref_body = true) const;
	void GetShellFaces(gmlListComponent& out) const;
	void GetShellEdges(gmlListComponent& out) const;
	void GetWireCoedges(gmlListComponent& out) const;
	void GetAttachmentPts(gmlListComponent& out) const;
	void GetAttachmentLines(gmlListComponent& out) const;
	void GetAllAttachments(gmlListComponent& out) const;

	// not efficient. Use the direct access methods below
	int GetGMFaces(gmlListComponent& out, bool include_ref_body = true) const;
	int GetGMCoedges(gmlListComponent& out, bool include_ref_body = true) const;
	int GetGMVertices(gmlListComponent& out, bool include_ref_body = true) const;
	int GetGMComps(gmlCompType type, gmlListComponent& out, bool include_ref_body = true) const;

	const gmlListComponent& GetCells()const { return _cell_list; }
	const gmlListComponent& GetFaces()const { return _face_list; }
	const gmlListComponent& GetCoedges()const { return _coedge_list; }
	const gmlListComponent& GetVertices()const { return _vertex_list; }
	const gmlListComponent& GetComps(gmlCompType type)const;

	void EdgeVertices(uint id, omiBlkBitVect& verts) const;
	void EdgeVertices(uint id, omuVarrayInt& verts) const;
	void FaceEdges(uint id, omuVarrayInt& verts) const;
	void CellFaces(uint id, omuVarrayInt& verts) const;

	int NumberOfSolidFaces() const;
	int NumberOfSolidEdges() const;
	int NumberOfWireEdges() const;
	int NumberOfShellFaces() const;
	int NumberOfShellEdges() const;

	int NmrAttachments() const;
	int NmrAttachmentPts() const;
	int NmrAttachmentLines() const;

	int NumberOfCells() const { return _cell_list.Length(); }
	int NumberOfFaces() const { return _face_list.Length(); }
	int NumberOfCoedges() const { return _coedge_list.Length(); }
	int NumberOfEdges() const;
	int NumberOfVertices() const { return _vertex_list.Length(); }


	// get a gmlFaceGI by passing an index, starts at 1
	const gmlFaceGI* GetFace(const int) const;
	const gmlCoedgeGI* GetCoedge(const int) const;
	const gmlCellGI* GetCell(const int) const;
	const gmlVertexGI* GetVertex(const int) const;


	int NumberOfLumps() const;
	int NumberOfCellsInLump(const int lump_i, int nBody = 0) const;
	const gmlCellGI* FirstCellInLump(const int lump_i) const;

	///get topological info
	void GetTopoInfo(
		const omiBlkBitVect*& wireEdgeIds,
		const omiBlkBitVect*& shellEdgeIds,
		const omiBlkBitVect*& solidEdgeIds,
		const omiBlkBitVect*& shellFaceIds,
		const omiBlkBitVect*& solidFaceIds,
		const omiBlkBitVect*& vertexIds,
		const omiBlkBitVect*& cellIds) const;

	/// Dump Information to CLI on topological entities
	void Info(QString&, cowListInt&) const;

	void GetCaxBodyStatus(int* pGood, int* pOrigGood, caxBodyPrecision* pCond) const;
	void SetCaxGoodBody(bool pGood);


public:
	const gslMatrix* RigidTransform() const {
		return (&_rigid_transform);
	}

	bool WriteAcis(const QString&) const; // file name

	// generate graphical representation of coedges in this GM
	void GenerateCoedgeSMControls() const;
	void GenerateCoedgeSMControls(int&, // returned # of edges 
		int*&, // returned coedge ids
		int*&, // returned points per edge
		double*&) const; // returned coords

public:
	void GenerateFacets(int granularity, bool refacet,
		bool use_cached_face_points = false);

	void RemoveFacets(bool faces, bool coedges, bool vertices, bool genFacetsOnDemand = false);
	// use cached points only when sure

	const gmlInterestingPoint* FindInterestingPoint(
		const int) const; // IP id, starts at 1
	gmlCoedgeGI* FindCoedgeByVtxPersIds(caxPersId id1, caxPersId id2) const;
	gslBBox GetBBox() const;
	void ComputeBBox();

	void PushFeatureIds(uint inst_id);

	void* OwningBody() const;

	// get and set the acis representation of the body
	// With caxBODY
	int NumCaxBodies() const { return _caxbodies.Length(); }
	caxBODY& GetCaxBody(int n = 0)
	{
		assert(n < NumCaxBodies() && "No caxBODY with specified id");
		gmlCaxBody* gmlBody = (gmlCaxBody*)_caxbodies[n];
		return (gmlBody->GetCaxBody());
	}

	const caxBODY& GetCaxBody(int n = 0)const
	{
		assert(n < NumCaxBodies() && "No caxBODY with specified id");
		gmlCaxBody* gmlBody = (gmlCaxBody*)_caxbodies[n];
		return (gmlBody->GetCaxBody());
	}

	void DeleteCaxBody(int n = 0);


	bool CheckModel(bool print_results = true,
		int level = 0,
		bool reportFacetErrors = false,
		bool includeRefRep = false) const;// sanity check for model

	// deep copy
	gmlGeometricModel* Copy(bool copy_is_aux_gm = false) const;
	gmlGeometricModel(const gmlGeometricModel&, bool copy_is_aux_gm = false);

	// instance creation 
	gmlGeometricModel* CreateInstance(int // mod op id
	) const;

	// persistent (feature-based) id
	uint GetPID() const;

	uint GetNumIPs() const;


	// returns one coedge for each edge
	int GetEdgeCoedges(gmlListComponent&) const;
	int GetInterestingPoints(gmlListPoint&) const;


	void Transform(const gslMatrix&);

	void ApplyTransform(); // move transform to ACIS

	void ClearTransform();



	gslBBox GetDatumBBox(const gslBBox& geom_box) const;

	void GetDatumPoints(const gslMatrix& trans, omuVarrayPtr& points,
		omuVarrayInt& feat_ids) const;

	uint NmrDatums() const;
	void GetDatumIds(cowListInt& ids) const;
	uint NmrCsys() const;


	// REF POINT QUERIES
	// if idFilter=0, use all ref points
	gslBBox GetRefPointsBBox(const omiBlkBitVect* idFilter = 0) const;
	void GetRefPoints(const gslMatrix& trans, gslArrayPoint& points,
		omuVarrayInt& feat_ids) const;
	int NmrRefPoints() const;
	void GetRefPointsIds(cowListInt& ids) const;
	bool RefPointExists() const;
	void RemoveRefPoint(int feat_id);
	void AppendRefPoint(const gslPoint& pnt, int feat_id, int nodeLabel,
		const QString& displayName,
		const QString& instName);
	bool GetFirstRefPoint(gslPoint& pnt, int& feat_id,
		int& nodeLabel, QString& instName) const;
	bool GetRefPoint(gslPoint& pnt, int feat_id,
		int& nodeLabel, QString& displayName,
		QString& instName) const;

public:
	void Clean();

	void CleanFacetAttr();

	void AddComponent(gmlGeometricComponent* const);

	// With caxBODY
	void GenerateComponents(bool allNew = false, bool use_cached_face_points = false, bool generate_facets = true);


	// With caxBODY
	void GenerateCompsReportChange(gmlListComponent& gained,
		gmlListComponent& lost,
		bool allNew = false);
	bool AttachCells();

	void LogAffectedGC(gmlGeometricComponent* gc);
	void UpdateAffectedGcList();

	bool HasVirtualTopology() const { if (_vci == 0) return false; return _vci->HasVirtualComps(); }
	void ReleaseVirtualEntities();
	void RecaptureVirtualEntities();
	void IntegrateVirtualComponents();
	// Integrate and update display group maps.
	void IntegrateVirtualComponents(const cowListInt& child_face_ids,
		const cowListInt& soft_child_coed_ids,
		const cowListInt& soft_child_vx_ids);
	const gmlVirtualCompIntegrator* GetVCI() const { return _vci; }
	void SetVCI(gmlVirtualCompIntegrator* new_vci) { _vci = new_vci; }

	uint EdgeToCoedge(uint id) const;
	uint CoedgeToEdge(uint id) const;

	/// 
	void AddAndSynchPersIds(
		ftrFeatureList* fl); ///< feature list is passed in to track parent->children
	////< if that tracking is not needed , pass in NULL

	// Functions for partition support
	// Split affected GCs are logged by split methods.
	int NumSplitAffectedGCs() const;
	gmlListComponent& NonConstGetSplitAffectedGCs();
	gmlListComponent& GetSplitAffectedGCs() const;
	void ClearSplitAffectedGcList();
	void SetManageSplitAffectedGCs(bool tf);
	bool SplitAffectedGCsAreManaged() const;


	void SetTheory(const bdoTheory& theory) { _theory = theory; }
	bdoSpace GetSpace() const { return _theory.space; }
	bdoAnalysis GetAnalysis() const { return _theory.analysis; }
	bool IsAnalysis(bdoAnalysis analysis) const { return (_theory.analysis == analysis); }
	bdoType GetType() const { return _theory.type; }
	bool HasTwistDof() const { return _theory.twistDof; }
	bdoTheory GetTheory()const { return _theory; }
	// Messaging/database interface

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();


	gmlGeometricModel* DeepCopy() const {
		return (gmlGeometricModel*)DDBDeepCopyPtr(this, DynTypeId());
	}




	const gmlGeometricComponent*
		ComponentByPersId(const caxPersId,
			gmlCompType type,
			bool parent) const;

	const gmlGeometricComponent*
		ComponentByPersId(const caxPersId parent_id,
			const caxPersId entity_id,
			gmlCompType type) const;


	static int GetTotalNumberOfGmsInSession();

protected:
	void GenerateIPs();
	void DeleteIPs();

	void GenerateEdgeCoedgeTables();
	void DeleteEdgeCoedgeTables();

	void AddInterestingPoint(
		gslPoint&,  // IP coords
		caxIPRules,  // rule type
		gslPoint&,  // optional proj point
		const gmlVertexGI* = NULL, // optional vertex
		const gmlCoedgeGI* = NULL); // optional coedge

	void AddToComponentTables(gmlGeometricComponent* comp,
		gmlCompType type);


	// called after persistent ids have been assigned to components
	void GenerateComponentTable();



public:
	void CleanTransientAttribs();

	// Will assign the passed in body to a new caxBODY.
	// To replace an existing body use replace=true and specify
	// the id of the body to be replaced. If the specified id
	// does not exist, a new body will be created and appended
	caxBODY& CreateAndAppendCaxBody(
		caxBODY* pCaxBdy,
		bool replace = false,
		int nBody = 0
	);

protected:
	void Init();

	// With caxBODY
	void Create(caxBODY* pCaxBdy, bool isGoodBdy, bool origGoodBdy, caxBodyPrecision caxPresTyp);

	// Not used in the class except for db read/write
	//caxBODY _caxbody;

	// With caxBODY
	void CopyComponents(const gmlGeometricModel& orig_gm, caxBODY* pCaxBdy, bool isGood);

	void AddToListCheckVirtuals(const gmlGeometricComponent*,
		gmlListComponent&) const;

	void AddToListCheckVirtuals(caxENTITY_LIST&, gmlListComponent&) const;
	void AddToList(caxENTITY_LIST&, gmlListComponent&) const;

public:

	void ResetOriginalGCs();
	void SynchOriginalGCIndices();
	void UpdateCompList(
		gmlCompType comp_type,
		caxENTITY* kernel_comp,
		int count,
		CompConstructor,
		gmlListComponent& gained,
		gmlListComponent& lost,
		bool allNew
	);

	bool OK();

	void ClearTmpFlag() {}
	bool GoodBody() const { return _good_body; }
	void SetGoodBody(bool tf);

	gmlIdChangeMaps& GetIdChangeMaps() { return idChangeMaps; }
	const gmlIdChangeMaps& ConstGetIdChangeMaps()const { return idChangeMaps; }

	const omuVarrayPtr& EdgeToCoedgeMap()const { return _edge_to_coedges; }
	const omuTableInt& CoedgeToEdgeMap()const { return _coedge_to_edge; }

	// END CODE GRABBER BLOCK 

private:
	void TrackDisplayGroupIdMaps();
	void GenerateDisplayGroupIdMaps(const gmlListComponent&);
	void InitializeOriginalGcList(gmlCompType comp_type, gmlListComponent& orig_gc_list);
	void SetGcTableSize();
	void DeleteComponents(const gmlListComponent&);
	void StoreTopologyBitVectors();

public:
	// following are public till the 'originally_good_body' confusion
	// is cleared up. There are too many good_body flags being stored!
	// Holds the pointer to the kernel body
	bool _cax_good_body; // 16
	bool _cax_originally_good_body; // 17
	caxBodyPrecision _cax_tolerant; // 20, 5

protected:
	// A bunch of caxBODYs. Stored to the database using _caxbody below
	omuVarrayPtr _caxbodies; // 24

private:
	// private variables
	attAttrib* _attrib_hook; // 56, 7
	gmlListComponent _split_affected_gcs; // 64
	bool _manage_split_gcs; // 120
	gslBBox _bbox; // 128, current xform matrix that
	gslPersistentMatrix _rigid_transform; // 224, current xform matrix that
	// positions this GM in its lcs
	// objects assoc. w/ this GM
	// maps components by persid
	// array of points on faces..
	gslArrayPoint _face_points; // 376
	gmlComponentTable* _parent_persid_gc_table[5]; // 424
	gmlComponentTable* _persid_gc_table[5]; // 464
	int local_gmlhash_range[5]; // 504, 126; 508, 127; 512, 128; 516, 129; 520, 130

protected:
	gmlListComponent _vertex_list; // 528
	gmlListComponent _face_list; // 584
	gmlListComponent _coedge_list; // 640
	gmlListComponent _cell_list; // 696

	// use for quickly knowing which body ids
	// have been used. Not saved to db
	omiBlkBitVect usedBodyIds; // 752

	//used for fast access in brp_Body
	omiBlkBitVect wireEdgeIds; // 800
	omiBlkBitVect shellEdgeIds; // 848
	omiBlkBitVect solidEdgeIds; // 896

	omiBlkBitVect shellFaceIds; // 944
	omiBlkBitVect solidFaceIds; // 992

	omiBlkBitVect vertexIds; // 1040
	omiBlkBitVect cellIds; // 1088
private:
	gmlListPoint _interesting_point_list; // 1200

	bdoTheory _theory; // 1256

	omuTableInt _coedge_to_edge; // 1288, coedge id--> edge num
	omuVarrayPtr _edge_to_coedges; // 1320, edge num--> coedge id array

	int _granularity; // 1352, 338
	bool _good_body; // 1356
	bool _ips_computed; // 1357
	bool _is_an_aux_gm; // 1358

	gmlVirtualCompIntegrator* _vci; // 1360, 170
	gmlIdChangeMaps idChangeMaps; // 1368

	/* temporary reference points*/
	gslArrayPoint rpPoints;
	cowListInt rpIds;
	cowListInt rpNodeLabels;
	cowListString rpDispNames;
	cowListString rpInstNames;


public:

	// Messaging/Database interface
	static void CowDtor(clsIntCOW*);
	gmlGeometricModel(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:

	clsUid m_ClsUid;
	clsUid m_BodyBlobClsUid;
};

// Instantiators for class gmlGeometricModel

#endif // #ifdef gmlGeometricModel_h