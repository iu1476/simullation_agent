/* -*- mode: c++ -*- */
#ifndef sesGModelContainerProxy_h
#define sesGModelContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: sesGModelContainerProxy.h
// 
// Description:  Proxy for model containers
//

// Includes

// Begin Local Includes

#include <qryGDictProxy.h>
#include <cowListString.h>

// Forward declarations
class sesGModelProxy;

// Class definition

class sesGModelContainerProxy : public qryGDictProxy
{
public:

    sesGModelContainerProxy();
    ~sesGModelContainerProxy();

    sesGModelProxy* GetModel(const QString& name) const;
    int ModelType(const QString& name);

private:

    // Copy constructor and operators with no definitions:
    sesGModelContainerProxy(const sesGModelContainerProxy&);
    sesGModelContainerProxy& operator=(const sesGModelContainerProxy&);
    int operator==(const sesGModelContainerProxy&) const;
    int operator!=(const sesGModelContainerProxy&) const;

};

#endif  // #ifdef sesGModelContainerProxy_h