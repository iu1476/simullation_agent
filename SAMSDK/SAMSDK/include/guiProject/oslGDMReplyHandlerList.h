#ifndef oslGDMReplyHandlerList_h
#define oslGDMReplyHandlerList_h


// Begin local includes
#include <cowList.h>
#include <oslGDMReplyHandler.h>

typedef oslGDMReplyHandler* oslGDMReplyHandlerPtr;

COWLIST_ITER_DECL(oslGDMReplyHandlerPtr, oslGDMReplyHandlerList);


#endif  // oslGDMReplyHandlerList_h