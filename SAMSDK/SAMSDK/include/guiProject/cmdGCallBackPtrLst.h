#ifndef cmdGCallBackPtrLst_h
#define cmdGCallBackPtrLst_h
// Begin local includes
#include <cowList.h>
#include <omnCallback.h>

typedef omnCallback<bool> *cbPtr;
COWLIST_DECL(cbPtr, CbListType)

#endif
