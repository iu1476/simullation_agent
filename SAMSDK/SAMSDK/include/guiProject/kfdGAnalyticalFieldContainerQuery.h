/* -*- mode: c++ -*- */
#ifndef kfdGAnalyticalFieldContainerQuery_h
#define kfdGAnalyticalFieldContainerQuery_h

// Includes

// Begin Local Includes

#include <kfdGAnalyticalFieldContProxy.h>

// Forward declarations

// Class definition

class kfdGAnalyticalFieldContainerQuery
{
public:
    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kfdGAnalyticalFieldContainerProxy* Proxy();
protected:
    kfdGAnalyticalFieldContainerQuery();
    ~kfdGAnalyticalFieldContainerQuery();

private:
    static kfdGAnalyticalFieldContainerQuery* theInstance;

    kfdGAnalyticalFieldContainerProxy* containerProxy; // 0, 0
};

#endif  // #ifdef kfdGAnalyticalFieldContainerQuery_h