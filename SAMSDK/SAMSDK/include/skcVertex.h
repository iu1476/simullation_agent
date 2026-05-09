/* -*- mode: c++ -*- */
#ifndef skcVertex_h
#define skcVertex_h

//
// Includes
//


// Begin local includes

#include <skcEntity.h>
#include <typTypeTag.h>

#include <gslMatrix.h>
#include <cowListInt.h>
#include <omiIntTablePtr.h>
#include <omiIntTableInt.h>
#include <gslPoint.h>
#include <gslDot.h>
#include <clsUid.h>
#include <clsxp1DArrayListInt.h>
#include <clsIntCOW.h>
// End local includes

//
// Forwards
//

class skcSketch;
class gslPoint;
class skcGeom;

//
// Class definitions
//

class skcVertex : public skcEntity
{
public:
    // so only Sketch can assign id
    friend class skcSketch;
    
    // Constructors, Destructor
    skcVertex(const gslPoint&);
    skcVertex(const gslDot&);
    skcVertex(const skcVertex&);
    virtual ~skcVertex();

    virtual skcVertex* Copy()const;

    bool AddOwner(int geom_id, skcGeom* geom);
    bool RemoveOwner(int geom_id);
    int NmrOwners() const;
    const omiIntTablePtr& Owners() const { return _owners; }
    omiIntTablePtr& Owners() { return _owners; }
    skcGeom* GetOwner(int geom_id) const;
    cowListInt GetOwnerIds() const;

    bool IsReferenceVertex() const;
    gslDot* GetReferenceVertex();
    void SetReferenceVertex(gslDot* dot);

    void UpdatePoint(const gslPoint& pt);

    //Support for a spot..
    bool IsSpot() const;
    void SetSpot(bool tf);

    //Support for twist...
    bool IsTwistCenter() const;
    void SetTwistCenter(bool tf);

    // Operators 
    skcVertex& operator=(const skcVertex&);
    bool operator==(const skcVertex&) const;
    bool operator!=(const skcVertex&) const;

    const gslPoint& Coords() const;         // vertex point coords
    virtual gslPoint GetPointOn()const;


    virtual void RecoverPointersFromIds(skcSketch& sketch);
    void UpdateGeomIds(const omiIntTableInt& oldToNew, skcSketch& sketch);

    /// break geom into a polyline
    // number of coords
    int Discretize(double*) const 
    {
        return 0;
    }

    void Transform(const gslMatrix& transMat);
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcVertex(const clsReadVisitor& rv); //new constructor for database
    static void CowDtor(clsIntCOW* cow);

protected:
    gslPoint _point;        // 56, 7; 64, 8; 72, 9; 80, 10
    gslDotCOW _dot; // 96
    omiIntTablePtr _owners; // 112
    clsxp1DArrayListInt _ownerIds; // 136
    bool _isSpot; // 184
    bool _isTwistCenter; // 185
private:
    clsUid    m_ClsUid;
};

#endif  // #ifdef Vertex_h