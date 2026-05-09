/* -*- mode: c++ -*- */
#ifndef mgnKMeshFragment_h
#define mgnKMeshFragment_h

//
// Begin Local Includes
//
#include <ftrPrimaryObjFragment.h>
#include <cowListString.h>
#include <cowListUint.h>
#include <gmlInstanceGC.h>
#include <mgnKSymConst.h>
#include <omuPrimStrDictionary.h>
#include <bmeMesh.h>

// End local includes

//
// Forward Declarations
//
class omuPrimTuple;
class omuArguments;
class omuPrimTuple;

class ftrPrimaryObject;
class ftrFeatureList;

class utlRegionMassProps;
class mgnKMassPropertiesDriver;
class mgtMeshPart;
class mgtMeshPartArray;
class ftrEvaluatedRep;
class brpGeomSeqIntObj;
class gdyCompositeHitSet;

//
// Class definition
//

class mgnKMeshFragment : public ftrPrimaryObjFragment
{
public:
    //////////////////////////////////////////////////
    // Constructors, Destructor

    mgnKMeshFragment();

    ~mgnKMeshFragment();

    static const char* TypeName();

    //////////////////////////////////////////////////
    // Override virtuals for delagation to the toolsets
    //
    virtual omuPrimitive* CallMethod(const char*, const char*,
        omuArguments&) const;

    virtual QString CommandPath(const QString& path,
        const QString& method,
        omuArguments& args) const;

    virtual cowListString MethodList() const;

    //////////////////////////////////////////////////
    // Methods

    omuPrimitive* SeedPart(omuArguments&);
    omuPrimitive* SeedPartInstanceBySolution(omuArguments&);
    omuPrimitive* SeedEdgeByNumber(omuArguments&);
    omuPrimitive* SeedEdgeBySize(omuArguments&);
    omuPrimitive* SeedEdgeByBias(omuArguments&);
    omuPrimitive* DeleteSeeds(omuArguments&);
    omuPrimitive* GetEdgeSeeds(omuArguments&);
    omuPrimitive* GetPartSeeds(omuArguments&);
    omuPrimitive* SetSeedConstraints(omuArguments&);

    omuPrimitive* GenerateMesh(omuArguments&);
    omuPrimitive* GetIncompatibleMeshInterfaces(omuArguments&);
    omuPrimitive* DeleteMesh(omuArguments&);
    omuPrimitive* QueryMesh(omuArguments&);
    omuPrimitive* DeletePreviewMesh(omuArguments&);
    omuPrimitive* GetMeshStats(omuArguments&);
	omuPrimitive* VerifyMeshQuality(omuArguments&);
	omuPrimitive* Remesh(omuArguments&);

    omuPrimitive* SetMeshControls(omuArguments&);
    omuPrimitive* GetMeshControl(omuArguments&);
    omuPrimitive* SetLogicalCorners(omuArguments&);
    omuPrimitive* SetSweepPath(omuArguments&);
    omuPrimitive* SetPartElementTypes(omuArguments&);
    omuPrimitive* SetElementType(omuArguments&);
    omuPrimitive* GetElementType(omuArguments&);
    omuPrimitive* ComputeShapeVariations(omuArguments&);
    omuPrimitive* GetNodalSeedPositionMismatch(omuArguments&);
    omuPrimitive* CreateMeshPart(omuArguments&);
    omuPrimitive* GetNumberIncompatibleInterfaces(omuArguments&);

    omuPrimitive* GenerateBottomUpSweptMesh(omuArguments&);
    omuPrimitive* GenerateBottomUpExtrudedMesh(omuArguments&);
    omuPrimitive* GenerateBottomUpRevolvedMesh(omuArguments&);

    omuPrimitive* CleanUpMeshProps(omuArguments&);
    omuPrimitive* DebugMeshProps(omuArguments&);

    omuPrimitive* AssociateMeshWithGeometry(omuArguments&);

    omuPrimitive* GetMassProperties(omuArguments&);

    omuPrimitive* CreateVirtualTopology(omuArguments&);
    omuPrimitive* PreviewCreateVirtualTopology(omuArguments& args);

    omuPrimitive* UpdateReinfFindAtPts(omuArguments&);

    omuPrimitive* GetUnmeshedRegions(omuArguments&);
    omuPrimitive* QueryMeshInfo();
    // Members
    omuPrimitive* IsLoaded() const;

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

private:

    gmlInstanceGC GetInstanceGC(const ftrEvaluatedRep*,
        omuPrimTuple&) const;

    gmlInstanceGC GetInstanceGC(const ftrEvaluatedRep* the_eval_rep,
        omuArguments& region_tuple,
        const QString& keyword) const;

    void GetRegions(omuPrimTuple& region_tuple,
        mgtMeshPartArray& parts,
        gmlListInstanceGC& regions,
        bool& is_part_region);

    bool GetBodyRegions(omuPrimTuple& region_tuple,
        gdyCompositeHitSet& hitset);

    void GetGCs(omuPrimTuple& gc_tuple,
        ftrFeatureList* flist,
        gmlListInstanceGC& gcs) const;

    static void GetGCs(const gdyCompositeHitSet& hitSet,
        const ftrPrimaryObject* po,
        gmlListInstanceGC& igcs,
        cowListUint& layerIds);

    void GetEdges(omuPrimTuple& gc_tuple,
        ftrFeatureList* flist,
        gmlListInstanceGC& gcs) const;

    void ParseEdgesForBias(omuArguments& args,
        bool& use1, bool& use_seq1, bool& none_edge1,
        bool& use2, bool& use_seq2, bool& none_edge2,
        const brpGeomSeqIntObj*& edge_seq1, omuPrimTuple& edge1_tuple,
        const brpGeomSeqIntObj*& edge_seq2, omuPrimTuple& edge2_tuple,
        const QString& name1, const QString& name2) const;

    void GetBiasedCoedgesAndSenses(omuPrimTuple& all_edge_tuple,
        gmlListInstanceGC& coedge_igc_list,
        bool*& senses);

    void GetBiasedCoedgesAndSenses(bool use_end1,
        bool use_seq1,
        bool use_end2,
        bool use_seq2,
        const brpGeomSeqIntObj* edge_seq1,
        omuPrimTuple& edge1_tuple,
        const brpGeomSeqIntObj* edge_seq2,
        omuPrimTuple& edge2_tuple,
        gmlListInstanceGC& coedge_igc_list,
        bool*& senses);

    // Check if the primary object is an assembly (versus a part)
    bool POIsAssembly() const;

    // Check if all the represented parts are modifiable (e.g. not lightweight
    // instances or part instanced heavyweight) and throw exception if needed.
    void CheckModifiableParts(const mgtMeshPartArray& parts) const;
    void CheckModifiableParts(const gmlListInstanceGC& gcs) const;

    // Convert a hit array to a composite hit set
    void ConvertHits(const omuVarrayPtr& hits,
        gdyCompositeHitSet& compHitSet) const;

    void GetRegionOrPartOrInstanceHitSet(omuPrimTuple& region_or_part_or_instance_tuple,
        mgnKMassPropertiesDriver* ipMassPropsDriver,
        gdyCompositeHitSet*& opHitSet);

    omuPrimStrDictionary* PostProcessMassPropResults(const utlRegionMassProps& iMassProps,
        omiBlkBitVect iErrors,
        bool iIsAxisymmetric,
        bool iUserDensity,
        bool iUserThickness,
        bool iShellFaces = false,
        bool i2DSolidFaces = false) const;

    void GetMeshParts(omuPrimTuple& region_tuple,
        mgtMeshPartArray& parts);

    bool AsIsUsedOk(const gmlListInstanceGC& coedge_igc_list) const;

    omuPrimitive* QueryPartMeshInfo(const bmeMesh* mesh);

    mutable ftrPrimaryObject* _primaryObject;
};

#endif  // #ifdef mgnKMeshFragment_h