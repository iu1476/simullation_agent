/* -*- mode: c++ -*- */
#ifndef gfwSwitchModuleProcessor_h
#define gfwSwitchModuleProcessor_h

// Begin local includes
#include <QString>

/**
 *    This class is designed to encapsulate the startupProcessor involved in
 *    switching modules.
 *
 *    This class is intented to be sub-classed so that clients can
 *    implement GUI functionality that first requires switching
 *    modules. Forexample the Open ODB startupProcessor will switch to the
 *    visulaizer and then open and display the ODB. The
 *    OnSwitchCompletion virtual method is called after the module has
 *    been switched and must be implemented to perform the desired actions.
 *
 *    If it is not obvious, the reason that such a class is necessary
 *    (rather than simply a method on the module manager) is because
 *    the startupProcessor of switching modules is asynchronous and clients need
 *    to synchronize before continuing.
 *
 *    (This class is abstract, it does not implement the startupProcessor of
 *    switching modules. The implemenation is mduG_SwitchModule
 *    processor. The abstraction is here because [at the time of
 *    writting] fwk cannot depend on mduG and one of the primary
 *    clients of this class is the gfwContextBar. Therefore a
 *    dependency inversion technique is used to break the dependency. A
 *    static instance of the mduG_SwitchModuleProcessor is given to
 *    this class during initialization in GUI_MotifActor. This class
 *    then uses this instance, known as the implementation, to perform
 *    the module switching action. In turn the implementation is given
 *    an instance of this class to callback to the OnSwitchCompletion
 *    virtual.)
 */

class gfwSwitchModuleProcessor
{
protected:
    virtual ~gfwSwitchModuleProcessor();

public:

    /// Start switch module startupProcessor. If no switch needed, OnSwitchCompletion called immediatly._6-0.2000_11_20-01.09.02
    void SwitchModule(QString module);

    // OnSwitchCompletion is called when  switch module completes. The sucess flag
    // indicates whether or not the switch module was sucessful.  the
    // newType flag indicates whether or not the type to display was
    // changed as a result of the switch module.

    /// Virtual method for derived classes to implement additional behavior.
    virtual void OnSwitchCompletion(
        bool sucess, 	///< Flag: true if switch occured else false.
        bool newType	///< Flag: true if type to display changed else false.
    ) = 0;

private:
    friend class guiActor;

    // The implemenation of the switch module processor is really in
    // mduG facility, however the fwk facility cannot use mduG. So we
    // have created a dependency invertion here (fwk uses mduG_, but
    // it does not depend on it). This is done by configuring the
    // gfwSwithcModule processor with a static pointer to the mduG_
    // implementation. The pointer is set by GUI_MotifActor. As you
    // can see friendship is used so that only the GUI_MotifActor can
    // set the implementation.

    /// Sets the switch module implementation from mdu gui.
    static void SetImplementation(gfwSwitchModuleProcessor*);

    /// Pointer to the switch module implementation.
    static gfwSwitchModuleProcessor* implementation;

    // so that the mduG_SwitchModuleProcessor can call the virtuals on
    // the correct instance the instance is passed to the
    // implementation. This virtual should only be implemented by the
    // mduG_ implementation.

    /// Perform the switch module using the correct instance.
    virtual void SwitchModuleImpl(
        QString  moduleName,		///< Name of the module to switch into.
        gfwSwitchModuleProcessor* ptr	///< Instance pointer.
    );

};

#endif
