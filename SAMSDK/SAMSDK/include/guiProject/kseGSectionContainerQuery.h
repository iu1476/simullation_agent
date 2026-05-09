/* -*- mode: c++ -*- */
#ifndef kseGSectionContainerQuery_h
#define kseGSectionContainerQuery_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kseGSectionContainerQuery.h
// 
// Description:  Class which provides a convenient, efficient way of getting
//               information on a model's section container.  The Singleton
//               pattern is used to eliminate extra step container proxies.
//

// Includes

// Begin Local Includes

#include <kseGSectionContainerProxy.h>

// Forward declarations

// Class definition

class kseGSectionContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kseGSectionContainerProxy* Proxy();

protected:

    kseGSectionContainerQuery();
    ~kseGSectionContainerQuery();

private:

    static kseGSectionContainerQuery* theInstance;
    kseGSectionContainerProxy* containerProxy;
};

#endif  // #ifdef kseGSectionContainerQuery_h