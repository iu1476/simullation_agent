/* -*- mode: c++ -*- */
#ifndef kbcGPropBCContainerProxy_h
#define kbcGPropBCContainerProxy_h

// Includes

// Begin Local Includes

#include <kbcGBCContainerProxy.h>

// Forward declarations

// Class definition

class kbcGPropBCContainerProxy : public kbcGBCContainerProxy
{
public:
	kbcGPropBCContainerProxy();
	virtual ~kbcGPropBCContainerProxy();
	kbcGPropBCContainerProxy(const qryGContext& context);
	kbcGBCProxy* GetBC(const QString&);

	virtual cowListString Keys();
	virtual cow2DArrayString Summary();
};

#endif