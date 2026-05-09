/* -*- mode: c++ -*- */
#ifndef smgAttributeTable_h
#define smgAttributeTable_h

// Begin local includes
#include <omuTablePtr.h>
#include <omuAtom.h>

// Forward Declarations

class smgAttributeColor;
//
// Class definition
//

class smgAttributeTable
{
public:

    smgAttributeTable();
    virtual ~smgAttributeTable();

    /// register and unregister object to do module specifc regenerations
    virtual void RegisterAttributeColor(const smgAttributeColor*);
    virtual void UnregisterAttributeColor(const omuAtom& key);
    virtual smgAttributeColor* GetAttributeColor(const omuAtom& key);

private:

    omuTablePtr* _attributeColorTable; // 8, 1

    //////////////////
    // Hidden
    smgAttributeTable(const smgAttributeTable&);
    smgAttributeTable& operator=(const smgAttributeTable&);
    int operator==(const smgAttributeTable&) const;
    int operator!=(const smgAttributeTable&) const;

};

#endif  // #ifdef smgAttributeTable_h