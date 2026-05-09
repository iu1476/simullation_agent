/* -*- mode: c++ -*- */
#ifndef kbcGBCContainerProxy_h
#define kbcGBCContainerProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <kbcGBCProxy.h>

// Forward declarations

// Class definition

class kbcGBCContainerProxy : public qryGInclusiveDictProxy
{
public:

    kbcGBCContainerProxy(const qryGContext& context, bool trackRenames = false);
    kbcGBCContainerProxy();
    ~kbcGBCContainerProxy();

    kbcGBCProxy* GetBC(const QString&) const;
};

#endif