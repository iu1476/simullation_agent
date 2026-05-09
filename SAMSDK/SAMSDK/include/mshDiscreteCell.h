/* -*- mode: c++ -*- */
#ifndef mshDiscreteCell_h
#define mshDiscreteCell_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <gmlICell.h>
#include <mshDiscreteEntity.h>
#include <clsUid.h>

//
// Constants
//


class mshMesh;
class mshMesh3D;
class gmlCellGI;
class ftrFeature;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshDiscreteCell : public mshDiscreteEntity
{
public:
    // Constructors, Destructor

    mshDiscreteCell();

    mshDiscreteCell(const mshDiscreteCell& dcell);

    ~mshDiscreteCell();

    // Operators 

    mshDiscreteCell& operator=(const mshDiscreteCell&);
    bool operator==(const mshDiscreteCell&) const;
    bool operator!=(const mshDiscreteCell&) const;

    // Member functions

        // Set the elementsIndices from a given mesh3D.
        // Since it is set from the mshMesh3D the array elementsIndices  is 
        // simply an identity mapping - geu_FaceDescriptor[i] = i.
    void  SetFromMesh3D(const mshMesh3D* mesh);

    // A shallow copy is applied by set methods
    void SetDataMembers(const gmlCellGI* cell,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    void SetDataMembers(const gmlCellGI* cell,
        const gslPoint& cell_pt,
        const uint num_nodes,
        const uint num_elem,
        uint* nodes,
        uint* elements);

    void SetGCell(const gmlCellGI*);

    // update the discrete entities 
    bool Update(ftrFeatureList* fl, uint id);
    virtual void UpdateIdFromPtr();

    virtual uint GetGcId() const { return gCellId; }

    bool UpdateBackPointer();
    void SetGCellToVTChild();

    void UpdateNodesFromElements(const mshMesh* mesh);
    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    // Access Methods
    const gmlCellGI* GCell() const;

    // Variables.  MUST be declared const since they're public

       // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteCell* DeepCopy() const
    {
        return (mshDiscreteCell*)(this->mshDiscreteEntity::DeepCopy());
    }

protected:

private:

    // the cell associated with discrete cell
    const gmlCellGI* gCell;
    uint gCellId;


public:

    // Messaging/Database interface
    mshDiscreteCell(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef mshDiscreteCell_h