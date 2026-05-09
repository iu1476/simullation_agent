/* -*- mode: c++ -*- */
#ifndef sesGAssemblyProxy_h
#define sesGAssemblyProxy_h

//
// Begin local includes
//
#include <qryGProxy.h>

//
// Class definition
//

class sesGAssemblyProxy : public qryGProxy
{
public:
    sesGAssemblyProxy(const QString& modelName, bool trackRenames = false);
    ~sesGAssemblyProxy();

    bool IsOutOfDate();
    bool IsLocked();
    virtual void QryHandler(const omuQueryPathMsg*);

private:

    // Copy constructor and operators with no definitions:
    sesGAssemblyProxy(const sesGAssemblyProxy&);
    sesGAssemblyProxy& operator=(const sesGAssemblyProxy&);
    int operator==(const sesGAssemblyProxy&) const;
    int operator!=(const sesGAssemblyProxy&) const;

    bool trackRenames; // 360
    omuPrimPath* primaryRenamePath; // 368, 46
    QString primaryRenameKey; // 376, 47; 384, 48
    void lookForRenames(const omuQueryPathMsg* msg);
};

#endif  // #ifdef sesGAssemblyProxy_h