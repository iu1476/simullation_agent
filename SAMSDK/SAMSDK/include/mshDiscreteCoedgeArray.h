/* -*- mode: c++ -*- */
#ifndef mshDiscreteCoedgeArray_h
#define mshDiscreteCoedgeArray_h

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>
#include <clsUid.h>

#include <mshDiscreteEntityArray.h>
#include <mshDiscreteCoedge.h>

//
//  Forward declarations
//

class mshNodeData;
class bmeElementData;
class bmeNodeData;
class mshMesh;

class gmlGeometricComponent;
class gmlGeometricModel;
class gmlCoedgeGI;
class gmlCellGI;

class ftrFeature;
class mshDiscreteFaceArray;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class omuVaryMatrixUint;

//
// Class definition
//

class mshDiscreteCoedgeArray : public mshDiscreteEntityArray
{
public:
    // Constructors, Destructor

    mshDiscreteCoedgeArray();
    mshDiscreteCoedgeArray(const uint size);
    mshDiscreteCoedgeArray(const mshDiscreteCoedgeArray&);
    ~mshDiscreteCoedgeArray();

    // Operators 

    bool operator==(const mshDiscreteCoedgeArray&) const;
    bool operator!=(const mshDiscreteCoedgeArray&) const;
    mshDiscreteCoedge* operator[](uint) const;

    // Member functions

    void InitIsOrderedDiscreteCoedges();

    // add a new mshDiscreteCoedge Array to the current Array. The new Array
    // is added to the end of THIS Array and the DiscreteCoedges are stored
    // in the same order as they appear in the argument 
    // discrete_coedges.
    void AddDiscreteCoedgeArray(
        const mshDiscreteCoedgeArray* discrete_coedges);

    // methods for locating a particular Discrete coedge
    mshDiscreteCoedge* GetDiscreteCoedge(const uint index) const;
    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge) const;
    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        uint& index) const;
    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        const uint start_index,
        uint& index) const;

    // get one of the discrete coedges that share a partner with the given
    // coedge
    mshDiscreteCoedge* GetDiscreteEdge(const gmlCoedgeGI* coedge) const;
    mshDiscreteCoedge* GetDiscreteEdge(const gmlCoedgeGI* coedge,
        const int* inverse_mapping) const;

    // get one of the discrete coedges that share a partner with the given
    // coedge and bounds the given cell
    mshDiscreteCoedge* GetDiscreteEdge(const gmlCoedgeGI* coedge,
        const uint* cell_elem_ids,
        const uint num_cell_elem) const;

    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        const gmlCellGI* this_cell,
        mshMesh* the_mesh,
        uint& index) const;

    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        const gmlCellGI* this_cell,
        mshMesh* the_mesh) const;

    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        const uint* cell_elem_ids,
        const uint num_cell_elem,
        uint& index) const;

    // get ALL the discrete coedges that share a partner with the given
    // coedge
    mshDiscreteCoedge** GetDiscreteEdge(const gmlCoedgeGI* coedge,
        uint& num_dce) const;

    // get a discrete coedge of the apporpriate type.
    mshDiscreteCoedge* GetDiscreteCoedge(const gmlCoedgeGI* coedge,
        bool boundary) const;

    // test whether a given coedge is referred by any of the Discrete 
    // coedges in the Array 
    bool IsCoedgeInArray(const gmlCoedgeGI* coedge) const;
    bool IsEdgeInArray(const gmlCoedgeGI* coedge) const;

    // invert the edge codes of all elements as a result of inverting
    // the orientation of the elements
    void InvertEdgeCodes(const bmeElementData& elements);
    void InvertEdgeCodes(const bmeElementData& elements,
        bool* invert_elem_ids);

    // verify the discrete coedgees
    bool Verify(const mshNodeData* nodes,
        const bmeElementData* elements) const;


    bool UpdateDCe(ftrFeatureList* fl, uint id, const bmeNodeData& nodes);

    bool Update(ftrFeatureList* fl, uint id);

    uint NumDomainDEntities() const;

    bool NeedCoedgeUpdate() { return needCoedgeUpdate; }

    void UpdateCoedges(const mshDiscreteFaceArray* dfl);

    int* GetMapGCIndexToDE() const;
    virtual bool BuildLookupTable(omuVaryMatrixUint& table) const;

    virtual void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);
    // printing
    void Print() const;

    //  Access methods
    mshDiscreteCoedge** DCoedges() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteCoedgeArray* DeepCopy() const;


protected:

private:

    mshDiscreteCoedgeArray& operator=(const mshDiscreteCoedgeArray&);

    bool needCoedgeUpdate;

public:

    // Messaging/Database interface
    mshDiscreteCoedgeArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mshDiscreteCoedgeArray_h