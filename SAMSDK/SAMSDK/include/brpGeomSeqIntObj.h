/* -*- mode: c++ -*- */
#ifndef brpGeomSeqIntObj_h
#define brpGeomSeqIntObj_h

//
// Begin Local Includes
//

#include <brpHitRecord.h>
#include <cowListInt.h>
#include <ftrPrimaryObjShortcut.h>
#include <gmlInstanceGC.h>
#include <gmlListComponent.h>
#include <gmlGeometricModel.h>
#include <omuPrimTuple.h>
#include <omuIdSeqIntObj.h>
/* todo
#include <sesCJournalOptions.h>
*/
// End Local Includes

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class brpEvaluatedGeom;
class ftrPrimaryObject;
class gslPoint;
class gslVector;
class omiBlkBitVect;
class gdyCompositeHitSet;

//
// Class definition
//

class brpGeomSeqIntObj : public omuIdSeqIntObj
{
public:
    // Constructors, Destructor

    // sequence objects with only some of the elements valid
    brpGeomSeqIntObj(
        const ftrPrimaryObjShortcut& po,
        brpHitRecord::brpCType geomType,
        omuListArrayInt _subs,
        bool isIgnored = false
    );

    // sequence objects with only some of the elements valid and
    //     repr string if sequence is from mask
    brpGeomSeqIntObj(
        const ftrPrimaryObjShortcut& po,
        brpHitRecord::brpCType geomType,
        omuListArrayInt _subs,
        const QString& maskrepr,
        bool isfromMask,
        bool isIgnored = false
    ); ///extra boolean is added to distinguish btw two similar constructors..boolean not really used.

    // sequence objects with only some of the elements valid and
    //     repr string if sequence is from coordinates
    brpGeomSeqIntObj(
        const ftrPrimaryObjShortcut& po,
        brpHitRecord::brpCType geomType,
        const QString& xyzArgs,
        omuListArrayInt _subs,
        bool isIgnored = false
    );

    // sequence objects containing all elements
    brpGeomSeqIntObj(
        const omuShortcut& bsc,
        const ftrPrimaryObjShortcut& po,
        int instId,
        brpHitRecord::brpCType geomType,
        bool isIgnored = false
    );

    ~brpGeomSeqIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    virtual  int Length() const;        // Get the length of the map

    virtual  omuPrimitive*  //get a value from the sequence at given index
        Index(const int& _index) const;

    virtual  omuPrimitive*  //create new sequence with range of values from 
        Slice(const int& _lo, const int& _hi) const;  //original sequence

    virtual omuPrimitive*   //create new sequence which is original sequence
        Repeat(const int& _num)const; //repeated n times

    virtual omuPrimitive*   //create new sequence which is original sequence
        Concat(omuSeqIntObj* _newSeq)const; // "+" new sequence

    virtual int
        Remove(const int& _index);  //remove value from seq at given index

    virtual int
        RemoveSlice(const int& _lo, const int& _hi);//remove range of values from seq 

        // Bracket operator to support commands
    omuPrimitive* operator[](omuArguments& args);

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;
    virtual QString Repr() const;

    // Return the full path from mdb
    virtual QString FullRepr() const;
    virtual QString MyRepr() const;

    omuPrimitive* ContainPoint(omuArguments& args)const;
    omuPrimitive* PointsOn(omuArguments& args)const;
    omuPrimitive* GetIndex(omuArguments& args)const;
    omuPrimitive* GetSequenceFromMask(omuArguments& args)const;
    omuPrimitive* GetClosestPoint(omuArguments& args) const;
    omuPrimitive* GetByBoundingRegion(omuArguments& args, gdyBoundingRegionType regionType) const;
    omuPrimitive* GetByBoundingBox(omuArguments& args) const;
    omuPrimitive* GetByBoundingSphere(omuArguments& args) const;
    omuPrimitive* GetByBoundingCylinder(omuArguments& args) const;
    omuPrimitive* GetBoundingBox(omuArguments& args) const;


    void GetGeomIntObjs(omuVarrayPtr& geomArray) const;
    brpHitRecord::brpCType GetGeomType() const { return geomType; }
    void GetComponents(gmlListInstanceGC& gcs)const;

    void GetCompositeHits(gdyCompositeHitSet& hitset,
        gdySurfType surfType = gdy_INVALID_SURF)const; /// surf type to use when adding to hitset

    const ftrPrimaryObjShortcut& Owner()const { return owner; }

    void GetInstanceIds(cowListInt&) const;
    void GetGeomIds(int, omiBlkBitVect&) const;

    static int NumEntities(const ftrPrimaryObjShortcut& owner,
        int instId,
        brpHitRecord::brpCType ctype,
        bool isIgnored = false);

    // "edges", "faces", etc
    virtual QString ArrayName() const { return m_arrayName; }

    // Return path mdb...parts[].edges or mdb...instances[].edges
    // Specify instId since elems of array can be in different instances
    virtual QString ArrayPath(int instId = -1) const;

private:

    brpEvaluatedGeom* GetEvaluatedGeom(int instId) const;

    // Owner Identifiers
    ftrPrimaryObjShortcut owner; // owner part or assembly object

    // Geometry type 
    brpHitRecord::brpCType geomType;
    bool isIgnoredGCSeq;

    QString _repr;

    const gmlGeometricComponent* GetMatchingGC(const gmlListComponent& list,
        const gslPoint& point)const;

    bool GetPointFromTuple(omuArguments& point_tuple, gslPoint&) const;
    bool GetVectorFromTuple(omuArguments& vector_tuple, gslVector&) const;
    bool GetPointAndVectorFromTuple(omuArguments& vector_tuple,
        gslPoint&,
        gslVector&,
        QString& repr) const;
    bool GetPointAndNormalArray(omuArguments& args,
        gslArrayPoint& points,
        gslArrayVector& normals,
        bool& is_sequence,
        bool& printResults,
        QString& newRepr)const;

    bool lengthCtor;
    bool _ismaskRepr;

    // cache some values for reprs
    /* todo
    void SetArrayName(QString repr = "",
        bool whole = false,
        sesCGeometryJournalEnm fmt = sesCIndex,
        bool prefixArrayPath = false);
    */
    bool m_wholeArray;
    QString m_arrayName;
    QString m_instancesPath;
    /*todo
    sesCGeometryJournalEnm m_reprFormat; // format of m_fullRepr
    */
    QString m_fullRepr;

    // cache the array path
    mutable QString m_arrayPath;
};

#endif  // #ifdef brpGeomSeqIntObj_h