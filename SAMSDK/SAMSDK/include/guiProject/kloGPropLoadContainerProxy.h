/* -*- mode: c++ -*- */
#ifndef kloGPropLoadContainerProxy_h
#define kloGPropLoadContainerProxy_h

// DO NOT CREATE THIS OBJECT.  
// kseGPropSectionContainerQuery will do it for you. 
// USE THAT INSTEAD.

// Includes

// Begin Local Includes

#include <kloGLoadContainerProxy.h>

// Forward declarations

// Class definition

class kloGPropLoadContainerProxy : public kloGLoadContainerProxy
{
public:
    kloGPropLoadContainerProxy();
    virtual ~kloGPropLoadContainerProxy();
    kloGPropLoadContainerProxy(const qryGContext& context);
    kloGLoadProxy* GetLoad(const QString&);

    virtual cowListString Keys();
    virtual cow2DArrayString Summary();
};

#endif