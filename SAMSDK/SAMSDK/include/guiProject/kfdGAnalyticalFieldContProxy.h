#ifndef kfdGAnalyticalFieldContainerProxy_h
#define kfdGAnalyticalFieldContainerProxy_h

// Includes

// Begin Local Includes
#include <qryGInclusiveDictProxy.h>
#include <qryGContext.h>
#include <kfdGAnalyticalFieldProxy.h>

// Forward declarations

// Class definition
class kfdGAnalyticalFieldContainerProxy : public qryGInclusiveDictProxy
{
public:
    kfdGAnalyticalFieldContainerProxy(); // uses current model
    kfdGAnalyticalFieldContainerProxy(const qryGContext& context);

    kfdGAnalyticalFieldProxy* GetAnalyticalField(const QString&) const;
};

#endif  // #ifdef kfdGAnalyticalFieldContainerProxy_h