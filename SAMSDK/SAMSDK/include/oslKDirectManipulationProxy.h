#ifndef oslKDirectManipulationProxy_h
#define oslKDirectManipulationProxy_h


// Begin local includes

#include <mdmKDirectManipulationClient.h>


// Class definition

class oslKDirectManipulationProxy : public mdmKDirectManipulationClient
{
public:

    // Constructor.
    oslKDirectManipulationProxy() : mdmKDirectManipulationClient() {}

    // Destructor.
    ~oslKDirectManipulationProxy();

    // Performs direct manipulations in viewport(s) based on the given
    // information; returns true if manipulations are performed and the
    // information should not be given to the next direct manipulation client.
    virtual bool DirectManipulation(const mdmCDirectManipInfo&);
};


#endif  // #ifdef oslKDirectManipulationProxy