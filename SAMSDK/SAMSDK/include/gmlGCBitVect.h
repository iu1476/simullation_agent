/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// This class is used to contain a list of GCs using bit vectors.
// It cannot be directly indexed like other lists, but it:
//
//   1. Automatically avoids duplicate members
//   2. Can efficiently report whether a given GC is a member
//   3. Can quickly return a list of members of a particular type
//   4. Can be added, subtracted, or intersected with other GC bit vectors.
//
// All added GCs must belong to the same geometric model.

#ifndef gmlGCBitVect_h
#define gmlGCBitVect_h

// Begin local includes
#include <gmlCompType.h>
#include <gmlListComponent.h>

#include <omiBlkBitVect.h>
#include <omiBlkBitVectTrav.h>
#include <cowMap.h>

// End local includes

// Forward declarations
class gmlGCBitVectTrav;
class gmlGeometricModel;

//
// Class declaration
//
class gmlGCBitVect
{
    friend class gmlGCBitVectTrav;
public:
    gmlGCBitVect();
    ~gmlGCBitVect();

    gmlGCBitVect(const gmlListComponent& gcs);
    gmlGCBitVect(const gmlGeometricModel* gm);

    // Copy and assignment are OK; using default implementation.
    //gmlGCBitVect( const gmlGCBitVect& );
    //gmlGCBitVect& operator=( const gmlGCBitVect& );

    bool Empty() const;
    uint Length() const;

    bool Add(const gmlGeometricComponent* gc);
    bool Remove(const gmlGeometricComponent* gc);
    void Clear();

    // Add given comps of the given type (indices are 1-based)
    bool Add(const gmlGeometricModel* gm, gmlCompType cType,
        const omiBlkBitVect& gcIds);
    bool Add(const gmlGeometricModel* gm, gmlCompType cType, uint gcId);

    bool IsMember(const gmlGeometricComponent* gc) const;
    bool IsMember(gmlCompType cType, uint gcId) const;

    uint NumCells() const { return _cells.BitCount(); }
    uint NumFaces() const { return _faces.BitCount(); }
    uint NumCoedges() const { return _coedges.BitCount(); }
    uint NumVertices() const { return _vertices.BitCount(); }

    void GetGCs(gmlListComponent& gcs) const;
    void GetCells(gmlListComponent& gcs) const;
    void GetFaces(gmlListComponent& gcs) const;
    void GetCoedges(gmlListComponent& gcs) const;
    void GetVertices(gmlListComponent& gcs) const;

    void GetGCs(gmlCompType cType, gmlListComponent& gcs) const;
    void GetGCs(gmlCompType cType, gmlGCBitVect& gcs) const;

    bool Contains(gmlCompType cType) const {
        const omiBlkBitVect* v = ConstGetVect(cType);
        return (v && v->BitCount() > 0 ? true : false);
    }

    bool AddMaxDimGCs(const gmlGeometricModel* gm);

    // Methods to add contents according to what is already in the list
    // e.g. Add faces on cells in list and faces that bound coedges in list.
    bool AddCells();
    bool AddFaces();
    bool AddCoedges();
    bool AddVertices();

    bool SetNonUniqueCoedges();  // Add partners of coedges already in list
    bool SetUniqueCoedges();     // Remove partners so 1 coedge per edge

    // All members must belong to the same GM.
    const gmlGeometricModel* Model() const { return _gm; }

    // Operators: append, subtract, intersect.  Ignores above identifier.
    gmlGCBitVect& operator+=(const gmlGCBitVect&);
    gmlGCBitVect& operator-=(const gmlGCBitVect&);
    gmlGCBitVect& operator&=(const gmlGCBitVect&);

    // This class can optionally store an identifier (such as an instance ID)
    // Beware: It is up to the caller to set this.
    void SetId(uint id) { _id = id; }
    uint Id() const { return _id; }

private:

    omiBlkBitVect* GetVect(gmlCompType);
    const omiBlkBitVect* ConstGetVect(gmlCompType) const;

    // Data members
    omiBlkBitVect _cells, _faces, _coedges, _vertices;
    const gmlGeometricModel* _gm;
    uint _id;
};

//
// Define a map class with iterator
//
COWMAP_ITER_DECL(uint, gmlGCBitVect, gmlMapUint2GCBitVect);


//
// Define an iterator class for gmlGCBitVect
//
class gmlGCBitVectTrav
{
public:
    gmlGCBitVectTrav(const gmlGCBitVect& vect);

    bool First(const gmlGeometricComponent*& gc);
    bool More() { return _more; }
    bool Next(const gmlGeometricComponent*& gc);
    bool Current(const gmlGeometricComponent*& gc);

private:
    omiBlkBitVectTrav* GetTrav();

    const gmlGCBitVect& _vect;
    omiBlkBitVectTrav _cellTrav, _faceTrav, _coedgeTrav, _vertexTrav;
    gmlCompType _curType;
    const gmlListComponent* _comps;
    bool _more;
};

#endif  // ifndef gmlGCBitVect_h