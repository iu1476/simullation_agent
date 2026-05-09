/* -*- mode: c++ -*- */
#ifndef visGFrameDictProxy_h
#define visGFrameDictProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: visGFrameDictProxy.h
// 
// Description:  Proxy for frame containers
//

//
// Begin Local Includes
//
#include <qryGDictProxy.h>

//
// Class definition
//
class visGFrameDictProxy : public qryGDictProxy
{
public:
    visGFrameDictProxy(const qryGContext& context);
    ~visGFrameDictProxy();

    virtual bool IsValid();
    virtual void CheckDict();

protected:
    virtual void SynchRegister();
    virtual void QryHandler(const omuQueryPathMsg*);

    void MySetValues(omuPrimitiveCOW prim);

private:
    visGFrameDictProxy();
};

#endif  // #ifdef visGFrameDictProxy_h