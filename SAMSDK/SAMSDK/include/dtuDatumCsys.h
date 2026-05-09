/* -*- mode: c++ -*- */
#ifndef dtuDatumCsys_h
#define dtuDatumCsys_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dtuDatumCsys.h
// 
// Description:
//
//    This file contains the definition of the dtuDatumCsys class.
//

// Begin local includes
#include <clsUid.h>
#include <QString>
#include <dtuDatum.h>
#include <dtuDatumEnums.h>
#include <gslPoint.h>
#include <gslPersistentVector.h>
#include <typTypeTag.h>

// Forward declarations
class aioostream;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class dtuDatum;
class gslPoint;
class g3dXForm;

//
// Class definition
//

class dtuDatumCsys : public dtuDatum
{
public:
    // Constructors

    dtuDatumCsys();

    dtuDatumCsys(uint,			// Datum feat ID
        bdoId inst_feat_id,
        const gslPoint,		// origin
        const gslVector,		// x-axis
        const gslVector,		// y-axis
        const gslVector, 		// z-axis
        dtuDatumCsysType typ,                   // Type of csys
        const gslMatrix& trans);

    dtuDatumCsys(uint,			// Datum feat ID
        bdoId inst_feat_id,
        const gslPoint,		// origin
        const gslVector,		// x-axis
        const gslVector,		// y-axis
        const gslVector, 		// z-axis
        dtuDatumCsysType typ);

    // Member functions
    virtual dtuDatumCsys* GetDisplayCoordSystem() const;
    virtual void Print(aioostream&) const;                    // Print Details
    virtual void UpdateOutline(const gslBBox&);

    virtual const gslPoint& Origin() const;
    virtual const gslVector& Xaxis() const;
    virtual const gslVector& Yaxis() const;
    virtual const gslVector& Zaxis() const;

    virtual gslPoint& Point();
    virtual gslPoint& Origin();
    virtual gslVector& Xaxis();
    virtual gslVector& Yaxis();
    virtual gslVector& Zaxis();

    void Geometry(gslPoint&,
        gslVector&,
        gslVector&,
        gslVector&) const;
    virtual void DisplayGeometry(gslPoint&,
        gslVector&,
        gslVector&,
        gslVector&) const;

    const gslVector& Axis(dtuCsysAxisType t)const;

    virtual QString GetLabels() const;

    virtual dtuDatumCsysType GetCsysType() const;
    virtual dtuDatumCsysType& CsysType();
    virtual void SetCsysType(dtuDatumCsysType type);

    // Copy of Datum
    virtual void Copy(dtuDatum*&, int id) const;

    virtual void TransformData(const gslMatrix& matr);

    void TransformPoint(gslPoint&) const;

    // translation that brings "other" to *this. 
    void RelativeTranslation(const dtuDatumCsys& other,
        g3dVector& translation) const;
    // rotation that brings "other" to *this. 
    void RelativeRotationQuaternion(const dtuDatumCsys& other,
        float quaternion[4]) const;
    void RelativeRotation(const dtuDatumCsys& other,
        gslVector& direction,
        double& radians) const;
    // aggregate transform that brings "other" to *this.
    void RelativeTransform(const dtuDatumCsys& other,
        g3dXForm& xform) const;


    virtual dtuDatum* Copy() const;
    virtual typTypeTag DynTypeId() const;
    static  typTypeTag TypeId();

public: // Database interface
    dtuDatumCsys(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


protected:
    // origin
    gslPoint _origin; // 144

    // Axes
    gslPersistentVector        _x_axis; // 184
    gslPersistentVector        _y_axis; // 232
    gslPersistentVector        _z_axis; // 280

    // Type
    dtuDatumCsysType _csysType; // 328, 82

private:
    clsUid m_ClsUid;
};

#endif  // #ifdef dtuDatumCsys_h