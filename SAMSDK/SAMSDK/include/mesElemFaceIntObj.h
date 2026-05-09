/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: mesElemFaceIntObj.h
// 
// Description:
//
//    This file contains the definition of the mesElemFaceIntObj class.
//


#ifndef mesElemFaceIntObj_h
#define mesElemFaceIntObj_h


//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <bmgHitRecord.h>
#include <QString>
#include <ftrPrimaryObjShortcut.h>
#include <gdyCompositeHit.h>
#include <omuVarrayPtr.h>

// End local includes

class bmeMesh;
class bmeElementClass;


//
// Class definition
//

class mesElemFaceIntObj : public omuInterfaceObj
{
public:

    //////////////////////////////////////////////////
    // Constructors, Destructor

    // For Geometry Objects
    mesElemFaceIntObj(const ftrPrimaryObjShortcut& po,
        const bmgHitRecord& rec);

    ~mesElemFaceIntObj();

    mesElemFaceIntObj(const mesElemFaceIntObj&);

    // Equality operator
    mesElemFaceIntObj& operator=(const mesElemFaceIntObj&);

    static const char* TypeName();    // used for dynamic typing.

    ///////////////////////////////////////////////////////////////
    // Query
    ftrPrimaryObjShortcut Owner() const { return owner; }
    const bmgHitRecord& Record() const { return record; }

    omuPrimitive* GetElements();
    omuPrimitive* GetEdges();
    omuPrimitive* GetNodes();
    int GetEntitiesByFaceAngle(double, gdyCompHitType, omuVarrayPtr&) const;
    omuPrimitive* GetNodesByFaceAngle(omuArguments&) const;
    omuPrimitive* GetElementsByFaceAngle(omuArguments&) const;
    omuPrimitive* GetElemFacesByFaceAngle(omuArguments& args) const;
    omuPrimitive* GetElementLabel();
    omuPrimitive* GetElemFace();

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString FullRepr() const;

private:

    bmgHitRecord record;
    ftrPrimaryObjShortcut owner; // owner part or assembly object
    int timeStamp;  // to determine if this object has become invalid

    const bmeMesh* GetMesh(const bmeElementClass*& elemClass);
};


#endif  // #ifdef mesElemFaceIntObj_h