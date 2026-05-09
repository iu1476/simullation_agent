/* -*- mode: c++ -*- */
#ifndef gfwExplorerTree_h
#define gfwExplorerTree_h

// Begin local includes
#include <QTreeWidget>

#include <gfwExplorerItem.h>

// Forward declarations
class gfwExplorerFragment;
class QMenu;

/*
 *  This class is used for the construction of the tree that shows the contents 
 *  of a CAE file (MDB/ODB). This class provides the CAE modules with branch-construction services
 *  Each module is responsible to decide what exactly to put in the tree.
 */


class gfwExplorerTree : public QTreeWidget
{
    Q_OBJECT

public:
    /* slots
    int onMotion();
    int onKeyPress();
    int onKeyRelease();
    int onLeftBtnPress();
    int onLeftBtnRelease();
    int onDoubleClicked();
    int onRightBtnPress();
    int onRightBtnRelease();
    int onDeselected();
    int onSelected();
    int onPicked(FXObject*, FXSelector, void *);
    int onChanged(FXObject*, FXSelector, void *);
    int onCmdGetStringValue(FXObject*,FXSelector,void*);
    int onCmdGetSelection(FXObject*,FXSelector,void*);
    int onCmdExpandAll(FXObject*,FXSelector,void*);
    int onCmdContractAll(FXObject*,FXSelector,void*);
    int onCmdContextMenu(FXObject*,FXSelector,void*);
    int onUpdContextMenu(FXObject*,FXSelector,void*);
    int onCmdSwitchContext(FXObject*,FXSelector,void*);
    int onCmdSetSelectedAsMaster(FXObject*,FXSelector,void*);
    int onCmdResetMaster(FXObject*,FXSelector,void*);
    int onCmdSetMaster(FXObject*,FXSelector,void*);
    int onCmdUpMaster(FXObject*,FXSelector,void*);
    int onUpdUpMaster(FXObject*,FXSelector,void*);
    int onCmdNextMaster(FXObject*,FXSelector,void*);
    int onUpdNextMaster(FXObject*,FXSelector,void*);
    int onCmdPrevMaster(FXObject*,FXSelector,void*);
    int onUpdPrevMaster(FXObject*,FXSelector,void*);
    int onCmdMasterToDisplayedObject(FXObject*,FXSelector,void*);
    int onUpdMasterToDisplayedObject(FXObject*,FXSelector,void*);
    int onCmdGroupChildren(FXObject*,FXSelector,void*);
    int onUpdGroupChildren(FXObject*,FXSelector,void*);
    int onCmdShowEmptyContainers(FXObject*,FXSelector,void*);
    int onUpdShowEmptyContainers(FXObject*,FXSelector,void*);
    int onCmdEditInPlace(FXObject*,FXSelector,void*);
    int onUpdEditInPlace(FXObject*,FXSelector,void*);
    int onQueryTip(FXObject*,FXSelector,void*);
    int onExpanded(FXObject*,FXSelector,void*);

    int onCmdInPlaceEditor();
    int onChgInPlaceEditor();
    */
public:

    gfwExplorerTree(
        QWidget *parent,            ///< parent widget
        const QString &alias           ///< alias for this widget
    );

    ~gfwExplorerTree();

    /* todo
    // Return the item only when some part of it is actually clicked (and not white 
    // area to the sides).
    QTreeWidgetItem* getItemAt(int x,int y) const;

    // Move contents to the specified position and move the in-place editor
    // if present.
    void moveContents( int x, int y );
    */
    // ** New functionaliy **

    gfwExplorerItemArray getSelectedItems() const;

    // Add a fragment of the object model schema to this tree.
    void addFragment(
        gfwExplorerFragment *fragment,
        const qryGContext &parentContext = qryGContext()
        );

    // Creates the context menu widget for the current selection.
    void createContextMenu();

    // Pops up and modally runs the context menu at the given location.
    void popupContextMenu(int x, int y);
    /*todo
    // Assigns a widget that will contain all parents of the currently displayed
    // root items.
    void setParentsListBox( FXTreeListBox *listBox );
    */
    // Returns the maximum number of children in repositories before those
    // children are arranged in sub-groups.
    int getMaxChildren() const 
    {
        return m_maxChildren; 
    }

    // Returns true if this tree is showing containers with no items, false otherwise.
    bool showEmptyContainers() const 
    {
        return m_showEmptyContainers; 
    }

    /*todo

    // Shows a text field that allows locally modal in-place editing.
    // The target will receive SEL_COMMAND, SEL_CHANGED and SEL_VERIFY messages.
    // If the target responds with 1 to SEL_COMMAND, the editing will end.
    // Pressing mouse buttons anywhere in the tree area or the Enter key will commit the edit.
    // The Esc key will cancel the edit.
    void startInPlaceEdit(
        int x, int y,
        int minWidth,
        const QString &initialText,
        QFont *font,
        QObject *tgt,
        FXSelector msg );

    // Cancels the in-place editor.
    void cancelInPlaceEdit();
    */

public Q_SLOTS:
    void onItemExpanded(QTreeWidgetItem* item);

private:
    /*todo
    // Various helpers
    void setExpandedState(bool expanded );

    //Note: the string value is not a member of the tree, it is computed dynamically
    //therefore returning it by reference or pointer is not safe; on the other
    //hand returning it by value is not efficient. For those two reasons this 
    //get method requires the reference to be passed as argument
    void getStringValueSel(QString &strVal) const;
    
    // Currently the context menu will only show management functions if the selections 
    // are all done at the same level, inside the same branch (direct siblings). NULL if 
    // there are no selections or if the selections are from different branches.
    gfwExplorerFragment *getTypeOfBranchWithSelections( const gfwExplorerItemArray &items ) const; 
    gfwExplorerFragment *getFragmentForSelection( 
        uint &action, gfwListExplorerFunctionData &funcs, QHotKey code = -1 ) const;
    gfwExplorerFragment *getSelectedGroupsObjectType() const;
    
    void contextMenuAddGeneric(QMenu *contextMenu);
    void contextMenuAddSpecific(QMenu *contextMenu);
    QMenu* createNestedMenu(const gfwListExplorerFunctionData &funcs, gfwExplorerFragment *fragment);
    void clearContextMenu();
    */
    void updateParents();

    // Apply the various visibility filters that will show or hide items.
    void updateVisibility();
    /*
    
    int handleHotKey( FXHotKey code );

    QTreeWidgetItem *findCurrentDisplayedObject() const;

    void changeMasterItem( QTreeWidgetItem *master );
    QTreeWidgetItem *getNextMasterItem() const;
    QTreeWidgetItem *getPrevMasterItem() const;
    */
    /// Data members
    gfwExplorerItemArray m_selectedItems; // 448
    bool m_pressingSimpleLeftButton; // 480
    
    // some item was selected or unselected between a SEL_LEFTBUTTONPRESS and
    // a SEL_LEFTBUTTONRELEASE (which may include drag, etc)
    bool m_selectionChanged; // 481

    QObjectList m_menuPanes; // 488

    /* todo
    FXTreeListBox *m_parentsListBox;
    */
    int m_maxChildren; // 520, 130
    bool m_showEmptyContainers; // 524

    QString m_alias; // 528, 66; 536, 67

    /*todo
    FXTextField *m_inPlaceEditor; // 544, 68
    FXObject *m_inPlaceTarget;
    FXSelector m_inPlaceMsgId;
    
    int m_inPlaceMinWidth;
    QString m_inPlaceInitialText;

    FXTextField *m_inPlaceEditorWidget;
    */
};

#endif   // #ifdef gfwExplorerTree_h
