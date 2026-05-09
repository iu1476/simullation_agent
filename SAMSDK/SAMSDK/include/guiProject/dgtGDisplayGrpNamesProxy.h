#ifndef dgtGDisplayGrpNamesProxy_h
#define dgtGDisplayGrpNamesProxy_h

// Begin local includes
#include <qryGInclusiveDictProxy.h>
#include <cowListString.h>
#include <cow2DArrayString.h>

class dgtGDisplayGrpNamesProxy : public qryGInclusiveDictProxy
{

public:
    dgtGDisplayGrpNamesProxy();
    virtual ~dgtGDisplayGrpNamesProxy();

    virtual void ResetSymPtr();

private:
    // Copy constructor and operators with no definitions:
    dgtGDisplayGrpNamesProxy( const dgtGDisplayGrpNamesProxy & );
    dgtGDisplayGrpNamesProxy & operator=( const dgtGDisplayGrpNamesProxy & );
    int operator==( const dgtGDisplayGrpNamesProxy & ) const;
    int operator!=( const dgtGDisplayGrpNamesProxy & ) const;
};

#endif  // #ifdef dgtGDisplayGrpNamesProxy_h
