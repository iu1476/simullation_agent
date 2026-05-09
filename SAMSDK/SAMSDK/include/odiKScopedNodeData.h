#ifndef odiKScopedNodeData_h
#define odiKScopedNodeData_h

// Begin local includes
#include <bmeNodeData.h>
#include <odiKBaseInstance.h>
#include <cowList.h>
#include <clsxo1DArrayList.h>
#include <cowIntTableInt.h>

#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class resScopedCoordOverride;

struct odiKScopedNodeEntry
{
    odiKScopedNodeEntry();
    int meshNodeIndex;
    odiKBaseInstanceShortcut sc;
    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    odiKScopedNodeEntry(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
private:
    clsUid m_ClsUid;
};

COWCOW_DECL(odiKScopedNodeEntry);

struct odiKNodeMapEntry
{
    odiKNodeMapEntry();
    bool native;
    int meshNodeIndex;
    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    odiKNodeMapEntry(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

COWCOW_DECL(odiKNodeMapEntry);

//COW_LIST_DECL(odiKScopedNodeEntry, odiKScopedNodeList);
//COW_LIST_DECL(odiKNodeMapEntry, odiKNodeMap);
CLSxo1DARRAYLIST_DECL(odiKScopedNodeEntry, odiKScopedNodeList);
CLSxo1DARRAYLIST_DECL(odiKNodeMapEntry, odiKNodeMap);

class odiKScopedNodeData : public bmeNodeData
{
    friend class resScopedCoordOverride;
public:
    odiKScopedNodeData(const utiCoordCont3D& coords,
        unsigned int numDim = 3);

    odiKScopedNodeData(const bmeNodeData& nodeData);

    odiKScopedNodeData(unsigned int numDim = 3,
        unsigned int initSize = 32);

    odiKScopedNodeData(const utiCoordCont3D& coords,
        const odiKScopedNodeList& importedNodes,
        unsigned int numDim = 3);

    virtual bmeNodeData* Copy() const;

    virtual ~odiKScopedNodeData();

    int GetUserNodeLabel(unsigned int meshNodeIndex) const;
    const odiKBaseInstanceShortcut& GetPartInstance(int meshNodeIndex) const;
    int GetImportedMeshNodeIndex(unsigned int meshNodeIndex) const;

    unsigned int GetMeshNodeIndex(int userNodeLabel) const;

    bool IsNativeNode(int meshNodeIndex) const;
    int NumNativeNodes() const { return coordinates.NumCoord(); }

    // Get the mesh index for scoped nodes
    int GetMeshNodeIndex(int userNodeLabel,
        const odiKBaseInstanceShortcut& sc) const;

    unsigned int NumNodes() const;

    bool GetNodalCoord(unsigned int meshNodeIndex,
        float& x,
        float& y,
        float& z) const;

    bool GetNodalCoord(unsigned int meshNodeIndex,
        float& x,
        float& y) const;

    bool AreNodesEqual(unsigned int meshNodeIndex1,
        unsigned int meshNodeIndex2,
        float tolerance) const;

    const utiCoordCont3D& CoordContainer() const;

    utiCoord3D operator[](unsigned int meshNodeIndex) const;

    bool DeleteNode(unsigned int meshNodeIndex);

    void AppendNode(float x,
        float y,
        float z = 0.0);

    void AppendNodes(const bmeNodeData& nodeData);
    void AppendNodes(const utiCoordCont3D& coordList);

    bool SetNodalCoord(unsigned int meshNodeIndex,
        float x,
        float y,
        float z = 0.0);

    bool AppendScopedNode(int userNodeLabel,
        const odiKBaseInstanceShortcut& sc,
        const ddrDdbContainer& ddbCont);

    bool AppendScopedNodes(const odiKScopedNodeList& scopedNodes);

    odiKScopedNodeData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    odiKNodeMap nodeMap; // 232
    odiKScopedNodeList scopedNodes; // 280
    cowIntTableInt expandedNativeNodeMap; // 328 Maps native node user labels to expanded node index

    odiKScopedNodeData& operator=(const odiKScopedNodeData&);

private:
    clsUid m_ClsUid;
};

#endif