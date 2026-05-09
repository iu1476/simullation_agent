/* -*- mode: c++ -*- */
#ifndef kseGPropSectionContainerQuery_h
#define kseGPropSectionContainerQuery_h

// Includes

// Begin Local Includes

#include <kseGPropSectionContainerProxy.h>

// Forward declarations

// Class definition

class kseGPropSectionContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kseGPropSectionContainerProxy* Proxy();

protected:

    kseGPropSectionContainerQuery();
    ~kseGPropSectionContainerQuery();

private:

    static kseGPropSectionContainerQuery* theInstance;
    kseGPropSectionContainerProxy* containerProxy;
};

#endif  // #ifdef kseGPropSectionContainerQuery_h