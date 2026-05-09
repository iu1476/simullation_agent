/* -*- mode: c++ -*- */
#ifndef oslGDMReplyHandler_h
#define oslGDMReplyHandler_h

// Begin local includes

// Forward declarations

class omuPrimTuple;


// Class definition

class oslGDMReplyHandler
{
public:

    // Constructor.
    oslGDMReplyHandler() {}

    // Destructor.
    virtual ~oslGDMReplyHandler();

    // Returns the reply handler ID.
    virtual int GetId() = 0;

    // Performs necessary actions upon receiving the reply to a synchronous
    // direct manipulation message.
    virtual void HandleReply(const omuPrimTuple&) = 0;
};


#endif  // #ifdef oslGDMReplyHandler_h