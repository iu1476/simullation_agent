/* -*- mode: c++ -*- */
#ifndef dtuDatumPlane_h
#define dtuDatumPlane_h

//
// Includes
//


// Begin local includes

#include <dtuDatum.h>
#include <gslPersistentVector.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

//
// Class definition
//

class dtuDatumPlane : public dtuDatum
{
public:
    // Constructors
    dtuDatumPlane();

    dtuDatumPlane(
        uint feat_id, 
        bdoId inst_feat_id,
        const gslPoint& point, 
        const gslVector& vector, 
        const gslMatrix& trans
    );

    dtuDatumPlane(
        uint feat_id, 
        bdoId inst_feat_id,
        const gslPoint& point, 
        const gslVector& vector
    );

    virtual void UpdateOutline(const gslBBox&);

    gslPoint& Point() { return _pnt; }
    gslVector& Normal() { return _normal; }
    void Geometry(gslPoint&,				// Point On
        gslVector&) const;		// Normal

    void DisplayGeometry(gslPoint&,			// Center Point On
        gslVector&) const;		// Normal

    void GetDiscreteRep(gslPoint[4]) const;	// Outline

    // Copy of Datum
    virtual void Copy(dtuDatum*&, int id) const;

    virtual void TransformData(const gslMatrix& matr);

    virtual dtuDatum* Copy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    dtuDatumPlane(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    gslPoint _pnt;
    gslPersistentVector _normal;
    gslPoint _corners[4];
    clsUid m_ClsUid;
};

#endif  // #ifdef dtuDatumPlane_h