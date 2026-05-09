/* -*- mode: c++ -*- */
#ifndef sesGModelContainerQuery_h
#define sesGModelContainerQuery_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGModelContainerQuery.h
// 
// Description:  Class which provides a convenient, efficient way of getting
//               information on the model container.  The Singleton
//               pattern is used to eliminate extra container proxies.
//

// Includes

// Begin Local Includes

#include <sesGModelContainerProxy.h>

// Forward declarations

// Class definition

class sesGModelContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static sesGModelContainerProxy* Proxy();


protected:

    sesGModelContainerQuery();
    ~sesGModelContainerQuery();

private:

    static sesGModelContainerQuery* theInstance;

    sesGModelContainerProxy* containerProxy;
};

#endif  // #ifdef sesGModelContainerQuery_h