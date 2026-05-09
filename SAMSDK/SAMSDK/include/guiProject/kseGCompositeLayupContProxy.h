/* -*- mode: c++ -*- */
#ifndef kseGCompositeLayupContainerProxy_h
#define kseGCompositeLayupContainerProxy_h

// Includes

// Begin Local Includes
#include <qryGInclusiveDictProxy.h>
#include <kseGCompositeLayupProxy.h>

class kseGCompositeLayupContainerProxy : public qryGInclusiveDictProxy
{
public:
    kseGCompositeLayupContainerProxy(
        const qryGContext& context,
        bool trackRenames = false
    );
    kseGCompositeLayupContainerProxy();
    ~kseGCompositeLayupContainerProxy();

    kseGCompositeLayupProxy* GetLayup(const QString&) const;
    static void ContextChangeCB(void* data, bool valid);
    QString PrimaryObjectPath() const;
    void SetAssemblyContext(bool allLayups);

private:
    void ResetProxy(qryGContext& ctx);
    QString primObjPath; // 704, 88; 712, 89
    bool showAllLayups; // 720

};

#endif