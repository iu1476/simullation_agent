/* -*- mode: c++ -*- */
#ifndef asoKAttributeTable_h
#define asoKAttributeTable_h

// Begin local includes

#include <omuTablePtr.h>
#include <omuAtom.h>
#include <omiSingleton.h>
#include <smgAttributeTable.h>

// Forward Declarations

class asoKAttributeColor;
//
// Class definition
//

class asoKAttributeTable : public smgAttributeTable, public omiSingleton<asoKAttributeTable>
{
    friend class omiSingleton<asoKAttributeTable>;

public:

    virtual ~asoKAttributeTable();

private:

    // private constructor - see guidelines in omi_Singleton
    asoKAttributeTable();

    //////////////////
    // Hidden
    asoKAttributeTable(const asoKAttributeTable&);
    asoKAttributeTable& operator=(const asoKAttributeTable&);
    int operator==(const asoKAttributeTable&) const;
    int operator!=(const asoKAttributeTable&) const;

};

#endif  // #ifdef asoKAttributeTable_h