/* -*- mode: c++ -*- */
#ifndef bmeMesh_h
#define bmeMesh_h

//
// SECTION: System includes
//
#include <assert.h>

//
// Begin Local Includes
//
#include <BasicConstants.h>

#include <bmeNodeData.h>
#include <bmeElementData.h>
#include <bmeFEMConnect.h>

#include <bmeTypes.h>
#include <g3dSphere.h>
#include <gslPersistentMatrix.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <cowIntrusiveCountedBase.h>

#include <clsUid.h>
#include <omuPrimEnum.h>

//
// SECTION: Forward Declarations
//
// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class bmeElementClass;
class bmeReinforcementData;
class bmeFEMNodeList;
class bmeFEMElemList;

class aioostream;
class g3dVector;
class gslPoint;
class gslBBox;

//
// SECTION: Method types
//
#ifndef bmeMeshTypeDefined
#define bmeMeshTypeDefined

enum bmeMeshType 
{
    bme_ORPHAN_MESH = 0,
    bme_ODB_MESH,
    bme_NATIVE_MESH,
    bme_INVALID_MESH
};

typedef omuPrimEnum<bmeMeshType, 1> bmeMeshTypePE;

#endif

//
// SECTION: Class Definition
//

class bmeMesh : public cowIntrusiveCountedBase  // for ADOs
{
public:
    // Constructor, Destructor
    bmeMesh(uint Id,                   // Id
        uint num_nodes,            // num-nodes
        utiCoordCont3D& coords,    // coordinates
        uint num_classes,          // num-elem-classes
        bmeElementClass** classes,  // elem classes
        bmeMeshType mt,           // mesh type: Orphan or Native
        uint numDim = 3,              // dimension
        const gslMatrix* tform = NULL);

    bmeMesh(uint Id,                   // Id
        bmeNodeData* arr,
        bmeElementData* earr,
        bmeMeshType mt,           // mesh type: Orphan or Native
        const gslMatrix* tform = NULL);

    bmeMesh(bmeMeshType mt);           // mesh type: Orphan or Native

    // Default constructor needed for object materialization
    bmeMesh();

    // Warning: This constructor does NOT compute the face list
    // even if the original mesh has it. The caller will need to recompute
    // these lists.
    bmeMesh(const bmeMesh&, uint in_id); // copy constructor

    virtual bmeMesh* VirtualCopy() const;

    // Clone function
    bmeMesh* Copy() const { return VirtualCopy(); }

    virtual ~bmeMesh();

    virtual bool HasOrphanElements() const;
    virtual bool HasNativeElements() const;
    virtual bool HasOrphanNodes() const;
    virtual bool AllElementsOrphan() const;
    bool HasNativeNodes() const;
    // TODO: needs to transform extent and normals
    void ApplyTransform(const gslMatrix& t);

    // Transform Related Functions
    const gslMatrix* Transform() const;

    // Access methods
    uint Id() const { return id; }
    bmeMeshType Type() const { return meshType; }

    uint NumNodes() const;
    uint NumElements() const;
    uint Dim() const;

    // Node Array
    const bmeNodeData& NodeData() const { return nodeData.ConstGet(); }
    bmeNodeData& GetNodeData() { return nodeData.Get(); }

    // Get mesh node index given user node label.
    uint  MeshNodeIndex(int userNodeLabel) const;

    // Get Element Class Array
    const bmeElementData& ElementData() const { return elemData.ConstGet(); }
    bmeElementData& GetElementData() { return elemData.Get(); }

    // Element Class Information
    uint  NumElementClasses() const;
    bmeElementClass& ElemClass(uint classIndex);

    const bmeElementClass& ElementClass(uint  classIndex) const
    {
		return elemData.ConstGet().GetClass(classIndex);
    }

    virtual void GetNativeElements(bmeFEMElemList& list) const;
    virtual bmeFEMElemList* GetOrphanElements() const;
    virtual void GetOrphanNodes(bmeFEMNodeList& list, bool) const;
    virtual void GetNativeNodes(bmeFEMNodeList& list) const;

    // Given user element label get mesh element index
    virtual int  GetMeshElemIndexFromLabel(int userElemLabel) const;

    // Given class element index and class index get mesh element index
    uint  GetMeshElemIndexFromClass(uint classElemIndex,
        uint classIndex) const;

    // Reverse lookup. Given mesh element index get the class index and
    // class element index.
    void  GetClassAndElemIndex(uint  meshElemIndex,
        uint& classIndex,
        uint& classElemIndex) const;


    // Reverse lookup. Given mesh element label get the class index and
    // class element index.
    void  GetClassAndElemIndexFromElementLabel(int  userElemLabel,
        uint& classIndex,
        uint& classElemIndex) const;

    // Given the mesh element index get class index.
    uint  GetClassIndex(uint  meshElemIndex) const;

    // Get element index within the class
    uint  GetClassElemIndex(uint meshElemIndex) const;

    // Extent
    const g3dSphere& Extent() const { return nodeData.ConstGet().Extent(); }
    
    gslBBox GetBBox() const;
    
    // Checks if elems in class are on boundary only of mesh region
    virtual bool ElemClassIsPreview(uint classIndex) const { return false; }

    // Print
    /* todo
    void Print (aio_ostream&) const;
    */
    // Time stamp
    double TimeStamp() const { return timeStamp; }

    void SetTimeStamp(double this_time) { timeStamp = this_time; }

    // Computation functions.
    void ComputeFaceList() { faceListModifyCount++; }
    unsigned int FaceListModifyCount() const { return faceListModifyCount; }

    // Utility methods
    uint  ComputeFaceNorml(const bmeElementClass& classObj,
        const uint  classElemNum,
        const uint  faceNum,
        g3dVector& normal) const;

    uint  ComputeFaceNorml(const uint  classIndex,
        const uint  classElemNum,
        const uint  faceNum,
        g3dVector& normal) const
    {
        return ComputeFaceNorml(ElementClass(classIndex), classElemNum, faceNum, normal);
    }

    // inverse connectivity object access
    //creation of inverse connectivity is deferred until first query 
    const bmeFEMConnect* InverseConnectivity() const
    {
		if (!inverseConnectivity)
			const_cast<bmeMesh*>(this)->CreateInverseConnectivity();
		return inverseConnectivity;
    }

    void InvalidateMeshData();

    virtual const bmeReinforcementData* GetReinforcements() const { return 0; }
    virtual bmeReinforcementData* GetReinforcementsNonConst() const { return 0; }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();



    bmeMesh* DeepCopy() const 
    {
        return (bmeMesh*)DDBDeepCopyPtr(this, DynTypeId());
    }


public: // Database interface
    bmeMesh(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void CowDtor(clsIntCOW* cow);

protected:
    bmeMesh(const bmeMesh&);

    bmeNodeDataCOW     nodeData;        // 16, Node Array
    bmeElementDataCOW  elemData;        // 32, Elem Class Array

private:
    
    bmeMeshType  meshType;           // 48, 12 mesh type (orphan/native)

    double timeStamp; // 56, 7

    unsigned int faceListModifyCount; // 64, 16

    // Basic data:
    uint id; // 68, 17

    gslPersistentMatrix transform;	// 72, Transformation gslMatrix   

    double GetTime();

    bmeFEMConnect* inverseConnectivity;

    //creation of inverse connectivity 
    void CreateInverseConnectivity();

    clsUid m_ClsUid;
    //////////////////
    // Hidden
    bmeMesh& operator=(const bmeMesh&);
    int operator==(const bmeMesh&) const;
    int operator!=(const bmeMesh&) const;

    // called by constructor and ReadData
    void Init();

    // Merge the input mesh with this mesh
    // TODO :needs to offset node numbers in connectivity array
    void MergeMesh(const bmeMesh& in_mesh);

    void  AddTransform(const gslMatrix&);
    void  ClearTransform();
};

COWCOW2_DECL(bmeMesh, cowVirtual);


//
// SECTION: Inlines
//

inline uint
bmeMesh::NumNodes() const
{
	return nodeData.ConstGet().NumNodes();
}

inline uint
bmeMesh::NumElements() const
{
    return elemData.ConstGet().NumElements();
}

inline uint
bmeMesh::Dim() const
{
    return nodeData.ConstGet().Dim();
}

inline uint
bmeMesh::MeshNodeIndex(
    int userNodeLabel
) const
{
    return nodeData.ConstGet().GetMeshNodeIndex(userNodeLabel);
}

inline uint
bmeMesh::NumElementClasses() const
{
	return elemData.ConstGet().NumClasses();
}


inline bmeElementClass&
bmeMesh::ElemClass(uint classIndex)
{
    return elemData.Get().GetClassList().Get(classIndex);
}

inline uint
bmeMesh::GetMeshElemIndexFromClass(
    uint classElemIndex,
    uint classIndex
) const
{
    return elemData.ConstGet().GetMeshElemIndexFromClass(classElemIndex, classIndex);
}

// Reverse lookup. Given global element index get the class index and
// element index within the class
inline void
bmeMesh::GetClassAndElemIndex(
    uint  meshElemIndex,
    uint& classIndex,
    uint& classElemIndex
) const
{
    elemData.ConstGet().GetClassAndElemIndex(meshElemIndex, classIndex, classElemIndex);
}

// Get element class index.
inline uint
bmeMesh::GetClassIndex(uint  meshElemIndex) const
{
    return elemData.ConstGet().GetClassIndex(meshElemIndex);
}

// Get element index within the class
inline uint bmeMesh::GetClassElemIndex(uint meshElemIndex) const
{
    return elemData.ConstGet().GetClassElemIndex(meshElemIndex);
}

#endif /* bme_Mesh_h */