/* -*- mode: c++ -*- */
#ifndef rgnKSurfIntObj_h
#define rgnKSurfIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <bdoTypes.h>
#include <rgnCTypes.h>
#include <rgnKRegion.h>
#include <ftrPrimaryObjShortcut.h>

//
// Forward declarations
//
class rgnFSet;

//
// Class definition
//

class rgnKSurfIntObj : public omuInterfaceObj
{
public:

    // Constructors, Destructor
    rgnKSurfIntObj(const omuShortcut& sc, const ftrPrimaryObjShortcut& po, uint set_id);

    rgnKSurfIntObj(const omuShortcut& sc, const ftrPrimaryObjShortcut& accessor, int instId, QString partName, uint set_id);

    ~rgnKSurfIntObj();

    static const char* TypeName();    // used for dynamic typing.

    // set.edge
    omuPrimitive* GetEdge(void);
    omuPrimitive* GetFace(void);
    omuPrimitive* GetInstances(void);
    omuPrimitive* GetSides(void);

    // set.element
    omuPrimitive* GetElement(void);
    omuPrimitive* GetNode(void);

    omuPrimitive* Rename(omuArguments&);

    //    rgnCSetType SetType() const { return type; }
    uint SetId() const { return set_id; }

    rgnKRegion CreateRegionObject() const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    const ftrPrimaryObjShortcut& Owner() const 
    {
        return accessor;
    }

private:

    // data
    uint set_id;   // ID of the Set this object represents
    int _instId;   // ID of the Set this object represents
    ftrPrimaryObjShortcut accessor; // accessor primary object
    QString _inst_part_name;
};


#endif  // #ifdef rgnKSurfIntObj_h