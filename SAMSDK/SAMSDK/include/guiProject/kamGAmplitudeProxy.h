/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeProxy_h
#define kamGAmplitudeProxy_h

// Includes

// Begin Local Includes

#include <kamGAmplitudeProxyBase.h>
#include <qryGContext.h>
#include <cowListString.h>

class kamGAmplitudeProxy : public kamGAmplitudeProxyBase
{
public:
    kamGAmplitudeProxy(const qryGContext&);
    ~kamGAmplitudeProxy();

private:
    // Copy constructor and operators with no definitions:
    kamGAmplitudeProxy(const kamGAmplitudeProxy&);
    kamGAmplitudeProxy& operator=(const kamGAmplitudeProxy&);
    int operator==(const kamGAmplitudeProxy&) const;
    int operator!=(const kamGAmplitudeProxy&) const;
};

#endif