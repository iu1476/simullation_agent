/* -*- mode: c++ -*- */
#ifndef brpDatumInterfaceObj_h
#define brpDatumInterfaceObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <dtfHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

class ftrFeatureList;

//
// Class definition
//

class brpDatumInterfaceObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    brpDatumInterfaceObj(const ftrPrimaryObjShortcut& po,
        const dtfHitRecord& rec);

    ~brpDatumInterfaceObj();

    brpDatumInterfaceObj(const brpDatumInterfaceObj&);

    // Equality operator
    brpDatumInterfaceObj& operator=(const brpDatumInterfaceObj&);

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    const dtfHitRecord& Record() const { return record; }
    const ftrPrimaryObjShortcut& Owner() const { return owner; }

    const ftrFeatureList& ConstGetFeatureList() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString Repr() const;
    virtual QString FullRepr() const;

    omuPrimitive* GetPointOn()const;

protected:
    dtfHitRecord record;

private:
    ftrPrimaryObjShortcut owner; // owner part or assembly object
    int timeStamp;  // to determine if this object has become invalid
};


#endif  // #ifdef brpDatumInterfaceObj_h