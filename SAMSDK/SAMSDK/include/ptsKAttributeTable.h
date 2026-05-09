/* -*- mode: c++ -*- */
#ifndef ptsKAttributeTable_h
#define ptsKAttributeTable_h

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

class ptsKAttributeTable : public smgAttributeTable, public omiSingleton<ptsKAttributeTable>
{
    friend class omiSingleton<ptsKAttributeTable>;

public:

    virtual ~ptsKAttributeTable();

private:

    // private constructor - see guidelines in omi_Singleton
    ptsKAttributeTable();

    //////////////////
    // Hidden
    ptsKAttributeTable(const ptsKAttributeTable&);
    ptsKAttributeTable& operator=(const ptsKAttributeTable&);
    int operator==(const ptsKAttributeTable&) const;
    int operator!=(const ptsKAttributeTable&) const;

};

#endif  // #ifdef ptsKAttributeTable_h