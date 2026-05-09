/* -*- mode: c++ -*- */

#ifndef odiKSubsetStruct_h
#define odiKSubsetStruct_h

// Begin Local includes
#include <cowListInt.h>
#include <rgnCResEnum.h>

// Forward declarations

// Class definition

struct odiKSubsetStruct
{
    resSetTypeEnm type;
    cowListInt members;
    cowListInt facets; // if not empty, equal length to members 
};

COWLIST_DECL(odiKSubsetStruct, odiKSubsetStructList);

#endif // #ifndef odiKSubsetStruct_h