#ifndef typArchCompTable_h
#define typArchCompTable_h
/* -*- mode: c++ -*- */

class typArchCompTable;
//
// Includes
//

#include <stdlib.h>
#include <assert.h>

// Begin local includes

#include <typTypeTag.h>
#include <typTypedefs.h>
#include <typEntry.h>
#include <typArchCompEntry.h>

class typArchCompTable
{
public:
    // Dispatch to appropriate type table
    static const char* GetName(typTypeTag);
    static typTypeTag GetParent(typTypeTag);

    static bool IsParent(typTypeTag child, typTypeTag suspect);

    // Table Enquiry
    static typTableTypes TableType(typTypeTag);

    // Table mutators
    static void	InsertEntry(ushort, typArchCompEntry);

    static void initialize(int);
    static void finalize();
protected:
    static const typEntry& GetEntry(typTypeTag);
private:

    static typArchCompEntry* tbl;
    static uint		tbsize;
};


inline typTableTypes typArchCompTable::TableType(typTypeTag tt)
{
    if (tt == typOBJ || tt == typANY)
        return typ_VirtComponentTT;
    else
        return GetEntry(tt).kind;
}

#endif  // #ifdef typArchCompTable_h
