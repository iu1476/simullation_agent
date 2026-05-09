/* -*- mode: c++ -*- */
#ifndef kprGStepContainerQuery_h
#define kprGStepContainerQuery_h

// Includes

// Begin Local Includes

#include <kprGStepContainerProxy.h>

// Forward declarations

// Class definition

class kprGStepContainerQuery
{
public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    // NOTE: UnsuppressedAnalysisProxy() & UnsuppressedProxy() have limitations 
    // further noted in kprGStepContainerProxy.h

    static kprGUnsuppressedAnalysisStepContainerProxy* UnsuppressedAnalysisProxy();
    static kprGUnsuppressedStepContainerProxy* UnsuppressedProxy();
    static kprGStepContainerProxy* Proxy();


protected:

    kprGStepContainerQuery();
    ~kprGStepContainerQuery();

private:

    static kprGStepContainerQuery* theInstance;

    kprGStepContainerProxy* containerProxy; // 0, 0
    kprGUnsuppressedAnalysisStepContainerProxy* analysisContainerProxy; // 8, 1
    kprGUnsuppressedStepContainerProxy* unsuppressedContainerProxy; // 16, 2
};

#endif  // #ifdef kprGStepContainerQuery_h