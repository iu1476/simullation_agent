/* -*- mode: c++ -*- */
#ifndef SAMKeyword_h
#define SAMKeyword_h


// Begin local includes
#include <SQTCAPI.h>
#include <QObject>

// Forward declarations
class SAMCommand;


/**
 *  This class is the abstract base class for all command keywords.
 */
class SQTCAPI SAMKeyword : public QObject
{
    Q_OBJECT

public:

    /// Destructor.
    ~SAMKeyword();

protected:

    /// Constructor.
    SAMKeyword(
        SAMCommand* command,            ///< Host command, or NULL to create a keyword not associated with a command.
        const QString& name,           ///< Keyword name.
        bool isRequired = false       ///< TRUE if the keyword is a required argument of the command.
    );


Q_SIGNALS:
    void onValueChanged(const QString& val);

public:

    /// Returns the command snippet of the keyword based on its current value.
    virtual QString getCommandSnippet();

    /// Returns the keyword name.
    const QString& getName() const { return keywordName; }

    /// Returns the keyword type name.
    virtual QString getTypeName() const = 0;

    /// Sets the keyword value to its default.
    ///< Ignore setting the value if the default is unspecified.
    virtual void setValueToDefault(bool ignoreUnspecified = false) = 0;

    /// Sets the keyword value to its previous value.
    virtual void setValueToPrevious() = 0;

    /// Sets the keyword's previous value to its current value.
    virtual void syncPreviousValue() = 0;

    /// Returns TRUE if the keyword value differs from its previous value.
    virtual bool isValueChanged() const = 0;

    /// Throws an exception if this keyword contains unacceptable data.
    virtual void verify() const;

    /// Activates the keyword; active keywords will be processed during
    /// command generation.
    void activate() { active = true; }

    /// Deactivates the keyword; inactive keywords will not be processed during
    /// command generation.
    void deactivate() { active = false; }

    /// Returns TRUE if the keyword is active.
    bool isActive() const { return active; }

    /// Returns TRUE if the keyword is a required argument of the host command;
    /// or returns FALSE if the keyword is optional.
    bool isRequired() const { return required; }

    /// Sets this object as a required keyword of the host command.
    void setRequired(bool val) { required = val; }

    /// Sets the keyword to be read only. Read-only keywords are not
    /// included in the command, but their values are updated by the
    /// query proxy.
    void setReadOnly() { readOnly = true; }

    /// Sets the keyword to be mutable.
    void setMutable() { readOnly = false; }

    /// Returns TRUE if the keyword corresponds to a read-only attribute.
    bool isReadOnly() const { return readOnly; }

    /// Returns the text string that represents the current keyword value.
    virtual QString getValueAsString() const = 0;

    /// Sets variable initialization commands needed by the keyword.
    void setSetupCommands(const QString& cmds) { setupCommands = cmds; }

    /// Returns the keyword's variable initilization commands (part of the generated command string).
    QString getSetupCommands() const { return setupCommands; }

public Q_SLOTS:
    // Message handler for activating the keyword.
    void onCmdActivate();

    // Message handler for deactivating the keyword.
    void onCmdDeactivate();

    virtual void onCmdValue(const QString& newVal);

public:
    // Release resources on finalization
    static void Finalize();
protected:

    // Verification functions invoking Python interpreter

    /// Throws an exception if the value does not evaluate to a floating point number.
    double verifyFloat(const QString& value) const;

    /// Throws an exception if the value does not evaluate to an integer.
    int verifyInt(const QString& value) const;

    /// Throws an exception if the value does not evaluate to an boolean.
    bool verifyBool(const QString& value) const;

    /// Throws an exception if the value does not evaluate to a valid string.
    QString verifyString(const QString& value) const;

    /// Returns an empty string that can be returned
    static QString& emptyString();

    // Data members

    QString keywordName;               ///< 32, 4; 40, 5; Keyword name. 
    bool   active;                    ///< TRUE if the keyword is active. // 48
    bool   required;                  ///< TRUE if the keyword is a required argument of the host command. // 49
    bool   readOnly;                  ///< TRUE if the keyword is read only. // 50
    QString setupCommands; // 56, 7; 64, 8
};


#endif  // #ifdef SAMKeyword_h