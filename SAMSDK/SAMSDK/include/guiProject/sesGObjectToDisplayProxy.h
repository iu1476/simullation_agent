/* -*- mode: c++ -*- */
#ifndef sesGObjectToDisplayProxy_h
#define sesGObjectToDisplayProxy_h

// Begin local includes
#include <qryGWrapperProxy.h>


class sesGVpContext;
class sesCVpContext;

// Typedefs

QRYG_WRAPPERPROXY_DECL(sesCVpContext, sesCObjectToDisplayProxy);

class sesGObjectToDisplayProxy : public sesCObjectToDisplayProxy
{
public:
    sesGObjectToDisplayProxy(const qryGContext& ctx, bool synch = true)
        :   sesCObjectToDisplayProxy(ctx, synch) { }
    virtual ~sesGObjectToDisplayProxy();
    const sesGVpContext& ConstGet();
    virtual void NotifyHook(bool);
};

#endif  // #ifdef sesGObjectToDisplayProxy_h