/* -*- mode: c++ -*- */
#ifndef brpVertexInterfaceObj_h
#define brpVertexInterfaceObj_h


//
// Begin Local Includes
//
#include <brpGeomInterfaceObj.h>
#include <brpHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

//
// Class definition
//
class gslPoint;
class omuArguments;

class brpVertexInterfaceObj : public brpGeomInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    brpVertexInterfaceObj(const ftrPrimaryObjShortcut& po,
        const brpHitRecord& rec,
        const gslPoint& point);

    brpVertexInterfaceObj(const ftrPrimaryObjShortcut& po,
        const brpHitRecord& rec);

    virtual ~brpVertexInterfaceObj();

    brpVertexInterfaceObj(const brpVertexInterfaceObj&);

    // Equality operator
    brpVertexInterfaceObj& operator=(const brpVertexInterfaceObj&);
    virtual bool operator==(const omuPrimitive&) const;

    static const char* TypeName();    // used for dynamic typing.

    // Gets the point
    virtual omuPrimitive* PointOn() const;
    virtual omuPrimitive* GetIndex() const;

    virtual omuPrimitive* GetEdges(omuArguments& args) const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
    virtual QString Repr() const;
    virtual QString FullRepr() const;

    // these functions are to help overload some python commands in derived classes:
    // as python commands are bound to the same C++ methods statically, we cannot
    // overload them but we can overload functions called from C++ methods to which
    // the commands are bound
    virtual omuPrimitive* GetEdges_local(omuArguments& args) const;

private:
    QString _repr;

};

#endif  // #ifdef brpVertexInterfaceObj_h