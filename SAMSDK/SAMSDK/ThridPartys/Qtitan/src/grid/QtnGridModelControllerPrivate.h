/****************************************************************************
**
** Qtitan    Library by Developer Machines (DataGrid component for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (https://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/

#ifndef QTN_MODELCONTROLLER_PRIVATE_H
#define QTN_MODELCONTROLLER_PRIVATE_H

#include <QApplication>
#include "QtnGridModelController.h"

//#define DEBUG_TREE_MODEL

#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
inline uint qHash(const QModelIndex& key, uint seed = 0) Q_DECL_NOTHROW
{
    return uint(key.row() ^ seed) + uint(key.column() ^ seed) + uint(key.internalId() ^ seed);
}

inline uint qHash(const QSize& size, uint seed = 0) Q_DECL_NOTHROW
{
    return (size.width() ^ seed) + (size.height() ^ seed);
}
#endif

inline uint qHash(const QVariant& key) Q_DECL_NOTHROW
{
    return uint(qHash(key.toString()));
}

QTITAN_BEGIN_NAMESPACE

inline uint qHash(const RecordMapKey &key, uint seed = 0) Q_DECL_NOTHROW
{
    return uint(qHash(key.value.toString()) + (key.column ^ seed));
}

inline uint qHash(const GridCell& cell) Q_DECL_NOTHROW
{
    return uint((cell.rowIndex() << 4) + cell.columnIndex());
}

inline bool operator==(const RecordMapKey& first, const RecordMapKey& second)
{
    return first.value == second.value && first.column == second.column;
}

inline bool operator==(const GridCell& first, const GridCell& second)
{
    return first.rowIndex() == second.rowIndex() && first.columnIndex() == second.columnIndex();
}

inline int qtn_findRowByValue(GridModelController* controller,
    int value,
    bool(*compare_func)(int rowIndex, int value, void* arg),
    void* arg)
{
    int rowIndex = -1;
    int hi = controller->getGridRowCount();
    int low = -1;
    while (hi - low > 1)
    {
        rowIndex = (low + hi) / 2;
        if (compare_func(rowIndex, value, arg))
            hi = rowIndex;
        else
            low = rowIndex;
    }
    return low;
}

class AutoOverrideCursor
{
public:
    AutoOverrideCursor(const QCursor& cursor, bool show)
        : m_show(show)
    {
        if (m_show)
            QApplication::setOverrideCursor(cursor);
    };
    virtual ~AutoOverrideCursor()
    {
        if (m_show)
            QApplication::restoreOverrideCursor();
    };
private:
    bool m_show;
};

class ModelControllerAutoUpdater
{
public:
    ModelControllerAutoUpdater(GridModelController* controller)
        : m_controller(controller)
    {
        m_controller->beginUpdate();
    }

    ~ModelControllerAutoUpdater()
    {
        m_controller->endUpdate();
    }
private:
    GridModelController* m_controller;
};

class GridViewInterface
{
public:
    virtual ~GridViewInterface() {}
    virtual void controllerChanging() = 0;
    virtual void controllerChanged(GridModelController::Changes changes) = 0;
    virtual void raiseQueryRelation(RelationEventArgs* args) = 0;
    virtual void raiseGroupExpanding(GridModelGroup* group, bool& allow) = 0;
    virtual void raiseGroupExpanded(GridModelGroup* group) = 0;
    virtual void raiseGroupCollapsing(GridModelGroup* group, bool& allow) = 0;
    virtual void raiseGroupCollapsed(GridModelGroup* group) = 0;
    virtual void raiseFilterActivated() = 0;
    virtual void raiseFilterDeactivated() = 0;
    virtual void raiseSelectionChanged(GridSelection* oldSelection, GridSelection* selection) = 0;
    virtual GridModelDataBinding* dataBindingByColumnIndex(int columnIndex) = 0;
    virtual int getFirstColumnIndex() const = 0;
    virtual QString getColumnCaption(int modelColumn) = 0;
    virtual QString getColumnTextFromValue(int modelColumn, const QVariant& value) = 0;
    virtual void modelAboutToBeUpdated(bool clearAll) = 0;
    virtual void modelUpdated() = 0;
    virtual void columnInserted(int modelColumn) = 0;
    virtual void columnRemoved(GridModelDataBinding* dataBinding) = 0;
    virtual void headerChanged(GridModelDataBinding* dataBinding, Qt::Orientation orientation, const QVariant& value) = 0;
    virtual int keepGroupLevelExpanded() const = 0;
    virtual bool isDestroying() = 0;
    virtual bool isTreeViewMode() const = 0;
    virtual bool showWaitCursor() const = 0;
};

class GridRecordsPinnedRowsRule
{
public:
    GridRecordsPinnedRowsRule(GridModelRecordsAbstract* records);
    virtual ~GridRecordsPinnedRowsRule();
    bool isTrue(const QModelIndex& index);
    int conditionCount() const;
    Qtitan::ItemPosition getPosition(const QModelIndex& index) const;
    void setPosition(const QModelIndex& index, Qtitan::ItemPosition);
    void rowsChanged();
    int beginRangeCount() const;
    int endRangeCount() const;
    QModelIndexList indexes() const;
    void clearAll();
private:
    void updatRowsHash();
    void updateRange();
    GridModelRecordsAbstract* m_records;
    QVector<GridPersistentRow*> m_rows;
    QHash<QModelIndex, bool> m_rowsHash;
    bool m_dirtyHash;
    int m_beginRangeCount;
    int m_endRangeCount;
    friend class GridModelRecordsAbstract;
};

struct SortProgress;
class GridModelRecordsAbstract
{
public:
    GridModelRecordsAbstract();
    virtual ~GridModelRecordsAbstract();
    void setModel(QAbstractItemModel* model, const QModelIndex& rootIndex);
    QAbstractItemModel* model() const;
    const QModelIndex& rootIndex() const;
    GridSortColumnRules* sortRules() const;
    void setFilters(GridFilter* filter, GridFilter* relationFilter, GridFilter* findFilter);
    int findItem(const QModelIndex& index, bool* exactly = Q_NULL) const;

    virtual void fillItems() = 0;
    virtual int itemCount() const = 0;
    virtual QModelIndex getModelIndex(int itemIndex, int column = 0) const = 0;
    virtual bool hasMoreSiblings(int itemIndex) const = 0;
    virtual int getItemIndex(const QModelIndex& index) const = 0;
    virtual bool expand(const QModelIndex& index) = 0;
    virtual bool collapse(const QModelIndex& index) = 0;
    virtual bool isExpanded(const QModelIndex& index) const = 0;
    virtual int depth(const QModelIndex& index) const = 0;
    virtual bool hasChildren(const QModelIndex& index) const = 0;
    void sort(SortProgress* progress);
    void updateRange();
    virtual qint64 compare(const int first, const int second) const;
    qint64 compareIndexies(const QModelIndex& first, const QModelIndex& second) const;
public:
    GridRecordsPinnedRowsRule* pinnedRowsRule() const;
    GridModelController* controller() const;
public:
    virtual void modelLayoutAboutToBeChanged() = 0;
    virtual void modelLayoutChanged() = 0;
    virtual void modelDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight) = 0;
    virtual void modelRowsInserted(const QModelIndex& parent, int start, int end) = 0;
    virtual void modelRowsRemoved(const QModelIndex& parent, int start, int end) = 0;
    virtual void modelRowsAboutToBeMoved(const QModelIndex& sourceParent, int sourceStart, int sourceEnd, const QModelIndex& destinationParent, int destinationRow) = 0;
    virtual void modelRowsMoved(const QModelIndex& parent, int start, int end, const QModelIndex& destination, int row) = 0;
    virtual void modelReset() = 0;

protected:
    virtual void sortRange(int left, int right, SortProgress* progress = Q_NULL) = 0;
    virtual void insertItems(const QModelIndex& parent, int start = -1, int end = - 1) = 0;
    virtual void removeItems(const QModelIndex& parent, int start = -1, int end = -1) = 0;
    virtual int findLastChild(int itemIndex) const = 0;
    bool validateIndex(const QModelIndex& index);
    void setRootIndex(const QModelIndex& index);
private:
    qint64 compareLevelIndexies(const QModelIndex& first, const QModelIndex& second) const;

    QAbstractItemModel* m_model;
    QModelIndex m_rootIndex;
    GridSortColumnRules* m_sortRules;
    GridRecordsPinnedRowsRule* m_pinnedRowsRule;
    GridFilter* m_filter;
    GridFilter* m_relationFilter;
    GridFilter* m_findFilter;
    friend class GridRecordsPinnedRowsRule;
};

class GridModelRecords : public GridModelRecordsAbstract
{
public:
    class Node
    {
    public:
        Node* parent;
        int row;
        bool expanded;
        QVector<Node*> children;
#ifdef DEBUG_TREE_MODEL
        QString name;
#endif
        Node() : parent(Q_NULL), row(-1), expanded(false) {}
        virtual ~Node() {
            parent = Q_NULL;
            for (QVector<Node*>::iterator it = children.begin(); it != children.end(); ++it)
                delete *it;
            children.clear();
        }

        void rowsInserted(int start, int end)
        {
            for (QVector<Node*>::iterator it = children.begin(); it != children.end(); ++it)
                if ((*it)->row >= start)
                    (*it)->row += (end - start) + 1;
        }

        void rowsRemoved(int start, int end)
        {
            QVector<Node*>::iterator it = children.begin();
            while (it != children.end())
            {
                Node* node = *it;
                if (node->row >= start && node->row <= end)
                {
                    delete node;
                    it = children.erase(it);
                    continue;
                }
                else if (node->row > end)
                {
                    node->row -= (end - start + 1);
                }
                ++it;
            }
        }

        void moveChild(int start, int end, Node* destination, int destinationRow)
        {
            if (destination == Q_NULL)
            {
                Q_ASSERT(false);
                return;
            }

            if (destination != this)
                destination->rowsInserted(destinationRow, destinationRow + (end - start));

            int count = 0;
            QVector<Node*>::iterator it = children.begin();
            while (it != children.end())
            {
                Node* node = *it;
                if (destination != this)
                {
                    if (node->row >= start && node->row <= end)
                    {
                        node->row = destinationRow + count;
                        ++count;

                        node->parent = destination;
                        destination->children.append(node);
                        it = children.erase(it);
                        continue;
                    }
                    else
                    {
                        if (node->row > end)
                            node->row -= (end - start + 1);
                    }
                }
                else
                {
                    if (node->row >= start && node->row <= end)
                    {
                        node->row = destinationRow + count;
                        if (destinationRow > end)
                            node->row -= (end - start + 1);
                        ++count;
                    }
                    else
                    {
                        if (destinationRow > end)
                        {
                            if (node->row > end && node->row < destinationRow)
                                node->row -= (end - start + 1);
                        }
                        else
                        {
                            if (node->row >= destinationRow && node->row < end)
                                node->row += (end - start + 1);
                        }
                    }
                }
                ++it;
            }
        }

        Node* getChild(int row)
        {
            for (QVector<Node*>::iterator it = children.begin(); it != children.end(); ++it)
                if ((*it)->row == row)
                    return *it;
            return Q_NULL;
        }

        Node* addChild(int row)
        {
            Node* ret = new Node();
            ret->parent = this;
            ret->row = row;
            children.append(ret);
            return ret;
        }

        bool isChild(Node* child) const
        {
            while (child != Q_NULL)
            {
                if (child->parent == this)
                    return true;
                child = child->parent;
            }
            return false;
        }
    };

    struct Item
    {
        Node* parentNode;
        int modelRow;
    };

    GridModelRecords();
    virtual ~GridModelRecords();
    void fillItems() override;
    int itemCount() const override;
    QModelIndex getModelIndex(int itemIndex, int column = 0) const override;
    int getItemIndex(const QModelIndex& index) const override;

    bool expand(const QModelIndex& index) override;
    bool collapse(const QModelIndex& index) override;
    bool isExpanded(const QModelIndex& index) const override;
    int depth(const QModelIndex& index) const override;
    bool hasChildren(const QModelIndex& index) const override;
public:
    void modelLayoutAboutToBeChanged() override;
    void modelLayoutChanged() override;
    void modelDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight) override;
    void modelRowsInserted(const QModelIndex& parent, int start, int end) override;
    void modelRowsRemoved(const QModelIndex& parent, int start, int end) override;

    void modelRowsAboutToBeMoved(const QModelIndex& sourceParent, int sourceStart, int sourceEnd, const QModelIndex& destinationParent, int destinationRow) override;
    void modelRowsMoved(const QModelIndex& parent, int start, int end, const QModelIndex& destination, int row) override;
    void modelReset() override;

    QModelIndex getModelIndexForItem(const Item* item, int column = 0) const;
protected:
    void saveNode(Node* node);
    void saveIndexes();
    void restoreIndexes();
    void insertItems(const QModelIndex& parent, int start = -1, int end = -1) override;
    void removeItems(const QModelIndex& parent, int start = -1, int end = -1) override;
    void changeItems(bool added, const QModelIndex& parent, int start, int end, bool modelChanged);
private:
    void clear();
    void addNodeItems(Node* node);
    void removeNodeItems(Node* node);
    bool expandNode(Node* node);
    bool collapseNode(Node* node);
    QModelIndex getModelIndex(const Node* node) const;
    Node* getNode(const QModelIndex& index) const;
    Node* m_rootNode;
protected:
    static qint64 compareItems(GridModelRecords* records, const Item& first, const Item& second);
    QVector<Item> m_items;
    QMap<Node*, QPersistentModelIndex> m_savedIndexes;
    friend class GridRecordsPinnedRowsRule;
};

class GridModelRecordsTree : public GridModelRecords
{
public:
    GridModelRecordsTree();
protected:
    void sortRange(int left, int right, SortProgress* progress = Q_NULL) override;
    int findLastChild(int itemIndex) const override;
    bool hasMoreSiblings(int itemIndex) const override;
private:
    int nextSiblingIndex(int itemIndex) const;
    qint64 compareSiblingItem(int index, int currentIndex, bool next) const;
};

class GridModelRecordsTable : public GridModelRecords
{
public:
    GridModelRecordsTable();
protected:
    void sortRange(int left, int right, SortProgress* progress = Q_NULL) override;
    int findLastChild(int itemIndex) const override;
    bool hasMoreSiblings(int itemIndex) const override;
};

qint64 qtn_variant_compare(const QVariant &v1, const QVariant& v2, bool caseSensitivity = false, bool localeAware = false);
void qtn_selection_range_compact(SelectionRanges& target);

QTITAN_END_NAMESPACE

Q_DECLARE_TYPEINFO(GridModelRecords::Item, Q_PRIMITIVE_TYPE);

#endif //QTN_MODELCONTROLLER_PRIVATE_H

