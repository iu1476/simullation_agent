#ifndef resHistoryContainer_h
#define resHistoryContainer_h

// Begin local includes
#include <clsListObj.h>
#include <resHistory.h>

CLSLISTOBJ_DECL(resHistory, resHistoryContainer);

#define CLS_ATTR_resHistoryContainer(MEMBER) CLS_ATTR_LISTOBJ(MEMBER, resHistoryContainer)
#define CLS_ATTR_resHistoryContainer_I(MEMBER) CLS_ATTR_LISTOBJ(MEMBER, resHistoryContainer)

#endif
