#ifndef resHistoryClockContainer_h
#define resHistoryClockContainer_h

// Begin local includes
#include <clsListObj.h>
#include <resHistoryClock.h>

CLSLISTOBJ_DECL(resHistoryClock, resHistoryClockContainer);

#define CLS_ATTR_resHistoryClockContainer(MEMBER) CLS_ATTR_LISTOBJ(MEMBER, resHistoryClockContainer)
#define CLS_ATTR_resHistoryClockContainer_I(MEMBER) CLS_ATTR_LISTOBJ(MEMBER, resHistoryClockContainer)

#endif
