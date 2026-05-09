/* -*- mode: c++ -*- */
#ifndef kseGSectionContainerProxy_h
#define kseGSectionContainerProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <kseGSectionProxy.h>

// Forward declarations

// Class definition

class kseGSectionContainerProxy : public qryGInclusiveDictProxy
{
public:

    kseGSectionContainerProxy(const qryGContext& context, bool trackRenames = false);
    kseGSectionContainerProxy();
    ~kseGSectionContainerProxy();

    kseGSectionProxy* GetSection(const QString&) const;
};

#endif