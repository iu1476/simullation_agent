/* -*- mode: c++ -*- */
#ifndef rgnKRegionFragment_h
#define rgnKRegionFragment_h
//
// Begin Local Includes
//

#include <brpHitRecord.h>
/* todo
#include <bmgEncodedSurface.h>
*/
#include <cowMapInt2ArrayString.h>
#include <ftrPrimaryObjFragment.h>
#include <ftrPrimaryObjShortcut.h>
#include <gdyTypes.h>
#include <omuVarrayPtr.h>
#include <rgnCTypes.h>
#include <rgnKRegion.h>

//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class omuPrimTuple;
class ftrPrimaryObject;
// todo
class brpGeomSeqIntObj;
class brpSurfSeqIntObj;
class mesSeqIntObj;
class QString;
class gdyCompositeHitSet;
//
// Constants
//

//
// Class definition
//

class rgnKRegionFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    rgnKRegionFragment();
    ~rgnKRegionFragment();

    omuPrimitive* GetSet();
    omuPrimitive* GetSurface();
    omuPrimitive* GetAllSurfaces();
    omuPrimitive* GetAllSets();
    omuPrimitive* GetAllInternalSurfaces();
    omuPrimitive* GetAllInternalSets();



    // uses array of brp_GeomInterfaceObj*
    uint
        InternalGeometrySet(ftrPrimaryObject& po,
            const QString& name,
            const omuVarrayPtr& vertArray,
            const omuVarrayPtr& edgeArray,
            const omuVarrayPtr& faceArray,
            const omuVarrayPtr& cellArray,
            const omuVarrayPtr& refPointArray,
            bool internal = true,
            bool is_reinforcement = false, //not used in 6.7
            const omuVarrayPtr* xVertArray = 0,
            const omuVarrayPtr* xEdgeArray = 0,
            const omuVarrayPtr* xFaceArray = 0,
            bool skinRegion = false,
            bool stringerRegion = false,
            cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

    // uses array of hit records
    uint
        InternalGeometrySetHR(ftrPrimaryObject& po,
            const QString& name,
            const omuVarrayPtr& verts,
            const omuVarrayPtr& edges,
            const omuVarrayPtr& faces,
            const omuVarrayPtr& cells,
            const omuVarrayPtr& refPoints,
            bool internal = true,
            bool is_reinforcement = false, //not used in 6.7
            bool skinRegion = false,
            bool stringerRegion = false,
            cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

    // Element Set
    omuPrimitive* ElementSetFromElementLabels(omuArguments&);

    //Attachment edges set
    omuPrimitive* ElemSetFromFastenerElemLabels(omuArguments&);
    omuPrimitive* FastenerElemLabel2EdgeDict(omuArguments&);

    uint InternalElementSet(ftrPrimaryObject& po,
        const QString& name,
        const omuVarrayPtr& elemObjArr,
        bool internal = true);

    // Kept for backward compatibility -- To be removed
    uint InternalElementSet(ftrPrimaryObject& po,
        const QString& name,
        mesSeqIntObj* elemObj,
        bool internal = true);

    // Node Sets
    omuPrimitive* NodeSetFromNodeLabels(omuArguments&);
    uint InternalNodeSet(ftrPrimaryObject& po,
        const QString& name,
        const omuVarrayPtr& nodeObjArr,
        bool internal = true);

    // multi-purpose keyword-based set constructor
    omuPrimitive* Set(omuArguments&);

    // keyword-based set constructor
    omuPrimitive* SetByColor(omuArguments&);
    //    omuPrimitive* SurfaceByColor(omuArguments &);

        // create set of nodes or set of elements or set containing a mixture
        // of nodes+elements
    uint NodesAndElementsSet(ftrPrimaryObject& po,
        const QString& name,
        const omuVarrayPtr& nodeObjArr,
        const omuVarrayPtr& elemObjArr,
        bool internal = true);

    uint InternalMeshSet(ftrPrimaryObject& po,
        const QString& name,
        const omuVarrayPtr& nodeArr,
        const omuVarrayPtr& elemArr,
        const omuVarrayPtr& elemFaceArr,
        const omuVarrayPtr& elemEdgeArr,
        bool internal = true,
        bool skinRegion = false,
        bool stringerRegion = false);

    uint InternalMeshSet(ftrPrimaryObject& po,
        const QString& name,
        const gdyCompositeHitSet& pickData,
        bool internal = true,
        bool skinRegion = false,
        bool stringerRegion = false);

    // multi-purpose keyword-based surface constructor
    omuPrimitive* Surface(omuArguments&);

    omuPrimitive* SurfaceByMerge(omuArguments&);

    omuPrimitive* SetByMerge(omuArguments&);

    // create geometry surface from VarrayPtrs
    int SurfaceOnGeom(ftrPrimaryObject& po,
        const QString& name,
        omuVarrayPtr& side1FacesArr,
        omuVarrayPtr& side2FacesArr,
        omuVarrayPtr& side12FacesArr,
        omuVarrayPtr& side1EdgesArr,
        omuVarrayPtr& side2EdgesArr,
        omuVarrayPtr& side12EdgesArr,
        omuVarrayPtr& end1EdgesArr,
        omuVarrayPtr& end2EdgesArr,
        omuVarrayPtr& circumEdgesArr,
        bool internal = true);

    // create mesh surface from VarrayPtrs
    int SurfaceOnMesh(ftrPrimaryObject& primaryObj,
        const QString& name,
        omuVarrayPtr& side1ElementsArr,
        omuVarrayPtr& side2ElementsArr,
        omuVarrayPtr& side12ElementsArr,
        omuVarrayPtr& end1ElementsArr,
        omuVarrayPtr& end2ElementsArr,
        omuVarrayPtr& circumElementsArr,
        omuVarrayPtr& face1ElementsArr,
        omuVarrayPtr& face2ElementsArr,
        omuVarrayPtr& face3ElementsArr,
        omuVarrayPtr& face4ElementsArr,
        omuVarrayPtr& face5ElementsArr,
        omuVarrayPtr& face6ElementsArr,
        bool internal = true);


    // Mesh Surface 
    omuPrimitive* MeshSurface(omuArguments&);
    omuPrimitive* MeshSurfaceFromLabels(omuArguments&);
    omuPrimitive* MeshSurfaceFromElsets(omuArguments&);
    uint InternalMeshSurface(ftrPrimaryObject& po,
        const QString& name,
        omuPrimTuple& tuple,
        bool internal = true);

    uint InternalMeshSurface(ftrPrimaryObject& po,
        const QString& name,
        const gdyCompositeHitSet& hits,
        bool internal = true);

    omuPrimitive* GeometrySurface(omuArguments&);

    uint InternalGeometrySurface(ftrPrimaryObject& po,
        const QString& name,
        omuPrimTuple& surfTuple,
        bool internal = true);



    // Utility function to populate varray after reading in the inputs.
    static void PopulateSeqObjArray(
        const omuInterfaceObj* intObj,
        omuPrimTuple& tuple,
        bool useTuple,
        const char* objTypeStr,
        omuVarrayPtr& objArray);

    ///delete multiple sets,surfaces
    omuPrimitive* DeleteSets(omuArguments&);
    omuPrimitive* DeleteSurfaces(omuArguments&);


    //Get Unique Set Name
    omuPrimitive* GetUniqueSetName(omuArguments&);

    // Query and other
    omuPrimitive* RenameSet(omuArguments&);

    // query where 2 sets touch/overlap
    omuPrimitive* ClashSets(omuArguments&);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    bool GetAllGeomObjs(omuPrimTuple& inp_tuple,
        omuVarrayPtr& vertArray,// arrays of geom intobjs
        omuVarrayPtr& edgeArray,
        omuVarrayPtr& faceArray,
        omuVarrayPtr& cellArray,
        omuVarrayPtr& refPtArray)const;

    void GetGeomObjs(omuArguments& args,
        QString varName,
        brpHitRecord::brpCType type,
        omuVarrayPtr& geomArray) const;

    void GetGeomSeqs(omuArguments& args,
        QString varName,
        brpHitRecord::brpCType type,
        omuVarrayPtr& geomArray) const;

    QString GetReinfObjs(omuArguments& args,
        QString varName,
        brpHitRecord::brpCType type,
        omuVarrayPtr& geomArray,
        cowMapInt2ArrayString& reinfNames) const;

    void GetRefPointObjs(omuArguments& args,
        QString varName,
        omuVarrayPtr& geomArray) const;

    QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

    enum rgnKArgTypes 
    {
        rgnKMESH_ELEMENT_ARG = 50,
        rgnKMESH_NODE_ARG,
        rgnKGEOM_VERTEX_ARG,
        rgnKGEOM_EDGE_ARG,
        rgnKGEOM_FACE_ARG,
        rgnKGEOM_CELL_ARG
    };

    void GetEntityArrayAsSeqOrTuple(omuArguments& args,
        rgnKArgTypes arg_type,
        omuVarrayPtr& entArr,
        const QString& keyword);


    void InternalGeomSetsOnFacesFromAttrib(const QString& attribName,
        ftrPrimaryObject& primObj,
        cowListString& attrNames,
        cowListString& featIds);

    omuPrimitive* SetInternalFlagOnSet(omuArguments& args);
    omuPrimitive* SetInternalFlagOnSurface(omuArguments& args);
    omuPrimitive* IsSetInternal(omuArguments& args);
    omuPrimitive* IsSurfaceInternal(omuArguments& args);

private:
    int MeshSetFromLabels(omuArguments&, rgnCSetType, QString&);

    void DeleteGeomIntObjs(omuVarrayPtr& array);
    /* todo
    void AppendSurfaceMap(bmgMapString2ArraySurface& surfMap,
        const rgnKRegion& region,
        gdySurfType surfType) const;

    void GetGeomObjsFromTuple(omuPrimTuple& tuple,
        omuVarrayPtr& geomArray)const;
        */
    void GetRefPointObjsFromTuple(omuPrimTuple& tuple,
        omuVarrayPtr& geomArray)const;

    uint CreateSurface(const omuVarrayPtr& faceHits,
        const omuVarrayPtr& edgeHits,
        ftrPrimaryObject& po,
        const QString& name,
        bool internal);

    void DeleteHitRecords(omuVarrayPtr& hits);

    void CheckGeomSetValidity(const ftrPrimaryObject& po,
        const omuVarrayPtr& verts,
        const omuVarrayPtr& edges,
        const omuVarrayPtr& faces,
        const omuVarrayPtr& cells,
        const omuVarrayPtr& refPoints) const;

    bool IsValidAnalyticalRigidSet(const ftrPrimaryObject& po,
        const omuVarrayPtr& hits)const;

    void CheckClientData(bool DO_FEAT_CHECK = true);

    ftrPrimaryObject* _primaryObj;
};


#endif  // #ifdef rgnKRegionFragment_h