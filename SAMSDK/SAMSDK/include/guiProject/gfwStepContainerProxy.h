/* -*- mode: c++ -*- */
#ifndef gfwStepContainerProxy_h
#define gfwStepContainerProxy_h

// Includes

// Begin Local Includes
#include <qryGDictProxy.h>

// Forward declarations

/**
 *  This class provide a query proxy for the step repository.
 *  Clients can construct this class and register callbacks that
 *  are triggered when the repository changes.
 */


class gfwStepContainerProxy : public qryGDictProxy
{
public:

    /// Constructor.
    gfwStepContainerProxy();

    /// Destructor.
    ~gfwStepContainerProxy();

    virtual cowListString Keys();

private:

};

#endif  // #ifdef gfwStepContainerProxy_h