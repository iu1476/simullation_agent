/* -*- mode: c++ -*- */
#ifndef typTypeTag_h
#define typTypeTag_h

// Begin local includes
#include <qglobal.h>


// an index into the type tables is a 32-bit quantity
typedef uint typTypeTag;

//                                                          
// Constants
//


// mask off lower 16 bits;
const uint typFacilityMask = 0xFFFF0000;
const uint typClassMask    = 0x0000FFFF;

// enumerated type used to distinguish between a type of
// typ_NONE, typ_ANY, or a type of typ_OBJ for, respectively, a 
// primitive type and any mem_ObjectPtr or obj_ObjectPtr.
enum typTypeKind {
    typ_none = 1,
    typ_any = 2,
    typ_obj = 3,
    typ_ado = 4
};


// This will be used primarily to indicate that no component is passed
// in a message.
const typTypeTag typNONE = 0x00000000 | typ_none;


// NO_PARENT should be replaced with typ_OBJ. If a class has
// typ_ObjectPtr as its base class, then typ_OBJ should be the
// appropriate entry in the cpp_parent field in the appropriate
// type table.  

const typTypeTag typANY = 0x00000000 | typ_any;
const typTypeTag typOBJ = 0x00000000 | typ_obj;
const typTypeTag typADO = 0x00000000 | typ_ado;

#endif









