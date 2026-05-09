/* -*- mode: c++ -*- */
#ifndef SAMCommand_h
#define SAMCommand_h


// Includes

// Begin local includes
#include <SQTCAPI.h>
#include <QObjectList>
#include <QString>


// Forward declarations

class SAMKeyword;
class SAMMode;


//  A command is
//  composed of an object, a method, and keyword arguments.  The object
//  typically consists of one or more name strings separated by periods.
//  Examples include "mdb," "session.graphicsOptions," and "mdb.models[%s]."
//  For certain repositories this class will replace the "%s" strings with
//  the current names in the object name given by the client code.  For
//  example, if the current model is "Model-1," "mdb.models[%s]" will be
//  expanded to "mdb.models['Model-1']."  These repositories include "models,"
//  "parts," "odbs," and "viewports."  It is also possible that a command may
//  have no object.  An example is "LeafFromElementSets()."

/**
 *  This class is the abstract base class for command classes that are processed by modes.
 */
class SQTCAPI SAMCommand : public QObject
{
    Q_OBJECT

public:

    /// Constructor.
    SAMCommand(
        SAMMode* mode,                  ///< Host mode.
        const QString& method,         ///< Method.
        const QString& objectName = "",///< Object name.
        bool registerQuery = false    ///< TRUE if a query should be registered when the command is used for the GUI.
    );

    /// Destructor.
    virtual ~SAMCommand();

public:

    /// Returns the command string based on the current values of the active
    /// keywords.
    virtual QString getCommandString();

    /// Returns the object name (which is not expanded and may include
    /// "\%s"'s).
    QString getObjectName() const { return inputObjectName; }

    /// Sets the object name.
     ///< Object name.
    void setObjectName(const QString& objectName);

    /// Returns the expanded object name that has all the "\%s"'s replaced by
    /// the current names.
    QString getExpandedObjectName();

    /// Returns the command's method.
    QString getMethod() const { return methodName; }

    /// Sets the command's method.
    ///< Method.
    void setMethod(const QString& method);

    /// Returns the number of keywords.
    int getNumKeywords() const { return keywords.size(); }

    /// Returns the keyword at the given index (returns 0 if the index is
    /// out-of-bounds).
    /// 
    ///< Keyword index (0-based).
    SAMKeyword* getKeyword(int index) const;

    /// Returns the keyword with the given name (returns 0 if none is found).

    ///< Keyword name.
    SAMKeyword* getKeyword(const QString& name) const;

    /// Sets the values of all keywords to their defaults.

    ///< Ignore setting the value if the default is unspecified.
    void setKeywordValuesToDefaults(bool ignoreUnspecified = false);

    /// Sets the values of all keywords to their previous values.
    void setKeywordValuesToPrevious();

    /// Synchronizes the current values and previous values of all keywords.
    void syncKeywordPreviousValues();

    /// Throws an exception if any of the keywords contain invalid data.
    virtual void verify() const;

    /// Activates the command; active commands will be processed during
    /// command generation.
    void activate();

    /// Deactivates the command; inactive commands will not be processed during
    /// command generation.
    void deactivate();

    /// Returns TRUE if the command is active.
    bool isActive() const { return active; }

    /// Returns TRUE if the command needs to register a query for kernel state.
    bool isQueryNeeded() const { return queryNeeded; }

    /// Returns TRUE if this command is going to be sent even if none
    /// of its keywords has been modified, otherwise returns FALSE.
    bool isRequired() const { return required; }

    /// Sets this command as required or optional; if TRUE the command will
    /// always be sent, if FALSE the command will be sent only if it
    /// has modified keywords or if it has no keywords.
    void setRequired(bool val) { required = val; }


    // Adds the given keyword to the keyword list of the command (called by
    // the keyword object).
    ///< Keyword.
    void i_addKeyword(SAMKeyword* keyword);

protected:

    // Expands the object name by replacing all the "\%s"'s with the current
    // names.

    ///< Object name set by the client code.
    virtual QString expandObjectName(const QString& objectName);

    // Data members
    SAMMode*    hostMode;            ///< Host mode. // 8, 1
    QString     inputObjectName;      ///< Object name set by the client code. // 16, 2; 24, 3
    QString     expandedObjectName;   ///< Expanded object names. // 32, 4; 40, 5
    QString     methodName;           ///< Method name. // 48, 6; 56, 7
    QObjectList keywords;             ///< Keyword list. // 64
    bool        active;               ///< TRUE if the command is active. // 88, 88
    bool        queryNeeded;          ///< TRUE if a query should be registered when the command is used by the GUI so that the keyword values can be updated based on the kernel state.
    bool        required;             ///< TRUE if this command should be sent even if none of its
                                       ///< keywords has been modified (default is FALSE).
};


#endif  // #ifdef afxC_SAMCommand_h