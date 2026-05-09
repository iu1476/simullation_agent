/* -*- mode: c++ -*- */
#ifndef SAMProcedureToolsetGui_h
#define SAMProcedureToolsetGui_h

// Begin Local Includes
#include <SQTIAPI.h>
#include <SAMGuiObjectManager.h>
#include <SAMToolsetGui.h>

// Forward declarations

class QMenubar;
class QToolbar;
class SAMModuleToolbox;

// Class definition

/**
 *  This is the base class for toolset GUIs used in procedure steps (e.g. the
 *  Sketch toolset) and provides an interface for managing the toolset's GUI
 *  items. In conjuction with the SAMProcedureToolsetGuiData class,
 *  it provides a mechanism to overlay menubar, toolbar, and toolbox GUI items
 *  while the step executes.
 */

class SQTIAPI SAMProcedureToolsetGui : public SAMToolsetGui
{
    Q_OBJECT
public:

    /// Destructor.
    virtual ~SAMProcedureToolsetGui();

protected:

    /// Deserialization
    SAMProcedureToolsetGui();

    /// Constructor.
    SAMProcedureToolsetGui(
        const QString& toolsetName	///< Toolset name passed in from derived toolsets.
    );

public:


    /// Swaps in the toolset's GUI items.
    virtual void swapInToolsetItems();

    /// Swaps out the toolset's GUI items.
    virtual void swapOutToolsetItems();

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    SAMProcedureToolsetGui(
        const SAMProcedureToolsetGui& source	///< Object to be copied.  
    );

    /// Undefined assignment operator (this class does not have copy semantics).
    SAMProcedureToolsetGui& operator=(
        const SAMProcedureToolsetGui& source   	///< Source object for assignment values.  
        );

};
#endif  // #ifdef SAMProcedureToolsetGui_h