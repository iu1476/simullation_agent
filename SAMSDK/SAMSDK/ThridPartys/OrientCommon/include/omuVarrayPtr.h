// omu_VarrayPtr.h
// Variable-length arrays of pointers.

#ifndef omuVarrayPtr_h
#define omuVarrayPtr_h

// Begin local includes
#include <omuTypes.h>
#include <omuVarray.h>

// For now: obsolescent; use omu_Ptr instead.
typedef omuPtr Ptr;

typedef omuVarray<omuPtr> omuVarrayPtr;

#endif /* omu_VarrayPtr_h */
