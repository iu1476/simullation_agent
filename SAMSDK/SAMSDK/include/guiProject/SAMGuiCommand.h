/* -*- mode: c++ -*- */
#ifndef SAMGuiCommand_h
#define SAMGuiCommand_h


// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <SAMCommand.h>



// Forward declarations

class SAMGuiMode;
class SAMForm;  // added for deprecated support
class sesGCurrentViewProxy;
class sesGSketchEditProxy;

// The "\" of "\%s" in the comments of this header file is used so that Doxygen
// can generate the documentation properly.  In C++ code only "%s" should be
// used.

//  A command is composed of an object, a method, and keyword arguments.  The object
//  typically consists of one or more name strings separated by periods.
//  Examples include "mdb," "session.graphicsOptions," and "mdb.models[\%s]."
//  For certain repositories this class will replace the "\%s" strings with
//  the current names in the object name given by the client code.  For
//  example, if the current model is "Model-1," "mdb.models[\%s]" will be
//  expanded to "mdb.models['Model-1']."  These repositories include "models,"
//  "parts," "odbs," and "viewports."  For "viewports" a special query will be
//  registered for the current viewport so that the command would receive a new
//  set of data whenever the user changes the current viewport.  It is also
//  possible that a command may have no object.  An example is
//  "LeafFromElementSets()."

/**
 *  This class is designed for the GUI commands processed by modes.
 */
class SQTIAPI SAMGuiCommand : public SAMCommand
{
    Q_OBJECT
public:

    /// Constructor.
    SAMGuiCommand(
        SAMGuiMode* mode,               ///< Host mode.
        const QString& method,         ///< Method.
        const QString& objectName = "",///< Object name.
        bool registerQuery = false    ///< true if a query should be registered so that the command's keyword values can be updated based on the kernel state.
    );

    /// Destructor.
    virtual ~SAMGuiCommand();

    /// Retrieves the command's mode.
    SAMGuiMode* getMode() const;

    // Retrieves the command's form.
    // This is deprecated support and should not be used for gui commands in procedures.
    SAMForm* getForm() const;

protected:

    /// Expands the object name by replacing all the "\%s"'s with the current
    /// names.
    virtual QString expandObjectName(
        const QString& objectName     ///< Object name set by the client code.
    );

private:

    sesGCurrentViewProxy* viewportProxy; // 96, 12
    sesGSketchEditProxy* sketchProxy; // 104, 13

    QString currentVpName;     // 112, 14; 120, 15 name of the current viewport (if part of the path)
    QString currentModelName; // 128, 16; 136, 17
    QString currentPartName; // 144, 18; 152, 19
    QString currentOdbName; // 160, 20; 168, 21
    QString currentSketchName; // 176, 22; 184, 23

    void onViewportChanged();
    static void ViewportProxyCB(void* data, bool ok);
};


#endif  // #ifdef afxI_AFXGuiCommand_h