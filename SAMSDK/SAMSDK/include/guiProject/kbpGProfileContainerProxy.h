#ifndef kbpGProfileContainerProxy_h
#define kbpGProfileContainerProxy_h

// Begin Local Includes
#include <qryGDictProxy.h>
#include <kbpGBeamProfileProxy.h>

class kbpGProfileContainerProxy : public qryGDictProxy
{
public:

    kbpGProfileContainerProxy();
    kbpGProfileContainerProxy(const qryGContext& context);
    ~kbpGProfileContainerProxy();

    kbpGBeamProfileProxy* GetProfile(const QString&) const;

};
#endif  // #ifdef kbpGProfileContainerProxy_h