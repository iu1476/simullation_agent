/* -*- mode: c++ -*- */
#ifndef mshDiscreteEntityArray_h
#define mshDiscreteEntityArray_h

//
// Includes
//


// Begin local includes
#include <typTypeTag.h>
#include <cowMapInt2Int.h>
#include <cowListInt.h>
#include <clsUid.h>

//
// Forward declarations
//
class gmlGeometricComponent;
class gmlGeometricModel;

class mshDiscreteEntity;
class ftrFeatureList;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class omuVaryMatrixUint;


//
// Class definition
//

class mshDiscreteEntityArray
{

public:
    // Constructors, Destructor

        // default destructor that also allocates initial size of the array
        // discreteEntities
    mshDiscreteEntityArray(const uint size = 100);

    virtual ~mshDiscreteEntityArray();

    // Operators 

    bool operator==(const mshDiscreteEntityArray&) const;
    bool operator!=(const mshDiscreteEntityArray&) const;

    mshDiscreteEntity* operator[](uint) const;

    // Member functions


        // Add a mshDiscreteEntity to the end of the list
    void Append(mshDiscreteEntity*);

    // Removes and deletes the entries that do
    // not have a mesh geometry association. 
    void RemoveEmptyEntries();

    // set the length of the array _dfaces. 
    // When needed it increases the size of the array.
    void SetLength(const uint length);

    mshDiscreteEntity* GetDiscreteEntity(const uint index) const;

    virtual bool Update(ftrFeatureList* fl,
        uint id);

    virtual void UpdateIdsFromPtrs();

    virtual bool UpdateBackPointers();

    // Rewire following deletion of a node or element.
    virtual bool RewireNodeIds(const cowListInt& map);

    virtual void RewireElemIds(const cowListInt& map);

    virtual void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);

    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    virtual void RemoveAndRewireElemIds(const cowListInt& map);

    void Clear(bool delete_objects = true);

    // get a mapping from the gc index to a particular discrete entity
    virtual int* GetMapGCIndexToDE() const { return 0; }

    // The above map doesn't consider the possibility of multiple discrete
    // entities on each GC.  This method builds a list of DE's for each GC.
    virtual bool BuildLookupTable(omuVaryMatrixUint& table) const {
        return false;
    }

    // printing
    virtual void Print() const {};

    // return the number of discrete entities that are not a boundary
    // of a region.
    virtual uint NumDomainDEntities() const { return numDEntities; }

    //  Access methods

    uint Length() const;
    uint NumDEntities() const;
    mshDiscreteEntity** DEntities() const;

    // Builds an inverse map where the key is the node Id
    // and value is the host GC Id. Map provides efficient
    // retrieval of GCs for a given node. 
    void GetReverseNodeMap(cowMapInt2Int&);
    void GetReverseElementMap(cowMapInt2Int&);
    void ClearReverseMaps();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteEntityArray* DeepCopy() const;


protected:

    void BuildReverseNodeMap();
    void BuildReverseElementMap();


    // an array of pointers to the mshDiscreteEntity objects in the list
    mshDiscreteEntity** dEntities;

    // the length of the array discrete entities
    uint length;

    // Number of DiscreteEntities already stored in the array. It is assumed
    // that all entries between 0 to numDEnties  contain a pointer 
    // to mshDiscreteEntity object.  
    uint numDEntities;

    cowMapInt2Int reverseNodeMap;
    cowMapInt2Int reverseElemMap;


private:

    mshDiscreteEntityArray(const mshDiscreteEntityArray&);
    mshDiscreteEntityArray& operator=(const mshDiscreteEntityArray&);

public:

    // Messaging/Database interface
    mshDiscreteEntityArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    void DBWriteData(const clsWriteVisitor&) const;
    void DBReadData(const clsReadVisitor&);

    clsUid m_ClsUid;
    clsUid m_DataClsUid;
};


#endif  // #ifdef mshDiscreteEntityArray_h