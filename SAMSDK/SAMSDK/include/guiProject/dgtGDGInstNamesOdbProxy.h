#ifndef dgtGDGInstNamesOdbProxy_h
#define dgtGDGInstNamesOdbProxy_h

// Description:
//
//    This file contains the definition of the dgtGDGInstNamesOdbProxy class.
//    This class defines a static interface for registering, unregistering,
//    and quering interface object data from the display group instance repos

// Begin local includes
#include <qryGInclusiveDictProxy.h>


class dgtGDGInstNamesOdbProxy : public qryGInclusiveDictProxy
{
public:
    // Constructor and destructor:

    dgtGDGInstNamesOdbProxy(const QString&);
    ~dgtGDGInstNamesOdbProxy();

    void ResetSymPtr(const QString&);

private:
    // Copy constructor and operators with no definitions:
    dgtGDGInstNamesOdbProxy(const dgtGDGInstNamesOdbProxy&);
    dgtGDGInstNamesOdbProxy& operator=(const dgtGDGInstNamesOdbProxy&);
    int operator==(const dgtGDGInstNamesOdbProxy&) const;
    int operator!=(const dgtGDGInstNamesOdbProxy&) const;
};

#endif  // #ifdef dgtGDGInstNamesOdbProxy_h