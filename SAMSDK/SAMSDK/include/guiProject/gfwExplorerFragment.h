/* -*- mode: c++ -*- */
#ifndef gfwExplorerFragment_h
#define gfwExplorerFragment_h

// Begin local includes
#include <QObject>
#include <QString>
#include <cowList.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <gfwExplorerFunctionData.h>
#include <gfwExplorerObjectInfo.h>
#include <gfwRepository.h>
#include <mdlModel.h>

// Forward declarations
class gfwExplorerFragment;
class gfwExplorerFragmentObserver;
class gfwExplorerFragmentVisitor;
class qryGContext;
class QIcon;
class gfwExplorerItem;
COWLIST_DECL(gfwExplorerItem*, gfwExplorerItemArray);

///////////////////////////////////////////////////////////////////////////////
// Explorer fragment options (extended in derived classes)

enum gfwExplorerFragmentOptions
{
    FRAGMENT_CREATE_EXPANDED = 0x0001
};

///////////////////////////////////////////////////////////////////////////////
typedef gfwExplorerFragmentObserver* gfwExplorerFragmentObserverP;
COWLIST_DECL(gfwExplorerFragmentObserverP, gfwExplorerFragmentObserverArray);

typedef gfwExplorerFragment* gfwExplorerFragmentP;
COWLIST_DECL(gfwExplorerFragmentP, gfwExplorerFragmentArray);


/// This class represents a node in the object model schema tree.
/// It is used to construct a branch in the GUI tree representation
/// of the object model.
class gfwExplorerFragment : public QObject
{
    Q_OBJECT

public slots:
    // Messages coming from the context menu
    void onForwardMenuUpdate();
    void onForwardMenuCommand();

protected:

    /// Creates the root fragment. This fragment is never shown in
    /// any explorer tree.
    gfwExplorerFragment();

    /// Creates a fragment.
    gfwExplorerFragment(
        const QString& text,                   ///< Text shown in the tree for this fragment.
        QIcon* icon,                           ///< Icon shown before text in the tree.
        const QString& attribute,              ///< Name of the associated attribute
                                                ///< in the object model scheme.
        uint options,                         ///< Explorer fragment options.
        const gfwListExplorerFunctionData& mgtFunctions,   ///< Management functions for the fragment.
        uint defaultAction,                   ///< Default management function for the fragment.
        QObject* functionsTarget,               ///< Target for management functions.
        uint availableModelTypes = mdl_MODEL_TYPES_ALL ///< Model types where this branch appears (see above)
    );
public:

    /// Notifies observers and deletes this object. After this function
    /// has been called this object will not exist anymore. This function
    /// should be called instead of deleting the object explicitly.
    void destroy();

    /// Returns the text that is displayed in the tree for this fragment.
    const QString& getText() const;

    /// Returns the icon shown before the text in the tree.
    QIcon* getIcon() const;

    /// Returns the name of the associated attribute in the object model schema.
    const QString& getAttributeName() const;

    // Support of the Visitor pattern.
    virtual void accept(gfwExplorerFragmentVisitor* visitor) = 0;

    /// Returns the fragment's management functions, which do not require
    /// a particular instance to operate on, such as "Create".
    virtual const gfwListExplorerFunctionData& getFragmentManagementFunctions() const;

    /// Returns the ID of the default management function associated with
    /// this fragment.
    uint getFragmentDefaultAction() const;

    /// Returns the ID of the fragment function bound to the hot key code.
    /*todo
    uint getFragmentHotKeyAction(FXHotKey code) const;
    */
    /// Returns true if nodes of this fragment should be created in expanded state.
    bool shouldCreateExpanded() const;

    /// Returns an array of child fragments.
    const gfwExplorerFragmentArray& getChildren() const;


    //  Methods for the management of the 'skeleton' types tree

    /// Adds a fragment to the schema tree.
    static void addChild(
        const QString& parentSchemaPath,       ///< Schema string for the parent.
                                                ///< For example: "mdb.models.parts"
        gfwExplorerFragment* fragment          ///< The fragment to add.
    );

    static gfwExplorerFragment* getRootFragment();

    // Methods for invoking management functions

    /// Switches to the context appropriate for editing the object
    /// identified by the path and invokes the given action.
    virtual void invokeAction(
        QObject* requester,            ///< The object that requested the action.
        uint action,                  ///< Action ID.
        const qryGContext& objectPath, ///< Path to the object that will be edited.
        const gfwExplorerFunctionData& func  ///< Detail about function invocation.
    );

    /// Switches to the context appropriate for editing the object
    /// identified by the path.
    virtual void switchContext(
        const qryGContext& objectPath  ///< Path to the object that will be edited.
    );

    // Adds a child fragment to this object.
    void addChild(
        gfwExplorerFragment* fragment
    );

    /// Adds the module to the list of modules capable of editing
    /// this fragment.
    void addModule(const QString& name);

    /// Adds the module as the primary module to the list of modules
    /// capable of editing this fragment. The primary module will have priority
    /// over others when switching context.
    void addModuleAsPrimary(const QString& name);

    /// Returns true if any modules have been designated as capable
    /// of editing this fragment.
    bool hasModule() const;

    // Returns the index of the primary module.
    int getPrimaryModuleIndex() const;

    // Management of the actual branches and nodes in the Explorer

    /// Adds the observer to this object.
    void addObserver(
        gfwExplorerFragmentObserver* observer        ///< Observer to add.
    );

    /// Removes the observer from this object.
    void removeObserver(
        gfwExplorerFragmentObserver* observer        ///< Observer to remove.
    );

    // Supplying child information

    /// Returns true if this fragment exists in the particular branch of the model tree.
    /// By default this function always returns true.
    virtual bool existsInBranch(
        const qryGContext& parentContext,              ///< Path to the parent.
        const cowListString& summaryData        ///< Summary data for the parent
    ) const;

    /// Returns true if the given path points to the currently displayed object.
    virtual bool isCurrentDisplayedObject(
        const qryGContext& path
    ) const;

    virtual void onItemSelected(const gfwExplorerItemArray& selectedItems) { return; }

protected:

    /// Protected destructor - use the destroy() function instead.
    ~gfwExplorerFragment();

    /// Notifies observers that they have to be refreshed.
    void notifyRefresh();

    /// Notifies observers that the primary module has changed.
    void notifyPrimaryModuleChanged();

    // Composes a tip using the fragment's default tip format.
    QString composeTipText(
        const QString& name,
        const cowListString& data
    ) const;

    // Composes a tip out of the format and summary data
    static QString composeTipText(
        const QString& format,
        const QString& name,
        const cowListString& data
    );

    // Extracts the action that corresponds to the given FOX hot key, by looking
    // at the accelerators given to the function labels.

    /* todo
    static uint getHotKeyAction(const gfwListExplorerFunctionData& funcs, FXHotKey code);
    */
private:

    // Returns true if this object can be edited in the current module.
    bool supportsCurrentModule() const;

    // Recursive method over a path of the type mdb.models.parts
    gfwExplorerFragment* getChildType(const QString& schemaPath);

    // Returns the name of the primary module that supports editing of the given object.
    QString getPrimaryModuleName() const;

    static void updatePendingFragments();
    static void addPendingFragment(const QString& path, gfwExplorerFragment* fragment);
    static void clearPendingFragments();

    /// The root fragment.

    static gfwExplorerFragment* s_root;

    /// Data members for the 'skeleton' types tree

protected:
    // A user-readable label that representing this object.
    QString m_text; // 8, 1; 16, 2

    // An icon that should be shown next to the label.
    QIcon* m_icon; // 24, 3

    // The db name of a node that represents a fragment in the explorer,
    // such as mdb, model, etc., but not the name of data object,
    // such as Model-1 ,etc.
    QString m_attributeName; // 32, 4; 40, 5

    // Format for the tip
    QString m_tipFormat; // 48, 6; 56, 7 

    // Fragment options;
    uint m_options; // 64, 16

    QObject* m_funcsTarget; // 72, 9

private:

    // Instances of this class form a tree of types:
    // the tree of HAS relationships that is the schema
    // for the Explorer
    gfwExplorerFragmentArray m_childTypesArray; // 80

    /// Data members for the actual fragments and nodes in the Explorer
    // each item is an instance of an attribute of
    // the type represented by this class;
    // usually it is a container
    gfwExplorerFragmentObserverArray m_observers; // 112, 28

    gfwListExplorerFunctionData m_typeFunctions; // 144

    uint m_typeDefaultAction; // 184, 46

    // A list of modules that support editing of this fragment. The first
    // module in the list is the primary module.
    cowListString m_modules; // 192

private:

    gfwExplorerFragment(const gfwExplorerFragment& source);
    void operator=(const gfwExplorerFragment& source);
    uint m_availableModelTypes; // 224, 56
};

#endif   // #ifdef gfwExplorerFragment_h