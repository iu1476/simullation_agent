/* -*- mode: c++ -*- */
#ifndef gfwSingletonItem_h
#define gfwSingletonItem_h

// Begin local includes
#include <SQTGAPI.h>
#include <gfwExplorerItem.h>
#include <gfwExplorerFragmentVisitor.h>

class gfwSingletonFragment;
class qryGProxy;

class SQTGAPI gfwSingletonItem : public gfwExplorerItem, private gfwExplorerFragmentVisitor
{
public:

    /// Constructor.
    gfwSingletonItem(
        gfwExplorerTree* tree,
        gfwSingletonFragment* fragment
    );

    virtual ~gfwSingletonItem();

public:
    void setupProxy();
    void createAllMembers();

    gfwSingletonFragment* getExplorerFragment() const;

public:

    // Pure virtual overrides
    void setAsTreeRoot();
    void accept(gfwExplorerItemVisitor* visitor);
    bool isCurrentDisplayedObject();

    gfwListExplorerFunctionData getManagementFunctions();
    uint getDefaultAction();

    /*
    FXuint getHotKeyAction(FXHotKey code);
    */
    // Show or hide this item depending on the current user preference.
    virtual void updateVisibility();

protected:

    // Implementation of gfwExplorerFragmentObserver
    void childFragmentAdded(gfwExplorerFragment* parentFragment, gfwExplorerFragment* childFragment);
    void fragmentDeleted(gfwExplorerFragment* fragment);
    void refreshRequired(gfwExplorerFragment* fragment);

    // Called when the proxy for the item fires.
    void refresh();

private:
    void addMember(gfwExplorerFragment* fragment);
    void applyInfo(const gfwSingletonInfo& info);

    // Visitor pattern is used to create member items.
    void visit(gfwContainerFragment* fragment);
    void visit(gfwSingletonFragment* fragment);

    static void singletonProxyCB(void* self, bool ok);

private:

    // An optional proxy for items that may change state.
    qryGProxy* m_proxy; // 296, 37
};

#endif