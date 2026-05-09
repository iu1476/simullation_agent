/* -*- mode: c++ -*- */
#ifndef kloGPropLoadContainerQuery_h
#define kloGPropLoadContainerQuery_h

// Includes

// Begin Local Includes

#include <kloGPropLoadContainerProxy.h>

// Forward declarations

// Class definition

class kloGPropLoadContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kloGPropLoadContainerProxy* Proxy();

protected:

    kloGPropLoadContainerQuery();
    ~kloGPropLoadContainerQuery();

private:

    static kloGPropLoadContainerQuery* theInstance;
    kloGPropLoadContainerProxy* containerProxy;
};

#endif  // #ifdef kloGPropLoadContainerQuery_h