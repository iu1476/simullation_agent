/* -*- mode: c++ -*- */
#ifndef gfwManagementFunctions_h
#define gfwManagementFunctions_h

// Begin Local Includes
#include <QHash>
#include <QWidget>

#include <SAMMode.h>


class SAMForm;
class SAMSequenceString;
class omuPrimitive;
class modGManagedForm;

// Implementation-private classes
class gfwRepoFuncInfo;
class gfwSwitchCallback;

/**
   This class represents a group of related functions.
 */

class gfwManagementFunctions : public QObject
{
    Q_OBJECT
public:
    friend class gfwSwitchCallback;

public:
    enum
    {
        ID_TOGGLE = 100,
        ID_FIRST = 60,

        ID_MANAGER_DB = ID_FIRST,
        ID_CREATE,
        ID_EDIT_NEW,
        ID_EDIT,
        ID_COPY,
        ID_RENAME,
        ID_DELETE,
        ID_SUPPRESS,
        ID_RESUME,
        ID_LAST_FUNC,

        // derived classes should insert function IDs here

        ID_MAX_FUNC = ID_FIRST + ID_TOGGLE - 1,
        ID_FIRST_TOGGLE,

        // here go the "toggle" versions of mgmt functions

        ID_MAX_TOGGLE = ID_FIRST_TOGGLE + ID_TOGGLE - 1,
        ID_LAST
    };

public slots:
    void onCmdFunction(); // use for connect
    void onCmdFunction(QObject* sender); // use for invoke
    void onCmdToggle();
    void onUpdFunction();

public:
    void setCmdFunctionMapping(QObject* sender, int id);

public:

    /// Constructor.
    gfwManagementFunctions();

    /// Destructor.
    ~gfwManagementFunctions();

protected:

    // These enumeration are necessary if we want to handle both
    // Mode installers and SAMModes. Because they are not related
    // with each other through inheritance, we need some identifiers
    // to distiguish between them. Both hierarchies have different
    // activation semantics.
    enum {
        TYPE_MODAL,     // Modal dialog.
        TYPE_SAMMODE,   // Mode derived from SAMMode invoked directly.
        TYPE_MMGMODE    // Mode invoked through mmgG_ModeInstaller.
    };

    /// Options for management functions.
    enum
    {
        LOCK_NONE = 0x00000000,
        LOCK_ITEM = 0x00000001,
        LOCK_REPOSITORY = 0x00000002,
        LOCK_MASK = 0x0000000F,

        ARG_NONE = 0x00000000,
        ARG_ONE = 0x00000010,
        ARG_MANY = 0x00000020,
        ARG_MASK = 0x000000F0
    };


    /// Procedure types.
    enum ProcedureTypeEnm 
    {

        NORMAL_PROCEDURE,
        CANVAS_PROCEDURE,
        VIEW_PROCEDURE,
        SUB_PROCEDURE,
        INTERRUPT_PROCEDURE,
        NESTED_PROCEDURE,
        CANVAS_VIEWPORT_PROCEDURE,
        JRSUB_PROCEDURE,
        JRNORMAL_PROCEDURE,
        PROCEDURE_TYPE_MASK = 0x0F,

        KERNEL = 0x10           ///< The procedure is handled by kernel.
    };


    // Management function setup. These functions are usually called
    // in the constructor of a derived class.

    /// Sets a management function that will be handled modally by target.
    /// Modal invocation means that handler of this function must
    /// not return, until the function completes.
    void registerImmediate(
        uint func,                    ///< Function ID.
        uint options,                 ///< Function options.
        QObject* target,               ///< Message target.
        const char* message                  ///< Message ID.
    );

    /// Registers a management function handled by an SAMForm object.
    void registerForm(
        uint func,                    ///< Function ID.
        uint options,                 ///< Function options.
        SAMForm* mode,                  ///< Mode handling the function.
        const char* message = "onCmdActivate"
    );

    /// Registers a management function handled by a mmgG_FormInstaller.
    void registerForm(
        uint func,                    ///< Function ID.
        uint options,                 ///< Function options.
        const QString& formName        ///< Form name.
    );

    /// Registers a management function handled by a procedure managed
    /// with mmgG_ModeInstaller. For a remote procedure, include KERNEL
    /// in the 'options' argument.
    void registerProcedure(
        uint func,                    ///< Function ID.
        uint options,                 ///< Function options.
        const QString& modeName,       ///< Procedure name.
        uint type                     ///< Procedure type.
    );


    /// Removes the management function. It will not be handled anymore.
    /// It is an error to remove a currently active function.
    void removeMode(
        uint func                     ///< Function ID.
    );


    // Management function status

    /// Checks whether the management function is active.
    bool isActive(
        uint func                     ///< Function ID.
    ) const;

    /// Checks whether the management function can be activated.
    virtual bool mayActivate(
        uint func,                    ///< Function ID.
        const SAMSequenceString& items  ///< Names of argument items.
    ) const;

    /// Returns an ID of an active function which is conflicting
    /// with the given function.
    virtual uint getConflictingFunction(
        uint func                     ///< Function ID.
    ) const;

    /// Activates the management function with the given arguments.
    void activate(
        uint func,                    ///< Function ID.
        const SAMSequenceString& items  ///< Names of argument items.
    );

    /// Deactivates the management function, and if successful activates
    /// another one.
    void switchFunction(
        uint func,                    ///< ID of the function to deactivate.
        uint newFunc,                 ///< ID of the function to activate
        const SAMSequenceString& items  ///< Names of argument items.
    );

    /// Tries to cancel the management function.
    void cancel(
        uint func                     ///< Function ID.
    );

    /// Returns current accessibility state of the repository.
    uint getCurrentLock() const;

    /// Checks whether the function is handled by this repository.
    bool isHandled(
        uint func                     ///< Function ID.
    ) const;

    /// Returns the locking options for the function.
    uint getLockingOptions(
        uint func                     ///< Function ID.
    ) const;

    /// Returns the argument options for the function.
    uint getArgumentOptions(
        uint func                     ///< Function ID.
    ) const;

    /// Returns the type for the function.
    uint getType(
        uint func                     ///< Function ID.
    ) const;

    /// Returns a string with arguments the function was invoked with.
    const SAMSequenceString& getArguments(
        uint func                     ///< Function ID.
    ) const;

    // Content operations

    /// Composes arguments that will be passed to the procedure.
    /// This method is called only for functions with type
    /// TYPE_MMGMODE.
    ///
    /// Defaults:
    ///    NULL             - for empty arg
    ///    omuPrimString   - for 1-element arg
    ///    omuPrimTuple    - for multiple-element arg
    virtual omuPrimitive* getModeArguments(
            uint func,                    ///< Function ID.
            const SAMSequenceString& arg    ///< Names of items.
        );


    /// Called after the form was installed.
    virtual void onFormInstalled(
            uint func,
            const SAMSequenceString& arg,
            modGManagedForm& form
        );

    /// Called after the form terminated.
    virtual void onFormTerminated(
        uint func,
        const SAMSequenceString& arg,
        modGManagedForm& form
    );

    /// Called before the form was created.
    virtual void onFormPreInstall(
        uint func,
        const SAMSequenceString& arg,
        modGManagedForm& form
    );

private:

    const gfwRepoFuncInfo* getFuncInfo(uint func) const;
    gfwRepoFuncInfo* getFuncInfo(uint func);
    gfwRepoFuncInfo* newFuncInfo(uint func);
    void      deleteFuncInfo(uint func);
    bool    isActive(const gfwRepoFuncInfo* info) const;

    static void onFormInstalledCB(void* info, modGManagedForm& form);
    static void onFormTerminatedCB(void* info, modGManagedForm& form);
    static void onFormPreInstallCB(void* info, modGManagedForm& form);

private:

    gfwRepoFuncInfo* finfo;

protected:
    QHash<QObject*, uint> fmap;
};


#endif  // #ifdef gfwManagementFunctions_h