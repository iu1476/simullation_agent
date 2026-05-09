/* -*- mode: c++ -*- */
#ifndef qryGWrapperProxy_h
#define qryGWrapperProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGWrapperProxyBase.h>

//
// Forward declarations
//
class omuPrimWrapper;

//
// Class definition
//

template <class T>
class qryGWrapperProxy : public qryGWrapperProxyBase
{
public:

    // Constructor/destructor:

    qryGWrapperProxy(const qryGContext& _c, bool synch = true)
        :qryGWrapperProxyBase(synch)
    {
        ResetContext(_c);
    }

    virtual ~qryGWrapperProxy();

    const T& ConstGet();

private:

    // Copy constructor and operators with no definitions:
    qryGWrapperProxy(const qryGWrapperProxy<T>&);
    qryGWrapperProxy<T>& operator=(const qryGWrapperProxy<T>&);
    int operator==(const qryGWrapperProxy<T>&) const;
    int operator!=(const qryGWrapperProxy<T>&) const;

};

#define QRYG_WRAPPERPROXY_DECL(TYPE,NAME)\
typedef qryGWrapperProxy<TYPE> NAME;

#endif  // #ifdef qryGWrapperProxy_h