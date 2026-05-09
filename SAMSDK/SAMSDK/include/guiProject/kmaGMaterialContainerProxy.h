#ifndef kmaGMaterialContainerProxy_h
#define kmaGMaterialContainerProxy_h
// Includes

// Begin Local Includes

#include <qryGDictProxy.h>

// Forward declarations
template <class T> class qryGWrapperProxy;
class kmaCMaterial;
typedef qryGWrapperProxy<kmaCMaterial> kmaGMaterialProxy;

// Class definition

class kmaGMaterialContainerProxy : public qryGDictProxy
{
public:

    kmaGMaterialContainerProxy(); // Uses current model
    kmaGMaterialContainerProxy(const qryGContext&);

    ~kmaGMaterialContainerProxy();

    // Create and return sub-option proxy - Client must cleanup

    kmaGMaterialProxy* GetMaterial(const QString&);
};

#endif  // #ifdef kmaGMaterialContainerProxy_h