/* -*- mode: c++ -*- */
#ifndef kbcGBCContainerQuery_h
#define kbcGBCContainerQuery_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcGBCContainerQuery.h
// 
// Description:  Class which provides a convenient, efficient way of getting
//               information on a model's BC container.  The Singleton
//               pattern is used to eliminate extra step container proxies.
//

// Includes

// Begin Local Includes

#include <kbcGBCContainerProxy.h>

// Forward declarations

// Class definition

class kbcGBCContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kbcGBCContainerProxy* Proxy();

protected:

    kbcGBCContainerQuery();
    ~kbcGBCContainerQuery();

private:

    static kbcGBCContainerQuery* theInstance;
    kbcGBCContainerProxy* containerProxy;
};

#endif  // #ifdef kbcGBCContainerQuery_h