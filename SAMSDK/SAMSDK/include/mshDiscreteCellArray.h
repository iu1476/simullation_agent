/* -*- mode: c++ -*- */
#ifndef mshDiscreteCellArray_h
#define mshDiscreteCellArray_h

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>
#include <mshDiscreteEntityArray.h>
#include <clsUid.h>

//
// Forward declarations
//

class mshDiscreteCell;

class gml_GeometricComponent;
class gml_GeometricModel;
class gml_CellGI;

class ftrFeature;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class omuVaryMatrixUint;

//
// Class definition
//

class mshDiscreteCellArray : public mshDiscreteEntityArray
{
public:
    // Constructors, Destructor

    mshDiscreteCellArray();
    mshDiscreteCellArray(const uint size);
    mshDiscreteCellArray(const mshDiscreteCellArray&);
    ~mshDiscreteCellArray();

    // Operators 

    bool operator==(const mshDiscreteCellArray&) const;
    bool operator!=(const mshDiscreteCellArray&) const;
    mshDiscreteCell* operator[](uint) const;

    // Member functions

        // test whether a given Cell is referred by any of the Discrete
        // Cells in the Array 
    mshDiscreteCell* GetDiscreteCell(const uint index) const;
    mshDiscreteCell* FindDCell(const gml_CellGI* Cell) const;

    virtual void RemoveAndRewireIds(const cowListInt& node_map,
        const cowListInt& elem_map);

    bool IsCellInArray(const gml_CellGI* Cell) const;

    void Print() const;

    int* GetMapGCIndexToDE() const;
    virtual bool BuildLookupTable(omuVaryMatrixUint& table) const;

    void SetGCellToVTChild() const;

    //  Access methods
    mshDiscreteCell** DCells() const;

    // Variables.  MUST be declared const since they're public

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteCellArray* DeepCopy() const;


protected:

private:

    mshDiscreteCellArray& operator=(const mshDiscreteCellArray&);

public:

    // Messaging/Database interface
    mshDiscreteCellArray(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef mshDiscreteCellArray_h