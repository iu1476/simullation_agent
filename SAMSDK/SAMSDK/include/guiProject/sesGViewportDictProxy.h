/* -*- mode: c++ -*- */
#ifndef sesGViewportDictProxy_h
#define sesGViewportDictProxy_h

// Begin local includes
#include <qryGDictProxy.h>

// Class definition
class sesGViewportDictProxy : public qryGDictProxy
{
public:
    sesGViewportDictProxy();
    ~sesGViewportDictProxy();

    virtual QString CopyConstructorCmd() const;

private:

    // Copy constructor and operators with no definitions:
    sesGViewportDictProxy(const sesGViewportDictProxy&);
    sesGViewportDictProxy& operator=(const sesGViewportDictProxy&);
    int operator==(const sesGViewportDictProxy&) const;
    int operator!=(const sesGViewportDictProxy&) const;
};

#endif  // #ifdef sesGViewportDictProxy_h