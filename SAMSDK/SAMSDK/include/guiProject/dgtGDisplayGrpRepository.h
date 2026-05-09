/* -*- mode: c++ -*- */
#ifndef dgtGDisplayGrpRepository_h
#define dgtGDisplayGrpRepository_h

// Includes

// Begin Local Includes
#include <gfwRepository.h>
#include <omuPrimType.h>

// Forward Declarations
class dgtGDisplayGrpClientsProxy;
class dgtGDisplayGrpManagerForm;
class dgtGOdbDisplayGrpManagerForm;
class dgtGDisplayGrpCopyForm;
class dgtGDisplayGrpRenameForm;
class dgtGSelectFromDispGrpForm;
class SAMGuiObjectManager;

/**
   This class groups management functions for the display group repository.
 */
class dgtGDisplayGrpRepository : public gfwRepository
{
    Q_OBJECT
        friend class dgtGSetDisplayedObjectCB;

public:
    enum {
        // New function IDs
        ID_PLOT_ONE = gfwRepository::ID_LAST_FUNC,
        ID_PLOT_MANY,
        ID_ADD,

        // Private function IDs
        ID_ODB_MANAGER_DB,
        ID_MDB_MANAGER_DB,
        ID_ODB_CREATE,
        ID_MDB_CREATE,
        ID_ODB_EDIT,
        ID_MDB_EDIT,
        ID_QUIK_REPLACE,
        ID_QUIK_REMOVE,
        ID_PROC_REPLACE,
        ID_PROC_REMOVE,
        ID_SEL,
        ID_QUIK_INVERT_DISPLAY,
        ID_PROC_INVERT_DISPLAY,
        ID_QUIK_UNDO,
        ID_PROC_UNDO,
        ID_QUIK_REDO,
        ID_PROC_REDO,

        ID_LAST_FUNC
    };

    enum 
    {
        ID_HANDLE_PLOT_ONE = gfwRepository::ID_LAST + 4,
        ID_HANDLE_PLOT_MANY,
        ID_HANDLE_QUIK_REMOVE,
        ID_HANDLE_QUIK_REPLACE,
        ID_HANDLE_QUIK_ALL,
        ID_HANDLE_ADD,
        ID_HANDLE_CREATE,
        ID_HANDLE_EDIT,
        ID_HANDLE_MANAGER_DB,
        ID_HANDLE_QUIK_INVERT_DISPLAY,
        ID_HANDLE_QUIK_UNDO,
        ID_HANDLE_QUIK_REDO,
        ID_LAST
    };
public slots:

    void onCmdToggle();
    void onCmdFunction();
    void onCmdHandlePlotOne(QObject*, uint, void*);
    void onCmdHandlePlotMany(QObject*, uint, void*);
    void onCmdHandleAdd(QObject*, uint, void*);
    int onCmdHandleCreate(QObject*, uint, void*);
    int onCmdHandleRemove(QObject*, uint, void*);
    int onCmdHandleReplace(QObject*, uint, void*);
    void onCmdHandleAll();
    int onCmdHandleInvertDisplay(QObject*, uint, void*);
    int onCmdHandleRedo(QObject*, uint, void*);
    int onCmdHandleUndo(QObject*, uint, void*);
    void onCmdHandleEdit(QObject*, uint, void*);
    void onCmdHandleManagerDb(QObject*, uint, void*);
    void onUpdFunction(QObject*, uint, void*);

public:
    /// Constructor.
    dgtGDisplayGrpRepository(SAMGuiObjectManager* owner);

    /// Destructor.
    ~dgtGDisplayGrpRepository();

    /// Returns the name of the container: displayGroups
    QString getContainerName() const;

    /// Returns the path to the container
    QString getContainerPath() const;

    /// Returns the copy constructor name.
    QString getCopyConstructor() const;

    /// Returns the default name for a display group.
    /// The number is increased starting from 1.
    QString getDefaultNewItemName() const;

    /// Checks whether there is any display group with the
    /// given name, and if so returns it. If nothing is found,
    /// an empty string is returned.
    QString findItem(const QString& name) const;

    /// Throws an exception if the name for the new item is incorrect.
    void verifyNewItemName(
        const QString& name,                   ///< New item name.
        const QString& sourceName = QString() ///< Renamed item (only for renaming)
    );

    /// Plots the display group
    bool plot(const QString& group);

    /// Checks whether a display group exists and if it does posts
    /// a warning dialog asking whether the group should be overwritten.
    /// When the user selects something in the dialog, tgt will receive
    /// the msg command with data pointer containing the YES|NO selection.
    //
    bool checkExisting(
        const QString& name,
        QWidget* parent,
        QObject* tgt,
        uint msg
    ) const;


protected:
    /// Returns the message that will be presented to the user
    /// before deleting items.
    QString getDeleteConfirmMsg(
        const QString& items           ///< Formatted string with item list.
    ) const;

    bool plot(const SAMSequenceString& seq, bool = false);
    void add(const SAMSequenceString& seq);

    /// Posts an error db and returns false if the arguments
    /// are not allowed for the given function.
    bool checkArguments(
        uint func,
        const SAMSequenceString& arg
    ) const;

    /// Returns the type of the object to display associated with the
    /// display group with the given name, or omuNONE if no display
    /// group with the given name exists. If the display group is accessible
    /// from multiple modules, then the current object type is returned.
    omuObjectToDisplayTypeEnm getDisplayGroupType(
        const QString& name,
        QString* existing
    ) const;


    // Sets the displayed object to the object compatible with
    // the given display groups.
    bool adjustDisplayedObject(
        const SAMSequenceString& groups,  // requested display groups
        uint function         // management function to activate after adjustment
    );

    dgtGDisplayGrpManagerForm* mdbManagerForm;   ///< Non-odb display group manager form.
    dgtGOdbDisplayGrpManagerForm* odbManagerForm;   ///< ODB display group manager form.
    dgtGDisplayGrpCopyForm* copyForm;         ///< Display group copy form.
    dgtGDisplayGrpRenameForm* renameForm;       ///< Display group rename form.
    dgtGSelectFromDispGrpForm* selDGForm;

    dgtGDisplayGrpClientsProxy* clientProxy; // 152, 19
};

#endif  // #ifdef dgtGDisplayGrpRepository_h