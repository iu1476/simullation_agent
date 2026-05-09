/* -*- mode: c++ -*- */
#ifndef mshDiscreteEntity_h
#define mshDiscreteEntity_h

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <gdyTypes.h>
#include <gslPoint.h>
#include <gmlCompType.h>
#include <cowListInt.h>
#include <clsUid.h>
//
// Constants
//

//
// Class definition
//

class ftrFeatureList;
class gmlGeometricComponent;
class gmlGeometricModel;
class bmeFEMNodeList;
class bmeFEMElemList;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshDiscreteEntity
{
public:
    // Constructors, Destructor

    mshDiscreteEntity();
    mshDiscreteEntity(const gmlGeometricComponent* gc);
    mshDiscreteEntity(const gmlGeometricComponent* gc,
        const gslPoint& gc_pt);

    mshDiscreteEntity(const mshDiscreteEntity&);

    mshDiscreteEntity(const gmlGeometricComponent* gc,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements);

    mshDiscreteEntity(const gmlGeometricComponent* gc,
        const gslPoint& gc_pt,
        const uint number_of_nodes,
        const uint number_of_elements,
        const uint* nodes,
        const uint* elements);

    virtual ~mshDiscreteEntity();

    void ClearContents(); // Empty out the discrete entity.

// Operators 

    mshDiscreteEntity& operator=(const mshDiscreteEntity&);
    bool operator==(const mshDiscreteEntity&) const;
    bool operator!=(const mshDiscreteEntity&) const;

    // Member functions

        // printing
    virtual void Print() const;

    void SetPoint(const gmlGeometricComponent* gc);
    void GetPoint(gslPoint& pnt) const;

    // the following set methods apply a shallow copy. Only pointers
    // are copied.
    void SetNodesIndices(const uint num,
        uint* nodes);

    void SetElementsIndices(const uint num,
        uint* elements);

    // SetDataMembers applies a shallow copy. Only, pointers are copied
    void SetDataMembers(const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    // set a single field of the array nodesIndices
    void SetNode(const uint node, const uint pos);

    // set a single field of the array elementsIndices
    void SetElement(const uint element, const uint pos);

    virtual void RemoveNode(uint node_id);

    virtual void RemoveElement(uint elem_id);
    virtual void RemoveElements(const cowListInt& elem_ids);

    // When adding, face and edge codes 
    // are computed by another means. 
    virtual void AddNode(uint node_id);
    virtual void AddNodes(const cowListInt& node_ids);
    virtual void AddElement(uint elem_id);
    virtual void AddElements(const cowListInt& elem_ids);

    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    virtual void RemoveAndRewireElemIds(const cowListInt& map);

    // Rewire following deletion of a node or element.
    virtual bool RewireNodeIds(const cowListInt& map);

    virtual void RewireElemIds(const cowListInt& map);

    // virtual method to get codes (face- or edge-code)
    virtual const qint8* GetCodes() const;

    virtual bool Update(ftrFeatureList*, uint) = 0;

    virtual void UpdateIdFromPtr() = 0;

    virtual bool UpdateBackPointer() { return true; };

    virtual uint GetGcId() const = 0;

    static int ConvertToFaceCode(gdySurfType st);

    bool IsNodeMember(const uint node_id) const;
    bool IsElementMember(const uint elem_id) const;

    bool AreAllNodesMembers(const uint* node_ids,
        const uint num_nodes) const;

    bool AreAllElementsMembers(const uint* elem_ids,
        const uint num_elems) const;

    // Access Methods

    const uint* NodesIndices() const { return nodesIndices; }
    const uint* ElementsIndices() const { return elementsIndices; }

    uint* NodesIndicesNonConst() const { return nodesIndices; }
    uint* ElementsIndicesNonConst() const { return elementsIndices; }

    bool IsEmpty() const { return (numNodes == 0 && numElements == 0); }
    uint NumElements() const { return numElements; }
    uint NumNodes() const { return numNodes; }

    bool PointSet() const { return pointSet; }

    bool UsePoint(ftrFeatureList*) const;
    void SetUsePoint(bool qUsePoint);

    bool ManuallyCreated() const { return manuallyCreated; }
    virtual void SetManualCreation(bool tf) { manuallyCreated = tf; }

    void GetNodeList(bmeFEMNodeList& nlist) const;
    void GetElementList(bmeFEMElemList& elist) const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteEntity* DeepCopy() const;


protected:

    gmlGeometricComponent* FindEntityUsingPoint(
        const gmlGeometricModel* model,
        gmlCompType type,
        const gslPoint&,
        uint lastGCId);

    void SetPoint(const gslPoint& pnt);

    // number of nodes associated with the geometric entity
    uint numNodes;

    // number of elements associated with the geometric entity
    uint numElements;

    // Array of nodes along the mshDiscreteEntity. The size of the array is 
    // equal to numNodes
    uint* nodesIndices;

    // Array of elements along the mshDiscreteEntity. The size of the array is 
    // as equal to numElements
    uint* elementsIndices;

    bool manuallyCreated;

    //HACK: mixed dimension will get rid of this
    uint gmPid;

    // the point below is set (computed) when we save/read from database.
    bool pointSet;
    gslPoint _point;

    bool VerifyIndices(ftrFeatureList* fl, uint id) const;

private:
    int _acisVersion; // true only during a cae upgrade

public:

    // Messaging/Database interface
    mshDiscreteEntity(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_NodesIndicesClsUid;
    clsUid m_ElementsIndicesClsUid;
};



#endif  // #ifdef mshDiscreteEntity_h