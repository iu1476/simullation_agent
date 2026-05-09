#ifndef dgtGDisplayGrpNamesAssyProxy_h
#define dgtGDisplayGrpNamesAssyProxy_h

// Begin local includes
#include <dgtGDisplayGrpNamesProxy.h>


class dgtGDisplayGrpNamesAssyProxy : public dgtGDisplayGrpNamesProxy
{
public:
    // Constructor and destructor:

    dgtGDisplayGrpNamesAssyProxy();
    ~dgtGDisplayGrpNamesAssyProxy();

    void ResetSymPtr();

private:
    // Copy constructor and operators with no definitions:
    dgtGDisplayGrpNamesAssyProxy(const dgtGDisplayGrpNamesAssyProxy&);
    dgtGDisplayGrpNamesAssyProxy& operator=(const dgtGDisplayGrpNamesAssyProxy&);
    int operator==(const dgtGDisplayGrpNamesAssyProxy&) const;
    int operator!=(const dgtGDisplayGrpNamesAssyProxy&) const;
};

#endif  // #ifdef dgtGDisplayGrpNamesAssyProxy_h