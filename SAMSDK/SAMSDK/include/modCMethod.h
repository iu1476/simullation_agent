/* -*- mode: c++ -*- */
#ifndef modCMethod_h
#define modCMethod_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCMethodReceiver.h>

//
// Forward declarations
//
class mdmCMouseInfo;
class mdmCCrossingInfo;
//
// Class definition
//

class modCMethod : public  modCMethodReceiver
{
public:
    virtual ~modCMethod();
    //
    // Action types
    //
    typedef void (modCMethod::* DMAction)(const mdmCMouseInfo*);
    typedef void (modCMethod::* CrossingAction)(const mdmCCrossingInfo*);
    //
    // Standard methods
    //
    virtual void Execute() = 0;
    virtual void Cancel() = 0;
    virtual void Suspend() = 0;
    virtual void Resume() = 0;


    // CommitData is used to force the method  to commit the data
    // It should pass on the responsibility to the method impl
    // This will trigger a value changed and processing of the
    // committed data should wait until the value changed
    virtual void CommitData();


    //
    // Implement some of the Receiver interface  so that
    // some of the interface can be optional.
    //
    virtual void DirectManipulation(
        DirectManipReason,
        modCMethod*	              // which method
    );
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);


protected:
    // Constructors, Destructor
    // the recipient of the data collected
    modCMethod(modCMethodReceiver*);
    modCMethod();

    modCMethodReceiver* receiver; // 8, 1

};

#endif  // #ifdef modCMethod_h