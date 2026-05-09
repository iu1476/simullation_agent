/* -*- mode: c++ -*- */
#ifndef mesElemEdgeIntObj_h
#define mesElemEdgeIntObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <bmgHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

// End local includes

class bmeMesh;
class bmeElementClass;

//
// Class definition
//

class mesElemEdgeIntObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    mesElemEdgeIntObj(
        const ftrPrimaryObjShortcut& po,
        const bmgHitRecord& rec
    );

    ~mesElemEdgeIntObj();

    mesElemEdgeIntObj(const mesElemEdgeIntObj&);

    // Equality operator
    mesElemEdgeIntObj& operator=(const mesElemEdgeIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    ftrPrimaryObjShortcut Owner() const { return owner; }
    const bmgHitRecord& Record() const { return record; }

    omuPrimitive* GetFaces();
    omuPrimitive* GetNodes();
    omuPrimitive* GetElements();

    //  nedded to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString FullRepr() const;


private:
    bmgHitRecord record;
    ftrPrimaryObjShortcut owner; // owner part or assembly object
    int timeStamp;  // to determine if this object has become invalid
    const bmeMesh* GetMesh(const bmeElementClass*& elemClass);
};

#endif  // #ifdef mesElemEdgeIntObj_h