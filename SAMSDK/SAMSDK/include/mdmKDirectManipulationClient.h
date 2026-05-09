/* -*- mode: c++ -*- */
#ifndef mdmKDirectManipulationClient_h
#define mdmKDirectManipulationClient_h

// Begin local includes

// Forward declarations

class mdmCDirectManipInfo;
class omuPrimTuple;


// Class definition

class mdmKDirectManipulationClient
{
public:

    // Constructor.
    mdmKDirectManipulationClient() {}

    // Destructor.
    virtual ~mdmKDirectManipulationClient();

    // Performs direct manipulations in viewport(s) based on the given
    // information; returns true if manipulations are performed and the
    // information should not be given to the next direct manipulation client.
    virtual bool DirectManipulation(const mdmCDirectManipInfo&) = 0;

    // Sets the custom data to be sent with the reply message responding to the
    // synchronous direct manipulation message being processed.
    void SetReplyMessageData(const omuPrimTuple&);
};

#endif  // #ifdef mdmKDirectManipulationClient_h