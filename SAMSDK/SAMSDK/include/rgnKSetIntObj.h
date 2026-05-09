/* -*- mode: c++ -*- */
#ifndef rgnKSetIntObj_h
#define rgnKSetIntObj_h

//
// Begin Local Includes
//
#include <cowMapInt2ListInt.h>
#include <rgnKBaseSetIntObj.h>
#include <omuInterfaceObj.h>
#include <rgnCTypes.h>
#include <rgnKRegion.h>
#include <bmeTypes.h>
/* todo
#include <brpHitRecord.h>
*/
#include <ftrPrimaryObjShortcut.h>

//
// Forward declarations
//
class rgnFSet;
class rgnKRegion;
class ftrFeatureList;

//
// Class definition
//

class rgnKSetIntObj : public rgnKBaseSetIntObj
{
public:

    // Constructors, Destructor
    rgnKSetIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut& posc,
        uint set_id);

    rgnKSetIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut& posc,
        int instId,
        QString partName,
        uint set_id);

    ~rgnKSetIntObj();

    static const char* TypeName();    // used for dynamic typing.

    omuPrimitive* GetCell(void);
    omuPrimitive* GetVertex(void);
    omuPrimitive* GetInstances(void);
    omuPrimitive* GetReferencePoints(void);

    // set.element
    omuPrimitive* GetNode(void);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
};


#endif  // #ifdef rgnKSetIntObj_h