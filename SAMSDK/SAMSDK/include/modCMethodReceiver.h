/* -*- mode: c++ -*- */
#ifndef modCMethodReceiver_h
#define modCMethodReceiver_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

//
// Constants
//
class modCMethod;

//
// Class definition
//

class modCMethodReceiver
{
public:
    // Constructors, Destructor

    //
    // Interface that the method expects to be able to callback on 
    //
    enum DirectManipReason {    // Reason the DirectManip. method was called.
        BeginDirectManip,       // Begin: Expect to get DirectManip messages
        EndDirectManip,         // End:   No more DirectManip will be sent
                                //        until next Begin.
        PauseDirectManip,	// Sent on mouse pause when timer fires.
        DirectManip             // DirectManip : Most recent state 
    };

    virtual void DirectManipulation(
        DirectManipReason,
        modCMethod*	              // which method
    ) = 0;
    virtual void ValueChanged(modCMethod*) = 0;
    virtual void Done(modCMethod*) = 0;

protected:
    modCMethodReceiver() {};
    virtual ~modCMethodReceiver();
};

#endif  // #ifdef modCMethodReceiver_h