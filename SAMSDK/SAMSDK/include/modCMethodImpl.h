/* -*- mode: c++ -*- */
#ifndef modCMethodImpl_h
#define modCMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethod.h>

//
// Forward Declarations
//
class modCMethodReceiver;
class modCStepStateInfo;
class mdmCMouseInfo;
//
// Class definition
//

class modCMethodImpl : public modCMethod
{
public:
    // Constructors, Destructor

    void SetMethodReceiver(modCMethodReceiver* mr) {
        methodReceiver = mr;
    };

    // CommitData is used to force the method impl to commit the data
    // This will trigger a value changed and processing of the
    // committed data should wait until the value changed
    virtual void CommitData();

    //
    // Methods called to change the state externally. ie from
    // a message from the GUI.
    // todo: consider adding an object to the hierarchy to
    // put these methods on rather than putting them at the top level.
    virtual void ExternalDone(const modCStepStateInfo*) = 0;
    virtual void ExternalValueChanged(const modCStepStateInfo*) = 0;
    virtual void ExternalDirectManipulation(
        const mdmCMouseInfo*
    ) = 0;

    virtual ~modCMethodImpl();

protected:
    modCMethodImpl() {
        methodReceiver = 0;
    };

    modCMethodReceiver* methodReceiver; // 16, 2

};


#endif  // #ifdef modCMethodImpl_h