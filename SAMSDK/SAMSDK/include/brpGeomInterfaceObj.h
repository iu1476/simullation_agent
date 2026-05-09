/* -*- mode: c++ -*- */
#ifndef brpGeomInterfaceObj_h
#define brpGeomInterfaceObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <brpHitRecord.h>
#include <ftrPrimaryObjShortcut.h>
#include <gslPoint.h>

// End local includes

//
// Class definition
//

class brpGeomInterfaceObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    brpGeomInterfaceObj(const ftrPrimaryObjShortcut& po,
        const brpHitRecord& rec,
        const gslPoint& point);

    brpGeomInterfaceObj(const ftrPrimaryObjShortcut& po,
        const brpHitRecord& rec);

    ~brpGeomInterfaceObj();

    brpGeomInterfaceObj(const brpGeomInterfaceObj&);

    // Equality operator
    brpGeomInterfaceObj& operator=(const brpGeomInterfaceObj&);
    virtual bool operator==(const omuPrimitive&) const;

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    const brpHitRecord& Record() const { return record; }
    ftrPrimaryObjShortcut Owner() const { return _owner; }

    // Gets any point on face
    virtual omuPrimitive* PointOn() const;
    virtual omuPrimitive* GetIndex() const;
    omuPrimitive* GetInstanceName() const;
    omuPrimitive* GetFeatureName() const;
    omuPrimitive* GetReferenceRep() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const = 0;

    gslPoint InputPoint() const { return _point; }
    bool XyzBasedInput() const { return _xyz_based_input; }

    virtual QString Repr() const = 0;
    QString Path() const;

    virtual omuPrimitive* GetMeshElements(omuArguments&) const;
    virtual omuPrimitive* GetElements() const;
    virtual omuPrimitive* GetNodes() const;



private:

    ftrPrimaryObjShortcut _owner; // 584 owner part or assembly object
    brpHitRecord record; // 608
    gslPoint _point;  // 688, the co-ords given in command file, coverted into local CS
    bool _xyz_based_input; // 728
};

#endif  // #ifdef brpGeomInterfaceObj_h