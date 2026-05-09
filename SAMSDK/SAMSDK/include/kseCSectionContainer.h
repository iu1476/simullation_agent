/*   -*- mode: c++ -*-   */
#ifndef kseCSectionContainer_h
#define kseCSectionContainer_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kseCSectionContainer.h
//
// Description:  Section container and iterator definition.
//

// Includes

// Begin local includes

#include <mdlMapString2ObjCow.h>
#include <cowArrayCOW.h>
//Forward declarations
class kseCSection;
COWARRAYCOW2_DECL(kseCSection, cowVirtual);

// Definition

MDLMAP_STRING_2_OBJ_COW_DECL(kseCSection, kseCSectionContainer);

#endif /* kseCSectionContainer_h */
