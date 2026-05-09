/* -*- mode: c++ -*- */
#ifndef caxElemTypeProp_h 
#define caxElemTypeProp_h

// Begin local includes

#include <caxEnum.h>
#include <caxStruct.h>
#include <caxMeshPropData.h>


// End local includes

int caxElemTypePropFirstCreation(caxENTITY* pEnt, const caxIntArray* ids,
    const caxMigrationType how_to_splt,
    const caxMigrationType how_to_merge,
    const caxPropertyKind property_kind,
    const int dominance_level,
    const caxElemControls* the_value,
    uint layerId);


/// Modifies the input String adds certain prefixes and suffixes to it.
int caxConvertCGPE_Types(const char* instr,  ///< Input string
    char** outstr       ///< output string
);



# endif
