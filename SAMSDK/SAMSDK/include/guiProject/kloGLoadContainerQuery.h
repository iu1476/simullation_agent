/* -*- mode: c++ -*- */
#ifndef kloGLoadContainerQuery_h
#define kloGLoadContainerQuery_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kloGLoadContainerQuery.h
// 
// Description:  Class which provides a convenient, efficient way of getting
//               information on a model's load container.  The Singleton
//               pattern is used to eliminate extra step container proxies.
//

// Includes

// Begin Local Includes

#include <kloGLoadContainerProxy.h>

// Forward declarations

// Class definition

class kloGLoadContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kloGLoadContainerProxy* Proxy();

protected:

    kloGLoadContainerQuery();
    ~kloGLoadContainerQuery();

private:

    static kloGLoadContainerQuery* theInstance;
    kloGLoadContainerProxy* containerProxy;
};

#endif  // #ifdef kloGLoadContainerQuery_h