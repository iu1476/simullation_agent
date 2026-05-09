/* -*- mode: c++ -*- */
#ifndef mgnKElemTypeIntObj_h
#define mgnKElemTypeIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <caxMeshPropData.h>
#include <omuSimpleShortcut.h>

//
// SECTION: Forward Declarations
//
class  omuPrimitive;
class  omuSimpleShortcutImpl;


//
// SECTION: Class definition
//

class mgnKElemTypeIntObj : public omuInterfaceObj
{
public:
    mgnKElemTypeIntObj(const caxElemCtrlParams& elem_type_object);
    mgnKElemTypeIntObj(const mgnKElemTypeIntObj& given_object);
    ~mgnKElemTypeIntObj();

    // Used in representation method (__repr__).
    QString  AsString(int depth = 0) const;

    // Used for dynamic typing.
    static const char* TypeName();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // Needed for journaling
    QString FullRepr() const;

    // Access
    caxElemCtrlParams ElemType() const { return _elem_type; }

    //////////////////////////////////////////////////////////////
    // Method functions


    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* GetElemCode(void) const;
    omuPrimitive* GetElemLibrary(void) const;
    omuPrimitive* GetHourglassStiffness(void) const;
    omuPrimitive* GetBendingHourglass(void) const;
    omuPrimitive* GetDrillingHourglass(void) const;
    omuPrimitive* GetDisplacementHourglass(void) const;
    omuPrimitive* GetRotationalHourglass(void) const;
    omuPrimitive* GetOutOfPlaneDisplacementHourglass(void) const;
    omuPrimitive* GetKinematicSplit(void) const;
    omuPrimitive* GetDistortionControl(void) const;
    omuPrimitive* GetLengthRatio(void) const;
    omuPrimitive* GetSecondOrderAccuracy(void) const;
    omuPrimitive* GetHourglassControl(void) const;
    omuPrimitive* GetWeightFactor(void) const;

    omuPrimitive* GetMaxDegradation(void) const;
    omuPrimitive* GetViscosity(void) const;
    omuPrimitive* GetElemDeletion(void) const;
    omuPrimitive* GetLinearBulkViscosity(void) const;
    omuPrimitive* GetQuadraticBulkViscosity(void) const;


private:

    caxElemCtrlParams _elem_type;
};

#endif  // #ifdef mgnKElemTypeIntObj_h