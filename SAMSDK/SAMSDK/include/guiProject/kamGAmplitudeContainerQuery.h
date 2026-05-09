/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeContainerQuery_h
#define kamGAmplitudeContainerQuery_h

// Includes

// Begin Local Includes

#include <kamGAmplitudeContainerProxy.h>

// Forward declarations

// Class definition

class kamGAmplitudeContainerQuery
{
public:
    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kamGAmplitudeContainerProxy* Proxy();
protected:
    kamGAmplitudeContainerQuery();
    ~kamGAmplitudeContainerQuery();

private:
    static kamGAmplitudeContainerQuery* theInstance;

    kamGAmplitudeContainerProxy* containerProxy; // 0, 0
};

#endif  // #ifdef kamGAmplitudeContainerQuery_h