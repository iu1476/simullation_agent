/* -*- mode: c++ -*- */
#ifndef dgtGDisplayGrpNamesPrtProxy_h
#define dgtGDisplayGrpNamesPrtProxy_h

// Begin local includes
#include <dgtGDisplayGrpNamesProxy.h>

class dgtGDisplayGrpNamesPrtProxy : public dgtGDisplayGrpNamesProxy
{

public:
    // Constructor and destructor:
    dgtGDisplayGrpNamesPrtProxy();
    ~dgtGDisplayGrpNamesPrtProxy();
 
    void ResetSymPtr();

private:
    // Copy constructor and operators with no definitions:
    dgtGDisplayGrpNamesPrtProxy( const dgtGDisplayGrpNamesPrtProxy & );
    dgtGDisplayGrpNamesPrtProxy & operator=( const dgtGDisplayGrpNamesPrtProxy & );
    int operator==( const dgtGDisplayGrpNamesPrtProxy & ) const;
    int operator!=( const dgtGDisplayGrpNamesPrtProxy & ) const;
};

#endif  // #ifdef dgtGDisplayGrpNamesPrtProxy_h
