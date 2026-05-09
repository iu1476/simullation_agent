/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeContainerProxy_h
#define kamGAmplitudeContainerProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <cowListBool.h>
#include <cow2DArrayString.h>

// Forward declarations

class kamGAmplitudeProxy;

// Class definition

class kamGAmplitudeContainerProxy : public qryGInclusiveDictProxy
{
public:
    kamGAmplitudeContainerProxy();
    kamGAmplitudeContainerProxy(const qryGContext& context);
    ~kamGAmplitudeContainerProxy();

    kamGAmplitudeProxy* GetAmplitude(const QString&);

    cowListString UnsuppressedKeys();
    cowListBool SuppressionList();
};
#endif  // #ifdef kamGAmplitudeContainerProxy_h