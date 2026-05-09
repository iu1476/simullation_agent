/* -*- mode: c++ -*- */
#ifndef korGFieldContainerProxy_h
#define korGFieldContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korGFieldContainerProxy.h
// 
// Description:  Proxy for field container
//

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <qryGContext.h>
#include <korGFieldOutputProxy.h>
  
// Forward declarations

// Class definition

class korGFieldContainerProxy : public qryGInclusiveDictProxy
{
  public:

    korGFieldContainerProxy();		// uses current model
    korGFieldContainerProxy(const qryGContext& context);
	~korGFieldContainerProxy();


    korGFieldOutputProxy* GetFieldOutput(const QString&) const;
};

#endif  // #ifdef korGFieldContainerProxy_h
