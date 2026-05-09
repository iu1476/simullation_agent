#ifndef dgtGDisplayGrpNamesOdbProxy_h
#define dgtGDisplayGrpNamesOdbProxy_h

// Begin local includes
#include <qryGInclusiveDictProxy.h>


class dgtGDisplayGrpNamesOdbProxy : public qryGInclusiveDictProxy
{
public:
    // Constructor and destructor:
    dgtGDisplayGrpNamesOdbProxy();
    ~dgtGDisplayGrpNamesOdbProxy();

    void ResetSymPtr();

private:
    // Copy constructor and operators with no definitions:
    dgtGDisplayGrpNamesOdbProxy(const dgtGDisplayGrpNamesOdbProxy&);
    dgtGDisplayGrpNamesOdbProxy& operator=(const dgtGDisplayGrpNamesOdbProxy&);
    int operator==(const dgtGDisplayGrpNamesOdbProxy&) const;
    int operator!=(const dgtGDisplayGrpNamesOdbProxy&) const;
};

#endif  // #ifdef dgtGDisplayGrpNamesOdbProxy_h