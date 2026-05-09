/* -*- mode: c++ -*- */
#ifndef qryGPrimDictProxy_h
#define qryGPrimDictProxy_h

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


//
// Class definition
//

class qryGPrimDictProxy : public qryGProxy
{

public:

    // destructor:
    virtual ~qryGPrimDictProxy();
    // provide public accessor for path
    const omuPrimPath& Path() const { return intObjPath; }

    void SynchRegister();
    void SynchUnRegister();
    omuPrimDictionaryBase* GetValues();
    void CreateKeys();
protected:
    // Constructor

    qryGPrimDictProxy();
    virtual void QryHandler(const omuQueryPathMsg*);

    // intercept ResetPath
    virtual void ResetPath(const omuPrimPath&);


    omuPrimDictionaryBase* values; // 360, 45

    // method to processed the returned primitive
    bool SetValues(const omuPrimitive*);


private:

    // Copy constructor and operators with no definitions:
    qryGPrimDictProxy(const qryGPrimDictProxy&);
    qryGPrimDictProxy& operator=(const qryGPrimDictProxy&);
    int operator==(const qryGPrimDictProxy&) const;
    int operator!=(const qryGPrimDictProxy&) const;
};


#endif  // #ifdef qryGDictProxy_h