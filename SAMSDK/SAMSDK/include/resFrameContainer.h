#ifndef resFrameContainer_h
#define resFrameContainer_h

// Begin local includes
#include <clsListObj.h>
#include <resFrame.h>

CLSLISTOBJ_DECL(resFrame, resFrameContainer);

#define CLS_ATTR_resFrameContainer(MEMBER) CLS_ATTR_LISTOBJ(MEMBER,resFrameContainer)
#define CLS_ATTR_resFrameContainer_I(MEMBER) CLS_ATTR_LISTOBJ(MEMBER,resFrameContainer)

#endif
