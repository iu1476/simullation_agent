/* -*- mode: c++ -*- */
#ifndef qryGWrapperProxyBase_h
#define qryGWrapperProxyBase_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGProxy.h>


//
// Forward declarations
//
class omuPrimWrapper;

//
// Class definition
//

class qryGWrapperProxyBase : public qryGProxy
{

public:

    // Constructor/destructor:

    qryGWrapperProxyBase(bool synch = true);

    virtual ~qryGWrapperProxyBase();

    // test to see if sym query returns valid wrapper
    virtual bool IsValid();

    // Public interface to CheckWrapper logic
    //   Note: This interface exists to help work-around a 
    //   6.2 bug that causes the application to terminate.
    //   It may be removed at a later time once the problem
    //   is better understood.
    bool IsWrapperSequenceValid();

    virtual void QryHandler(const omuQueryPathMsg*);

protected:

    virtual void SynchRegister();

    virtual void SynchUnRegister();

    void CheckWrapper();
    bool CheckSequence(); // Logic used by CheckWrapper
    omuPrimWrapper* wrapper;

private:

    // Copy constructor and operators with no definitions:
    qryGWrapperProxyBase(const qryGWrapperProxyBase&);
    qryGWrapperProxyBase& operator=(const qryGWrapperProxyBase&);
    int operator==(const qryGWrapperProxyBase&) const;
    int operator!=(const qryGWrapperProxyBase&) const;

};

#endif  // #ifdef qryGWrapperProxyBase_h