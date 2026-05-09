/* -*- mode: c++ -*- */
#ifndef qryGMemberProxy_h
#define qryGMemberProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <qryGProxy.h>
#include <omuTypeTable.h>


//
// Forward declarations
//


//
// Class definition
//

class qryGMemberProxy : public qryGProxy
{

public:

    // destructor:

    virtual ~qryGMemberProxy();

    // virtuals from the base class that are overwritten to handle the
    // primitive returned by member methods of interface objects

    virtual bool IsValid();

    virtual void CheckDict();

    const omuPrimitive* ConstGet();

protected:

    // Constructor

    qryGMemberProxy(typTypeTag _expectedMemberType);

    // virtuals from the base class that are overwritten to handle the
    // primitive returned by member methods of interface objects

    virtual void SynchRegister();

    virtual void SynchUnRegister();

    virtual void QryHandler(const omuQueryPathMsg*);

    omuPrimitive* values; // 360, 45

    // method to processed the returned primitive
    bool SetValues(const omuPrimitive*);

private:

    // Copy constructor and operators with no definitions:
    qryGMemberProxy(const qryGMemberProxy&);
    qryGMemberProxy& operator=(const qryGMemberProxy&);
    int operator==(const qryGMemberProxy&) const;
    int operator!=(const qryGMemberProxy&) const;

    typTypeTag memberType; // 368, 92
};


#endif  // #ifdef qryGMemberProxy_h