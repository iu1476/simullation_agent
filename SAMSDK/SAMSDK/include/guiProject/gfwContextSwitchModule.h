/* -*- mode: c++ -*- */
#ifndef gfwContextSwitchModule_h
#define gfwContextSwitchModule_h

// Begin Local Includes
#include <QString>
#include <gfwSwitchModuleProcessor.h>

/**
 *    This class is sub-classed from gfwSwitchModuleProcessor in order
 *    to implement GUI functionality that first requires switching
 *    modules. Derived classes must implement the OnSwitchCompletion method.
 */

class gfwContextSwitchModule : public gfwSwitchModuleProcessor
{
public:
    virtual ~gfwContextSwitchModule();

protected:

    /// Complete the switch module processing.
    virtual void OnSwitchCompletion(
        bool sucess,	///< Flag: true if switch occured else false.
        bool newType	///< Flag: true if type to display changed else false.
    );
};

#endif