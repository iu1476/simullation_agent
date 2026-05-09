#ifndef clsCtorDtorDefs_h
#define clsCtorDtorDefs_h
// Begin local includes

#include <clsIntCOW.h>

// End local includes

class clsReadVisitor;

typedef void* (*clsCtor)(clsReadVisitor& rv);
typedef void  (*clsDtor)(clsIntCOW* cow);

#endif
