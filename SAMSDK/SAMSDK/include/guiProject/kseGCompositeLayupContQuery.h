/* -*- mode: c++ -*- */
#ifndef kseGCompositeLayupContQuery_h
#define kseGCompositeLayupContQuery_h


// Includes

// Begin Local Includes

#include <kseGCompositeLayupContProxy.h>

// Forward declarations

// Class definition

class kseGCompositeLayupContQuery
{
public:

    static void Finalize();

    static kseGCompositeLayupContainerProxy* Proxy(bool allLayups = false);

protected:

    kseGCompositeLayupContQuery();
    ~kseGCompositeLayupContQuery();

private:

    static kseGCompositeLayupContQuery* theInstance;
    kseGCompositeLayupContainerProxy* containerProxy;
    kseGCompositeLayupContainerProxy* allLayupsContainerProxy;
};

#endif  // #ifdef kseGCompositeLayupContQuery_h