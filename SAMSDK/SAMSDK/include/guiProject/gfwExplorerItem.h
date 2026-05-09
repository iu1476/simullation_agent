/* -*- mode: c++ -*- */
#ifndef gfwExplorerItem_h
#define gfwExplorerItem_h

// Begin local includes
#include <SQTGAPI.h>
#include <gfwExplorerFragment.h>
#include <gfwExplorerFragmentObserver.h>

#include <QTreeWidget>

#include <qryGContext.h>
#include <cowList.h>
#include <cowListString.h>
#include <cowMap.h>


// Forward declarations
class gfwExplorerTree;
class gfwExplorerItem;
class gfwExplorerItemVisitor;

typedef gfwExplorerItem* gfwExplorerItemP;
COWLIST_DECL(gfwExplorerItemP, gfwExplorerItemArray);
COWMAP_ITER_DECL(int, gfwExplorerItemP, gfwExplorerIntMap2Item);


class SQTGAPI gfwExplorerItem : public QTreeWidgetItem, protected gfwExplorerFragmentObserver
{
public:
    /// Constructor.
    gfwExplorerItem(
        gfwExplorerTree* tree,
        gfwExplorerFragment* fragment,
        bool isGroup = false
    );

    /// Destructor.
    virtual ~gfwExplorerItem();

    // Returns the tooltip text for this item.
    QString getTipText() const;

    // Structure of Tree

    // Returns the whole database path for this item.
    qryGContext getDatabasePath() const;

    // Forces the parent database path for this item. If this method is called
    // with a non-empty context, it will never ask its parent for the path.
    void setParentDatabasePath(const qryGContext& context);

    // Returns this item's database name.
    QString getDBName() const;

    // The value to use as the argument of the action (may be different from getDBName)
    QString getActionArgument() const;

    // Invokes the default action associated with this item, typically
    // in response to user double clicking.
    void invokeDefaultAction();

    // Invokes an editing action.
    void invokeAction(uint action);

    // Returns the first child item in the object model.
    gfwExplorerItem* getExplorerFirst() const;

    // Returns the last child item in the object model.
    gfwExplorerItem* getExplorerLast() const;

    // Returns the next sibling item in the object model.
    gfwExplorerItem* getExplorerNext() const;

    // Returns the previous sibling item in the object model.
    gfwExplorerItem* getExplorerPrev() const;

    // Returns the parent of this item in the object model.
    gfwExplorerItem* getExplorerParent() const;

    // Returns the number of children.
    int getNumExplorerChildren() const;

    // Force creation of children of this tree.
    virtual void setAsTreeRoot() = 0;

    // TODO: move out of line!
    // Returns true if this item represents the current displayed object.
    virtual bool isCurrentDisplayedObject();

    // Show or hide this item depending on the current user preference.
    virtual void updateVisibility();

    // Register proxies for all container children. This function will be called
    // when children of this item become visible.
    void registerChildrenProxies();

    // Visitor pattern

    virtual void accept(gfwExplorerItemVisitor* visitor) = 0;

    // Overriden base class virtuals
    /*todo
    int getWidth(const FXTreeList* list) const;
    void setExpanded(bool expanded);
    void setHidden(bool hidden);
    */
    /////////////////////////////////////////////////////////////
    // Management functions for this item

    /// Returns the item's management functions.
    virtual gfwListExplorerFunctionData getManagementFunctions() = 0;

    /// Returns the ID of the default management function associated with this item.
    virtual uint getDefaultAction() = 0;

    /// Returns the ID of the management function function bound to the hot key code.
    
    /*
    virtual uint getHotKeyAction(FXHotKey code) = 0;
    */
    
    // Returns true if this item is a grouping node.
    bool isGroup() const;

    // Creates this item's resources.
    void create();

public:  // Intra-facility access only (not exported)

    virtual void propagateGroupNames();
    virtual void balanceTree();
    virtual void registerProxy();

    // TODO: Do we really need this ?
    bool hasFragment(gfwExplorerFragment* fragment) const;

    int getPrimaryModuleIndex() const;

protected:

    // Overriden base class virtual
    /* todo
    void draw(const FXTreeList* list, FXDC& dc, FXint x, FXint y, FXint w, FXint h) const;
    FXint hitItem(const FXTreeList* list, FXint x, FXint y) const;
    FXFont* getFont(const FXTreeList* list) const;
    */
    // Returns the associated type information for this item.
    gfwExplorerFragment* getExplorerFragment() const;

    // Implementation of gfwExplorerFragmentObserver
    void fragmentDeleted(gfwExplorerFragment* fragment);
    void childFragmentAdded(gfwExplorerFragment* parentFragment, gfwExplorerFragment* childFragment);
    void refreshRequired(gfwExplorerFragment* fragment);
    void primaryModuleChanged(gfwExplorerFragment* fragment);

private:
    gfwExplorerItem* getFirst() const;
    gfwExplorerItem* getLast() const;

private:

    gfwExplorerItem(const gfwExplorerItem& source);
    void operator=(const gfwExplorerItem& source);

protected:

    // ID in database for this node (It may be a container name or an object name)
    QString m_dbName; // 136, 17; 144, 18

    // Empty for containers. Usually (but not always) equal to m_dbName, for objects.
    QString m_actionArgument; // 152, 19; 160, 20

    // The tree that contains this node and all the other nodes
    gfwExplorerTree* m_tree; // 168, 21

    // Detail string that will be drawn next to label.
    QString m_detail; // 176, 22; 184, 23

    // Text for the tip.
    QString m_tipText; // 192, 24; 200, 25

    // font for this node, or NULL for default font
    // todo, FXFont* m_font; // 208, 26

    // Flag for an underline.
    bool m_underline; // 216

    // Context for the parent. This member is only set for root items.
    qryGContext m_parentContext; // 224, 28

private:

    // The type for this item.
    gfwExplorerFragment* m_fragment; // 264, 33

    // true if this item is a grouping node, false otherwise.
    bool m_isGroup; // 272
};

#endif   // #ifdef gfwExplorerItem_h