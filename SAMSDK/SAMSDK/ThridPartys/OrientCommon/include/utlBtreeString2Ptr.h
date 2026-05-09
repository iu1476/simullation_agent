#ifndef utlBtreeString2Ptr_h
#define utlBtreeString2Ptr_h

// Begin local includes
#include <cowBtreeCompare.h>
#include <QString>
#include <omiBtree.h>

typedef void* Ptr;

OMIBTREE_DECL(QString, Ptr, utlBtreeString2Ptr);

#endif