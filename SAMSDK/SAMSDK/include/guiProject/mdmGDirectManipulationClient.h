/* -*- mode: c++ -*- */
#ifndef mdmGDirectManipulationClient_h
#define mdmGDirectManipulationClient_h


// Begin local includes

// Forward declarations

class omuPrimTuple;


// Class definition

class mdmGDirectManipulationClient
{
public:

    // Constructor.
    mdmGDirectManipulationClient() {}

    // Destructor.
    virtual ~mdmGDirectManipulationClient();

    // Handles the reply sent by the Kernel responding to a synchronous direct
    // manipulation message.
    virtual void DirectManipulationReply(
        bool,                         // true if the sent information was used.
        const omuPrimTuple*         // Custom data.
    ) = 0;
};


#endif  // #ifdef mdmGDirectManipulationClient_h