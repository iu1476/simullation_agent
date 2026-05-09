/* -*- mode: c++ -*- */
#ifndef brpDatumPointIntObj_h
#define brpDatumPointIntObj_h


//
// Begin Local Includes
//
#include <brpDatumInterfaceObj.h>
// End local includes

//
// Class definition
//

class brpDatumPointIntObj : public brpDatumInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    brpDatumPointIntObj(const ftrPrimaryObjShortcut& po,
        const dtfHitRecord& rec);

    ~brpDatumPointIntObj();

    brpDatumPointIntObj(const brpDatumPointIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
    virtual QString Repr() const;

    omuPrimitive* GetPointOn()const;
private:
};


#endif  // #ifdef brpDatumPointIntObj_h
