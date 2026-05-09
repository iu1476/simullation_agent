/* -*- mode: c++ -*- */
#ifndef rgnGSurfaceProxy_h
#define rgnGSurfaceProxy_h


//
// Begin Local Includes
//
#include <qryGDictProxy.h>
#include <cowListString.h>

class rgnGSurfaceProxy : public qryGDictProxy
{

public:

    // default is AssemblyAndPartInstance
    rgnGSurfaceProxy(bool internal = false);
    ~rgnGSurfaceProxy();

    void SetAssemblyContext(bool withInstances = true);
    void SetPartContext();

    void RegisterSessionProxy();
    void UnregisterSessionProxy();

private:

    static void SessionCB(void* clientData, bool);
    // Copy constructor and operators with no definitions:
    rgnGSurfaceProxy(const rgnGSurfaceProxy&);
    rgnGSurfaceProxy& operator=(const rgnGSurfaceProxy&);
    int operator==(const rgnGSurfaceProxy&) const;
    int operator!=(const rgnGSurfaceProxy&) const;

    bool internalFlag;
    bool showInstanceSurfaces;

};

#endif  // #ifdef rgnGSurfaceProxy_h