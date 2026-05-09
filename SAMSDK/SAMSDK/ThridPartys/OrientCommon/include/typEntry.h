#ifndef typEntry_h
#define typEntry_h

#include <typTypeTag.h>
#include <typTypedefs.h>

enum typTableTypes
{
    typ_ErrorTT,
    typ_VirtComponentTT,
    typ_ComponentTT,
    typ_AdoTT,
    typ_ExceptionTT,
    typ_ArrayTT,
    typ_SimpleTT,
    typ_Phase0TT
};

struct typEntry 
{
    typTableTypes kind;     // The category of this class
    typTypeTag cppParent;   // TypeConstructor; parent in C++ sense
    const char* name;       // Ado name
};


#endif  // #ifdef typEntry_h