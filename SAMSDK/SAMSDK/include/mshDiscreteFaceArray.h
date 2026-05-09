/* -*- mode: c++ -*- */
#ifndef mshDiscreteFaceArray_h
#define mshDiscreteFaceArray_h


//
// Includes
//

// Begin local includes

#include <typTypeTag.h>
#include <clsUid.h>

#include <mshDiscreteEntityArray.h>

//
// Forward declarations
//

class gmlGeometricComponent;
class gmlGeometricModel;
class gmlFaceGI;
class gmlCellGI;

class mshDiscreteFace;

class ftrFeature;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class omuVaryMatrixUint;


//
// Class definition
//

class mshDiscreteFaceArray : public mshDiscreteEntityArray
{
public:
    // Constructors, Destructor

    mshDiscreteFaceArray();
    mshDiscreteFaceArray(const uint size);
    mshDiscreteFaceArray(const mshDiscreteFaceArray&);
    ~mshDiscreteFaceArray();

    // Operators 

    bool operator==(const mshDiscreteFaceArray&) const;
    bool operator!=(const mshDiscreteFaceArray&) const;
    mshDiscreteFace* operator[](uint) const;

    // Member functions

        // printing
    void Print() const;

    // get DiscreteFace
    mshDiscreteFace* GetDiscreteFace(const uint index) const;


    // test whether a given face is referred by any of the Discrete 
    // faces in the Array 
    mshDiscreteFace* FindDFace(const gmlFaceGI* face) const;
    mshDiscreteFace* FindDFace(const gmlFaceGI* face,
        uint& index) const;

    mshDiscreteFace* FindNthDFace(const gmlFaceGI* face,
        const uint counter) const;

    uint FindNumDFaces(const gmlFaceGI* face) const;

    // test whether a given face is referred by any of the Discrete 
    // faces in the Array. This Discrete Face should be associated with
    // the given cell
    mshDiscreteFace* FindDFace(const uint face_id,
        const uint cell_id) const;


    mshDiscreteFace* FindDFace(const gmlFaceGI* this_face,
        const gmlCellGI* this_cell) const;

    // find a discrete face that is either boundary or not
    mshDiscreteFace* FindDFace(const gmlFaceGI* face,
        bool boundary) const;

    bool IsFaceInArray(const gmlFaceGI* face) const;

    bool IsCellReferenced(const gmlCellGI* cell) const;

    uint NumDomainDEntities() const;

    int* GetMapGCIndexToDE() const;
    virtual bool BuildLookupTable(omuVaryMatrixUint& table) const;

    void SetGCellToVTChild() const;

    virtual void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);

    //  Access methods
    mshDiscreteFace** DFaces() const;
    bool Update(ftrFeatureList* fl, uint id);


    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteFaceArray* DeepCopy() const;


protected:

private:

    mshDiscreteFaceArray& operator=(const mshDiscreteFaceArray&);

public:

    // Messaging/Database interface
    mshDiscreteFaceArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef mshDiscreteFaceArray_h