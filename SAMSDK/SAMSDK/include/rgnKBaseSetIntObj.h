/* -*- mode: c++ -*- */
#ifndef rgnKBaseSetIntObj_h
#define rgnKBaseSetIntObj_h

//
// Begin Local Includes
//
#include <cowMapInt2ListInt.h>
#include <omuInterfaceObj.h>
#include <rgnCTypes.h>
#include <rgnKRegion.h>
#include <bmeTypes.h>
#include <brpHitRecord.h>
#include <ftrPrimaryObjShortcut.h>

//
// Forward declarations
//
class rgnFSet;
class rgnKRegion;
class ftrFeatureList;
class gdyCompositeHitSet;

//
// Class definition
//

class rgnKBaseSetIntObj : public omuInterfaceObj
{
public:

    // Constructors, Destructor
    rgnKBaseSetIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut& posc,
        uint set_id);

    rgnKBaseSetIntObj(const omuShortcut&,
        const ftrPrimaryObjShortcut& posc,
        int instId,
        QString partName,
        uint set_id);

    ~rgnKBaseSetIntObj();

    static const char* TypeName();    // used for dynamic typing.

    omuPrimitive* GetEdge(void);
    omuPrimitive* GetElement(void);
    omuPrimitive* GetFace(void);

    ftrPrimaryObjShortcut Owner() const;
    const rgnFSet* GetSet() const;
    rgnKRegion CreateRegionObject()const;

    void GetCompositeHits(gdyCompositeHitSet& hitset) const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

protected:

    /* todo
    omuPrimitive* GetGeometrySequence(brpHitRecord::brp_CType,
                                       const typTypeTag& tag);
                                       */
    omuPrimitive* GetMeshSequence(bmeCType,
        const cowMapInt2ListInt&,
        const rgnKRegion&);



    // data
    int _instId;
    uint set_id;   // ID of the Set-feature this object represents
    QString _inst_part_name;
    ftrPrimaryObjShortcut accessor; // part or assembly 
};

#endif  // #ifdef rgnKBaseSetIntObj_h