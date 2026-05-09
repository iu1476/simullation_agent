/* -*- mode: c++ -*- */
#ifndef omeMesh_h
#define omeMesh_h

//
// Includes
//

//
// Begin local includes
//
#include <typTypeTag.h>

#include <bmeTypes.h>
#include <gmeMesh.h>
#include <gmeTypes.h>
#include <clsUid.h>

//
// Forward declarations
//

class bmeMesh;
class bmeElementData;
class bmeElementClass;
class bmeNodeData;

class utiCoordCont3D;

class gmeRegenerationData;
class gslMatrix;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class omeMesh : public gmeMesh
{
public:

    omeMesh(uint Id,                    // Id
        uint num_nodes,             // num-nodes
        utiCoordCont3D& coords,   // coordinates
        uint num_classes,           // num-elem-classes
        bmeElementClass** classes, // elem classes
        uint numDim = 3,            // dimension
        const gslMatrix* tform = NULL);

    omeMesh(uint Id,                   // Id
        bmeNodeData* arr,
        bmeElementData* earr,
        const gslMatrix* tform = NULL);

    // Default constructor needed for object materialization
    omeMesh();

    // Warning: This constructor does NOT compute the face list
    // even if the original mesh has it. The caller will need to recompute
    // these lists.
    omeMesh(const omeMesh&, uint in_id); // copy constructor
    omeMesh(const bmeMesh&, uint in_id); // copy constructor

    virtual bmeMesh* VirtualCopy() const;

    virtual ~omeMesh();

    // Member functions
    virtual void ResetOrphanElements();

    void SetPartElemSize(const double size) { partElemSize = size; }

    // Data access methods
    double PartElemSize() const { return partElemSize; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    omeMesh *             DeepCopy() const
    { return (omeMesh*)(this->gmeMesh::DeepCopy()); }

private:

    // Operators - hidden
    bool operator==(const omeMesh&) const;
    bool operator!=(const omeMesh&) const;
    omeMesh& operator=(const omeMesh&);

    void InitOme(); // Called by constructors

    double partElemSize; // 536, 67

    clsxp1DArrayListInt retainedNodeIds; // 552
    clsxpMapInt1DArrayListInt retainedNodeAndDofs; // 600
    clsxpMapInt2Int retainedDofIdAndDofLabel; // 632

    QString substructureElemType; // 664, 83; 672, 84
    QString substructureFileName; // 680, 85; 688, 86

public:

    // Messaging/Database interface
    omeMesh(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omeMesh_h