/* -*- mode: c++ -*- */
#ifndef kseGPropSectionContainerProxy_h
#define kseGPropSectionContainerProxy_h

// DO NOT CREATE THIS OBJECT.  
// kseGPropSectionContainerQuery will do it for you. 
// USE THAT INSTEAD.

// Includes

// Begin Local Includes

#include <kseGSectionContainerProxy.h>

// Forward declarations

// Class definition

class kseGPropSectionContainerProxy : public kseGSectionContainerProxy
{
public:
    kseGPropSectionContainerProxy();
    virtual ~kseGPropSectionContainerProxy();
    kseGPropSectionContainerProxy(const qryGContext& context);
    kseGSectionProxy* GetPropertySection(const QString&);

    virtual cowListString Keys();
    virtual cow2DArrayString Summary();
};

#endif