/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
#ifndef odiKSetStruct_h
#define odiKSetStruct_h

// Begin local includes
#include <cowListInt.h>
#include <odiKSubsetStruct.h>

struct odiKSetStruct
{
    QString partName;
    cowListInt members;
};

COWLIST_ITER_DECL(odiKSetStruct, odiKSetStructList);

struct odiKSurfStruct
{
    QString partName;
    odiKSubsetStructList subsets;
};

COWLIST_ITER_DECL(odiKSurfStruct, odiKSurfStructList);

#endif