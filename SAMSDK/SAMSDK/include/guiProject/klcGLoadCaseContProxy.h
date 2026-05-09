#ifndef klcGLoadCaseContProxy_h
#define klcGLoadCaseContProxy_h

// 
// Description:  Proxy for load case container
//

// Includes

// Begin Local Includes

#include <qryGDictProxy.h>
#include <klcGLoadCaseProxy.h>

// Class definition

class klcGLoadCaseContProxy : public qryGDictProxy
{ 
  public:

    klcGLoadCaseContProxy(); // Uses current step
    klcGLoadCaseContProxy(const QString& stepName);
    klcGLoadCaseContProxy(const qryGContext& context);
   ~klcGLoadCaseContProxy();

    klcGLoadCaseProxy*
        GetLoadCase(const QString&) const;
    klcGLoadCaseProxy*
        GetLoadCase(const QString& name,
                    const QString& stepName) const;
};

#endif  // #ifdef klcGLoadCaseContProxy_h
