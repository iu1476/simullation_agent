/* -*- mode: c++ -*- */
#ifndef kloGLoadContainerProxy_h
#define kloGLoadContainerProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <kloGLoadProxy.h>

// Forward declarations

// Class definition

class kloGLoadContainerProxy : public qryGInclusiveDictProxy
{
public:

    kloGLoadContainerProxy(const qryGContext& context, bool trackRenames = false);
    kloGLoadContainerProxy();
    ~kloGLoadContainerProxy();

    kloGLoadProxy* GetLoad(const QString&) const;
};

#endif