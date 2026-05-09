/* -*- mode: c++ -*- */
#ifndef gfwContainerItem_h
#define gfwContainerItem_h

// Begin local includes
#include <gfwExplorerItem.h>

#include <qryGDictProxy.h>     // for qryGDeltaReason
#include <cowBtreeStringInt.h>

class qryGDictProxy;
class gfwObjectItem;
class gfwContainerFragment;

class SQTGAPI gfwContainerItem : public QObject, public gfwExplorerItem
{
    Q_OBJECT

public:
    /// Constructor.
    gfwContainerItem(
        gfwExplorerTree* tree,
        gfwContainerFragment* fragment
    );

    virtual ~gfwContainerItem();

    // Release class-wide resources
    static void finalize();


public:
    /*todo
    int onCmdToggleGrouping(FXObject*, FXSelector, void*);
    int onUpdToggleGrouping(FXObject*, FXSelector, void*);
    int onCmdEditInPlace(FXObject*, FXSelector, void*);
    int onUpdEditInPlace(FXObject*, FXSelector, void*);
    int onCmdFilterEditor(FXObject*, FXSelector, void*);
    */
public:

    // Returns true if this object is currently grouping its children.
    // Grouping means splitting children into subgroups in case
    // there is a large number of them.
    bool isGrouping() const;

    // Sets grouping of children.
    void setGrouping(bool value);

    // Returns the string used to filter children. An empty string
    // means that no filter is present.
    QString getFilter() const;

    // Sets the filter used to limit display of children. Passing an
    // empty string clears the filter.
    void setFilter(const QString& filter);

    // Returns the explorer fragment for this container.
    gfwContainerFragment* getExplorerFragment() const;

public:

    // Virtual overrides
    void setAsTreeRoot();
    void accept(gfwExplorerItemVisitor* visitor);
    void updateVisibility();

    gfwListExplorerFunctionData getManagementFunctions();
    uint getDefaultAction();

    /* todo
    uint getHotKeyAction(FXHotKey code);
    */

    void setupProxy(bool shouldRegister);
    void registerProxy();
    void unregisterProxy();

    void balanceTree();

protected:

    // Implementation of gfwExplorerFragmentObserver
    void fragmentDeleted(gfwExplorerFragment* fragment);
    void childFragmentAdded(gfwExplorerFragment* parentFragment, gfwExplorerFragment* childFragment);
    void refreshRequired(gfwExplorerFragment* fragment);

private:

    // Callbacks

    static void proxyCB(void* self, bool ok);
    static void deltaProxyCB(qryGDeltaReason reason, void* self, const cowListInt idx);

    // Utilities

    void childrenRemoved(const cowListInt& idx);
    void childrenInserted(const cowListInt& idx);
    void childrenModified(const cowListInt& idx);
    void childRenamed(int oldIndex, int newIndex);
    void resetChildren();

    void addChildren();
    void removeChildren();
    cowBtreeStringInt getSelectedChildrenNames() const;
    void selectChildren(const cowBtreeStringInt& names);

    gfwObjectItem* createItem(const gfwExplorerObjectInfo& info);
    void updateNumItemsInLabel();
    void addItemMembers(gfwExplorerItem* item);

    void addExplorerItem(gfwExplorerItem* where, gfwExplorerItem* item, bool notify = false);
    void removeExplorerItem(gfwExplorerItem* item, bool notify = false);
    void moveExplorerItemBefore(gfwExplorerItem* where, gfwExplorerItem* item);
    void moveExplorerItemAfter(gfwExplorerItem* where, gfwExplorerItem* item);

    void groupChildren();
    void ungroupChildren();

    void refresh();

    bool matchFilter(const QString& label) const;

private:

    // The proxy for the container.
    qryGDictProxy* m_proxy; // 280, 35

    // flag indicating item's proxy has been registered
    bool m_registered; // 288

    // true if this item is grouping its children.
    bool m_groupChildren; // 289

    // The number of objects in this container
    int m_numItems; // 292, 73

    // The number of visible (not hidden) objects in this container
    int m_numVisibleItems; // 296, 74

    // Stores the child filter string.
    QString m_filter; // 304, 38; 312, 39

    // the default icon for folders
    // todo, static QIcon* s_folderIcon;
    // todo, static void createIcons();
};

#endif