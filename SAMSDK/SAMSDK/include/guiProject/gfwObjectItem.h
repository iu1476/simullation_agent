/* -*- mode: c++ -*- */
#ifndef gfwObjectItem_h
#define gfwObjectItem_h

// Begin local includes
#include <gfwExplorerItem.h>
#include <gfwExplorerFragmentVisitor.h>

class gfwObjectItem : public gfwExplorerItem, private gfwExplorerFragmentVisitor
{
public:
    /// Constructor.
    gfwObjectItem(
        gfwExplorerTree* tree,
        gfwContainerFragment* fragment,
        const gfwExplorerObjectInfo& info
    );

    virtual ~gfwObjectItem();

public:

    // Pure virtual overrides
    void setAsTreeRoot();
    void accept(gfwExplorerItemVisitor* visitor);
    bool isCurrentDisplayedObject();

    gfwListExplorerFunctionData getManagementFunctions();
    uint getDefaultAction();
    /*
    uint getHotKeyAction( FXHotKey code );
    */
public:

    // Returns summary data associated with this item.
    cowListString getSummaryData() const;

    gfwContainerFragment* getExplorerFragment() const;

    void createAllMembers();
    void addMember(gfwExplorerFragment* fragment);

public: // facility-access, not exported

    void updateBranchVisibility();
    void propagateGroupNames();
    void applyInfo(const gfwExplorerObjectInfo& info);

private:

    // Visitor pattern is used to create member items.
    void visit(gfwContainerFragment* fragment);
    void visit(gfwSingletonFragment* fragment);

private:

    // Fragment for this object's container
    gfwExplorerFragment* m_fragment;

    // Data from the proxy's summary, if this item represents an actual object in a container
    cowListString m_summaryData;
};

#endif