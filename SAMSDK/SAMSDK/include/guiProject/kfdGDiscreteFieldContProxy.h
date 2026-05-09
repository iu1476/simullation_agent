/* -*- mode: c++ -*- */
#ifndef kfdGDiscreteFieldContProxy_h
#define kfdGDiscreteFieldContProxy_h

// Includes

// Begin Local Includes
#include <qryGInclusiveDictProxy.h>
#include <qryGContext.h>
#include <kfdGDiscreteFieldProxy.h>

// Forward declarations

// Class definition
class kfdGDiscreteFieldContProxy : public qryGInclusiveDictProxy
{
public:
	kfdGDiscreteFieldContProxy();       // uses current model
	kfdGDiscreteFieldContProxy(const qryGContext& context);

	kfdGDiscreteFieldProxy* GetDiscreteField(const QString&) const;
};

#endif
