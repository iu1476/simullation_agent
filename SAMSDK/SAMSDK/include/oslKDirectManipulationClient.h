/* -*- mode: c++ -*- */
#ifndef oslKDirectManipulationClient_h
#define oslKDirectManipulationClient_h


// Begin local includes

#include <mdmKDirectManipulationClient.h>


// Class definition

class oslKDirectManipulationClient : public mdmKDirectManipulationClient
{
public:

    // Constructor.
    oslKDirectManipulationClient() : mdmKDirectManipulationClient() {}

    // Destructor.
    ~oslKDirectManipulationClient();

    // Returns the direct manipulation client ID.
    virtual int GetId() = 0;
};


#endif  // #ifdef oslKDirectManipulationClient_h
