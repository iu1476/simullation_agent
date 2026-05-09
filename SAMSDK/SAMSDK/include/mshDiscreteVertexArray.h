/* -*- mode: c++ -*- */
#ifndef mshDiscreteVertexArray_h
#define mshDiscreteVertexArray_h


//
// Includes
//

// Begin local includes

#include <typTypeTag.h>

#include <mshDiscreteEntityArray.h>
#include <clsUid.h>

//
//  Forward declarations
//

class mshNodeData;
class mshDiscreteVertex;
class gmlGeometricComponent;
class gmlGeometricModel;
class gmlVertexGI;

class ftrFeature;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class omuVaryMatrixUint;

//
// Class definition
//

class mshDiscreteVertexArray
    : public mshDiscreteEntityArray
{

public:
    // Constructors, Destructor

    mshDiscreteVertexArray();
    mshDiscreteVertexArray(const uint size);
    mshDiscreteVertexArray(const mshDiscreteVertexArray&);
    ~mshDiscreteVertexArray();

    // Operators 

    bool operator==(const mshDiscreteVertexArray&) const;
    bool operator!=(const mshDiscreteVertexArray&) const;
    mshDiscreteVertex* operator[](uint) const;

    // Member functions

        // add a new DiscretizeVertexArray to the end of current array. 
    void AddDiscreteVertexArray(const mshDiscreteVertexArray*);

    mshDiscreteVertex* GetDiscreteVertex(const uint index) const;

    mshDiscreteVertex* GetDiscreteVertex(const gmlVertexGI* vertex) const;

    // test whether any of the discretize vertices in the Array refers
    // to a given gmlVertexGI
    bool IsVertexInArray(const gmlVertexGI* vertex) const;

    // verify the discrete vertices
    bool Verify(const mshNodeData* nodes) const;

    virtual bool UpdateBackPointers();

    // all vertices are assumed to be boundary of geometric regions
    uint NumDomainDEntities() const { return 0; }

    virtual void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);

    // print to a file
    void Print() const;

    int* GetMapGCIndexToDE() const;
    virtual bool BuildLookupTable(omuVaryMatrixUint& table) const;

    //  Access methods
    mshDiscreteVertex** DVertices() const;


    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteVertexArray* DeepCopy() const;


protected:

private:

    mshDiscreteVertexArray& operator=(const mshDiscreteVertexArray&);

public:

    // Messaging/Database interface
    mshDiscreteVertexArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mshDiscreteVertexArray_h