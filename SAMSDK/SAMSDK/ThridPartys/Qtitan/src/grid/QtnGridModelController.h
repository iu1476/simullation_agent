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

#ifndef QTN_MODELCONTROLLER_H
#define QTN_MODELCONTROLLER_H

#include <QSet>
#include <QAbstractItemModel>
#if 0
#include <QItemSelectionModel>
#endif
#include "QtitanDef.h"
#ifndef QTN_NOUSE_XML_MODULE
#include "QtnXML.h"
#endif

QTITAN_BEGIN_NAMESPACE

class GridModelController;
class GridViewInterface;
class GridRow;
class GridCell;
class GridPersistentRow;
class GridSummary;
class GridSelection;
class GridModelDataBinding;
class RelationEventArgs;
class GridFilter;
class GridModelRecordsAbstract;

struct GridSortColumnRule
{
    Qtitan::SortOrder order;
    bool caseSensitivity;
    bool localeAware;
    GridModelDataBinding* dataBinding;
};

class QTITAN_EXPORT GridSortColumnRules
{
public:
    GridSortColumnRules();
    void clear();
    void clearSorting();
    void clearGrouping();
    void setSortRule(GridModelDataBinding* dataBinding, int index, Qtitan::SortOrder order, bool caseSensitivity = false, bool localeAware = false);
    void setGroupRule(GridModelDataBinding* dataBinding, int index, Qtitan::SortOrder order, bool caseSensitivity = false, bool localeAware = false);
    int count() const;
    const GridSortColumnRule& rule(int index) const;
    int groupRulesCount() const;
    const GridSortColumnRule* groupRule(int index) const;
    const GridSortColumnRule* groupRuleByColumn(GridModelDataBinding* dataBinding) const;
    int sortRulesCount() const;
    const GridSortColumnRule* sortRule(int index) const;
    const GridSortColumnRule* sortRuleByColumn(GridModelDataBinding* dataBinding) const;
protected:
private:
    QList<GridSortColumnRule> m_sortRulesList;
    QList<GridSortColumnRule> m_groupRulesList;
};

struct GridModelGroup
{
    GridModelDataBinding* dataBinding;
    int depth;
    int rowIndex;
    int index;       // Index of group structure in the controller group list.
    int parentIndex; // Index of parent group structure in the controller group list.
    bool last;
    int firstRecord;
    int lastRecord;
    bool expanded;
    // The base value of which the group was generated.
    QVariant _groupValue;
    template <typename T>
    static GridModelGroup* findGroup(GridModelController* controller,
        T value,
        bool (*compare_func)(GridModelGroup* group, const T& value),
        int& groupIndex);
};
#if 0 //Cant use it while _groupValue is QVariant
Q_DECLARE_TYPEINFO(GridModelGroup, Q_PRIMITIVE_TYPE);
#endif

struct RecordMapKey
{
    RecordMapKey() : column(-1) {}
    RecordMapKey(const QVariant& v, int c)
    {
        value = v;
        column = c;
    };
    QVariant value;
    int column;
};

typedef QHash<RecordMapKey, bool> GroupingSavedState;

class QTITAN_EXPORT GridPersistentRow
{
public:
    GridPersistentRow(GridModelController* controller, const QModelIndex& index = QModelIndex());
    GridPersistentRow(const GridPersistentRow& index);
    GridPersistentRow(const GridRow& row);
    virtual ~GridPersistentRow();
    GridModelController* controller() const;
    void clear();
    bool isValid() const;
    void set(const GridRow& row);
    bool equal(const GridRow& row) const;
    void setColumnIndex(int index);
    int columnIndex() const;
    int groupModelColumn() const;
    QModelIndex modelIndex() const;
    GridRow row() const;
    int rowIndex() const;
    int record() const;
    GridPersistentRow& operator=(const GridPersistentRow& index);
    bool hasValues() const;
    bool hasValue(int key) const;
    const QVariant& getValue(int key) const;
    void setValue(int key, const QVariant& value);
protected:
    void setModelIndex(const QModelIndex& index);
private:
    GridModelController* m_controller;
    int m_columnIndex;
    QModelIndex m_modelIndex;
    int m_rowIndex;
    int m_groupColumn;
    QHash<int, QVariant> m_values;
    friend class GridModelController;
};

class QTITAN_EXPORT GridSummary : public QObject
{
public:
    enum SummaryType
    {
        None = 0,
        Sum = 0x0001,
        Min = 0x0002,
        Max = 0x0004,
        Count = 0x0008,
        Avg = 0x0010
    };
    Q_DECLARE_FLAGS(SummaryTypes, SummaryType)

        struct SummaryValue
    {
        GridSummary::SummaryType type;
        Qt::ItemDataRole role;
        int count;
        QVariant value;
        SummaryValue() : type(GridSummary::None), role(Qt::DisplayRole), count(0) {}
    };

    GridSummary(GridModelController* controller);
    GridModelController* controller() const;
    void setFooterSetting(GridModelDataBinding* dataBinding, Qt::ItemDataRole role, SummaryType type);
    void setDefaultGroupSetting(GridModelDataBinding* dataBinding, Qt::ItemDataRole role, SummaryType type);
    void setGroupSetting(GridModelDataBinding* groupDataBinding, GridModelDataBinding* dataBinding, Qt::ItemDataRole role, SummaryType type);
    int footerSettingsCount() const;
    int defaultGroupSettingsCount() const;
    int groupSettingsCount(GridModelDataBinding* groupDataBinding) const;
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter);
    bool loadFromXML(IXmlStreamReader* xmlreader);
#endif
    const SummaryValue& getFooterSummaryValue(GridModelDataBinding* dataBinding) const;
    const SummaryValue& getGroupSummaryValue(GridModelGroup* group, GridModelDataBinding* dataBinding) const;
protected:
    class Setting
    {
    public:
        Setting(GridModelDataBinding* dataBinding, Qt::ItemDataRole role, GridSummary::SummaryType type)
            : m_dataBinding(dataBinding), m_role(role), m_type(type) {}
        GridModelDataBinding* dataBinding() const { return m_dataBinding; }
        Qt::ItemDataRole role() const { return m_role; }
        GridSummary::SummaryType type() const { return m_type; }
    private:
        GridModelDataBinding* m_dataBinding;
        Qt::ItemDataRole m_role;
        GridSummary::SummaryType m_type;
    };

    class GroupSetting : public Setting
    {
    public:
        GroupSetting(GridModelDataBinding* groupDataBinding,
            GridModelDataBinding* dataBinding,
            Qt::ItemDataRole role,
            GridSummary::SummaryType type)
            : Setting(dataBinding, role, type), m_groupDataBinding(groupDataBinding) {}
        GridModelDataBinding* groupDataBinding() const { return m_groupDataBinding; }
    private:
        GridModelDataBinding* m_groupDataBinding;
    };

    const Setting& footerSetting(int index) const;
    bool footerSettingsExists(GridModelDataBinding* dataBinding) const;
    const GroupSetting& defaultGroupSetting(int index) const;
    const GroupSetting& groupSetting(GridModelDataBinding* groupDataBinding, int index) const;
    void getGroupSummarySettings(GridModelDataBinding* groupDataBinding, QVector<const GroupSetting *>& settings) const;
    bool groupSettingsExists(GridModelDataBinding* dataBinding) const;
    void clearForDataBinding(GridModelDataBinding* dataBinding);
    void clear();
    bool isChanged() const;
private:
    void calculate();
    void markChanged(int modelColumn = -1);
    bool do_calculate_summary(GridModelDataBinding* groupDataBinding, void* progressContext);
    GridModelController* m_controller;
    QHash<GridModelDataBinding *, Setting> m_footerSummaryMap;
    QHash<GridModelDataBinding *, QHash<GridModelDataBinding *, GroupSetting> > m_groupSummaryMap;
    QVector<SummaryValue> m_footerResults;
    QVector<SummaryValue> m_groupResults;
    bool m_changed;
    friend class GridModelController;
    friend struct SummaryProgress;
    friend class GridCardSummaryLayoutEngine;
    friend class GridTableFooterSummaryCellGraphic;
    friend class GridTableGroupSummaryCellPrimitive;
};

typedef QHash<Qt::ItemDataRole, QVariant> DefaultValueMap;

class QTITAN_EXPORT GridModelDataBinding: public QObject
{
    Q_OBJECT
public:
    enum RelationMode
    {
        NoRelation = 0,
        Relation = 1,
        MasterDetailsRelation = 2
    };
public:
    explicit GridModelDataBinding(GridModelController* modelController, int column);
    virtual ~GridModelDataBinding();
    int column() const;
    void setColumn(int column);
    QString columnName() const;
    Qt::ItemDataRole displayRole() const;
    void setDisplayRole(Qt::ItemDataRole role = Qt::DisplayRole);
    Qt::ItemDataRole editRole() const;
    void setEditRole(Qt::ItemDataRole role = Qt::EditRole);
    Qt::ItemDataRole sortRole() const;
    void setSortRole(Qt::ItemDataRole role = Qt::DisplayRole);
    Qt::ItemDataRole summaryRole() const;
    void setSummaryRole(Qt::ItemDataRole role = Qt::DisplayRole);
    GridSummary::SummaryTypes supportedSummaryTypes() const;
    void setSupportedSummaryTypes(GridSummary::SummaryTypes types);
    RelationMode relationMode() const;
    void setRelationMode(RelationMode mode);
    QAbstractItemModel* relationModel();
    void setRelationModel(QAbstractItemModel* model, QModelIndex parentIndex = QModelIndex());
    const QModelIndex& relationParentIndex() const;
    void setForeignKey(int foreignColumn, Qt::ItemDataRole foreignRole = Qt::DisplayRole, Qt::ItemDataRole masterRole = Qt::EditRole);
    void setForeignKey(const QString& foreignColumnName, Qt::ItemDataRole foreignRole = Qt::DisplayRole, Qt::ItemDataRole masterRole = Qt::EditRole);
    int foreignKeyColumn() const;
    QString foreignKeyColumnName() const;
    Qt::ItemDataRole foreignKeyRole() const;
    Qt::ItemDataRole foreignKeyMasterRole() const;
    void setRoleMapping(Qt::ItemDataRole masterRole, const QString& foreignColumnName, Qt::ItemDataRole foreignRole = Qt::DisplayRole);
    void setRoleMapping(Qt::ItemDataRole masterRole, int foreignColumn, Qt::ItemDataRole foreignRole = Qt::DisplayRole);
    int getColumnMapping(Qt::ItemDataRole masterRole) const;
    QString getColumnNameMapping(Qt::ItemDataRole masterRole) const;
    Qt::ItemDataRole getRoleMapping(Qt::ItemDataRole masterRole) const;
    bool isAutoValue() const;
    void setAutoValue(bool autoValue);
    const DefaultValueMap& defaultValues() const;
    QVariant defaultValue(Qt::ItemDataRole role) const;
    void setDefaultValue(const QVariant& value, Qt::ItemDataRole role);
    void removeDefaultValue(Qt::ItemDataRole role);
    void removeDefaultValues();
public:
    GridModelController* controller() const;
    bool getValue(const GridRow& row, Qt::ItemDataRole role, QVariant& retval) const;
    bool setValue(const GridRow& row, Qt::ItemDataRole role, const QVariant& value);
    bool getValue(const QModelIndex& index, Qt::ItemDataRole role, QVariant& retval) const;
    bool setValue(const QModelIndex& index, Qt::ItemDataRole role, const QVariant& value);
    Qt::ItemFlags getFlags(const GridRow& row) const;
    QModelIndex findRelationModelIndex(const QVariant& foreignKey, Qt::ItemDataRole masterRole, Qt::ItemDataRole& foreignRole) const;
private:
    int columnByColumnName(const QString& columnName) const;
    bool isRelationModelColumnRoleSupported(Qt::ItemDataRole role) const;
    QModelIndex getRelationModelIndex(const QModelIndex& masterIndex, Qt::ItemDataRole masterRole, Qt::ItemDataRole& foreignRole) const;
    GridModelController* m_modelController;
    int m_column;
    Qt::ItemDataRole m_displayRole;
    Qt::ItemDataRole m_editRole;
    Qt::ItemDataRole m_sortRole;
    Qt::ItemDataRole m_summaryRole;
    GridSummary::SummaryTypes m_supportedSummaryTypes;
    RelationMode m_relationMode;
    QAbstractItemModel* m_relationModel;
    QModelIndex m_relationParentIndex;
    int m_foreignKeyColumn;
    Qt::ItemDataRole m_foreignKeyMasterRole;
    Qt::ItemDataRole m_foreignKeyRole;
    struct IndexColumn
    {
        IndexColumn()
            : role(Qt::UserRole)
        {
        }
        IndexColumn(int c, Qt::ItemDataRole r)
            : column(c), role(r)
        {
        }
        int column;
        Qt::ItemDataRole role;
    };
    typedef QHash<Qt::ItemDataRole, IndexColumn> ForeignColumnRoleMap;
    ForeignColumnRoleMap m_foreignColumnRoleMap;
    bool m_autoValue;
    DefaultValueMap m_defValues;
};

class QTITAN_EXPORT RelationEventArgs: public BaseEventArgs
{
public:
    RelationEventArgs(GridModelController* controller, GridModelDataBinding* binding);
    GridModelDataBinding* dataBinding() const;
    GridModelController* controller() const;
    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model);
private:
    GridModelController* m_controller;
    GridModelDataBinding* m_dataBinding;
    QAbstractItemModel* m_model;
};

class QTITAN_EXPORT GridCell
{
public:
    GridCell();
    GridCell(const GridRow& gridRow, int columnIndex);
    GridCell(GridModelController* controller, int rowIndex, int columnIndex);
    GridRow row() const;
    int rowIndex() const;
    int columnIndex() const;
    QModelIndex modelIndex() const;
private:
    GridModelController* m_controller;
    int m_rowIndex;
    int m_columnIndex;
};


class QTITAN_EXPORT GridRow
{
public:
    enum Type
    {
        DataRow,
        GroupRow
    };
public:
    friend class GridPersistentRow;
    friend class GridModelController;
    GridRow();
    GridRow::Type type() const;
    int depth() const;
    int rowIndex() const;
    QModelIndex modelIndex(int column = 0) const;
    GridRow parentGroupRow() const;
    GridRow groupRow() const;
    GridModelGroup* modelGroup() const;
    bool last() const;
    bool isGroupExpanded() const;
    bool setGroupExpanded(bool expanded);
    int groupColumn() const;
    bool isPinned() const;
    void setPinned(bool pinned);
    void setPinnedPosition(Qtitan::ItemPosition position);
    Qtitan::ItemPosition pinnedPosition() const;
    GridCell cell(int index) const;
    QVariant groupValue() const;
    GridModelController* controller() const;
    bool isValid() const;
    static const GridRow& empty();
    void reset();
protected:
    void initialize(GridModelController* controller, GridRow::Type type, GridModelGroup* group, int rowIndex);
    int record() const;
private:
    static bool compareByRecord(int rowIndex, int value, void* arg);
    GridModelController* m_controller;
    GridRow::Type m_type;
    int m_rowIndex;
    QModelIndex m_index;
    GridModelGroup* m_group;
};

class QTITAN_EXPORT GridCellSelectionRange
{
public:
    GridCellSelectionRange(GridModelController* controller, const GridCell& topLeft, const GridCell& bottomRight);
    GridCell topLeft() const;
    GridCell bottomRight() const;
    bool contains(const GridCell& cell) const;
    bool contains(const GridRow& row) const;
    bool contains(const GridCellSelectionRange& range) const;
    bool isValid() const;
    bool intersects(const GridCellSelectionRange& range) const;
    GridCellSelectionRange intersected(const GridCellSelectionRange& range) const;
    GridCellSelectionRange unite(const GridCellSelectionRange& range) const;
    inline int top() const { return topLeft().rowIndex(); }
    inline int left() const { return topLeft().columnIndex(); }
    inline int bottom() const { return bottomRight().rowIndex(); }
    inline int right() const { return bottomRight().columnIndex(); }
    inline int width() const { return bottomRight().columnIndex() - topLeft().columnIndex() + 1; }
    inline int height() const { return bottomRight().rowIndex() - topLeft().rowIndex() + 1; }
private:
    GridModelController* m_controller;
    GridPersistentRow m_persistTopLeft;
    GridPersistentRow m_persistBottomRight;
};

   
typedef QList<GridCellSelectionRange> SelectionRanges;

class QTITAN_EXPORT GridSelection
{
public:
    void toFirst();
    void reset();
    bool next();
    bool end();
    GridRow row() const;
    const GridCell& cell() const;
    const SelectionRanges& ranges() const;
    QModelIndexList selectedIndexes();
    QModelIndexList selectedRowIndexes();
    bool isEmpty() const;
protected:
    GridSelection(GridModelController* controller);
    friend class GridModelController;
private:
    void clear();
    GridModelController* m_controller;
    SelectionRanges m_ranges;
    QList<GridCell>::iterator m_current;
    QList<GridCell> m_select;
    bool m_dirty;
};

#define GridSelectionIterator GridSelection


class QTITAN_EXPORT GridModelController: public QObject
{
    Q_OBJECT
public:
    enum ChangeFlag
    {
        ControllerNoChanges = 0x0000,
        ControllerSortingChanged = 0x0001,
        ControllerGroupingChanged = 0x0002,
        ControllerRowsChanged = 0x0004,
        ControllerDataChanged = 0x0008,
        ControllerLayoutChanged = 0x0010,
        ControllerSelectionChanged = 0x0040,
        ControllerModelRowsChanged = 0x0080
    };
    Q_DECLARE_FLAGS(Changes, ChangeFlag)

    typedef QVector<GridModelGroup> ModelGroupList;
    GridModelController(GridViewInterface* viewInterface);
    virtual ~GridModelController();
    void setModel(QAbstractItemModel* model, QModelIndex parent = QModelIndex());
    QAbstractItemModel* model() const;
    const QModelIndex& parentIndex() const;
#if 0
    void setSelectionModel(QItemSelectionModel* selectionModel);
    QItemSelectionModel* selectionModel() const;
#endif
    GridModelDataBinding* getDataBinding(int modelColumn) const;
    void setSortOrder(GridModelDataBinding* dataBinding, int sortIndex, Qtitan::SortOrder order, bool caseSensitivity = false, bool localeAware = false);
    Qtitan::SortOrder getSortOrder(GridModelDataBinding* dataBinding) const;
    void setGroupOrder(GridModelDataBinding* dataBinding, int groupIndex, Qtitan::SortOrder order, bool caseSensitivity = false, bool localeAware = false);
    Qtitan::SortOrder getGroupOrder(GridModelDataBinding* dataBinding) const;
    void clearSorting();
    void clearGrouping();
    bool hasGrouping() const;
    int groupingDepth() const;
    int getModelColumnCount() const;
    int getGridRowCount() const;
    GridRow getGridRow(int index);
    GridRow getGridRowByModelIndex(const QModelIndex& index);

    int getPinnedGridRowAtBeginningCount() const;
    int getPinnedGridRowAtEndCount() const;
    void expandAllGroup();
    void collapseAllGroup();
    void expandToLevel(int level, const QModelIndex& index = QModelIndex());
    bool expandRow(const GridRow& row);
    bool expand(const QModelIndex& index);
    bool collapseRow(const GridRow& row);
    bool collapse(const QModelIndex& index);
    bool isRowExpanded(const GridRow& row) const;
    bool isExpanded(const QModelIndex& index) const;
    int treeDepth(const GridRow& row, int column = 0) const;
    bool hasChildren(const GridRow& row) const;
    bool hasMoreSiblings(const GridRow& row) const;
    void refresh();
    GridSummary* summary() const;
    GridFilter* filter() const;
    GridFilter* relationFilter() const;
    GridFilter* findFilter() const;
    bool getModelValue(const QModelIndex& index, Qt::ItemDataRole role, QVariant& retval) const;
    bool setModelValue(const QModelIndex& index, Qt::ItemDataRole role, const QVariant& value);
    int ensureVisible(const QModelIndex& index);
    int focusedRowIndex() const;
    int focusedColumnIndex() const;
    GridRow focusedRow() const;
    bool setFocusCell(const GridRow& row, int columnIndex);
    bool isRowFocused(const GridRow& row);
    bool isCellFocused(const GridRow& row, int columnIndex) const;
    bool ensureFocus(bool keep);
    GridSelection* selection() const;
    void beginUpdate();
    void endUpdate();
    bool isDataUpdating() const;
    bool hasChanges() const;
    bool insertModelRow(const QModelIndex& parent, int modelRow);
    bool removeModelRows(const QModelIndex& parent, int modelRow, int rowCount = 1);

    bool addNewRow(const QModelIndex& parent);
    void endAddRow(bool cancel);
    bool isNewRowMode() const;
    QModelIndex newRowModelIndex() const;
    bool showWaitCursor();
    Qtitan::EditStrategy editStrategy() const;
    void setEditStrategy(Qtitan::EditStrategy strategy);
    Qtitan::ItemPosition defaultPinnedPosition() const;
    void setDefaultPinnedPosition(Qtitan::ItemPosition place);
    void setIndexPinnedPosition(const QModelIndex& index, Qtitan::ItemPosition position);
    Qtitan::ItemPosition indexPinnedPosition(const QModelIndex& index) const;

    void clearFilters();
    QMimeData* createMimeData(const QModelIndexList& indexes);
    QModelIndexList dropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column, const QModelIndex& parent);
    GridModelDataBinding* previewRowDataBinding() const;
    GridSortColumnRules* sortRules() const;
    void clearSelect();
    void selectRanges(const SelectionRanges& ranges, const Qtitan::SelectionOperation& operation = Qtitan::Select);
    bool isRowSelected(const GridRow& row) const;
    bool isCellSelected(const GridCell& cell) const;
    bool isAllSelected() const;

    int getPureRowCount() const;
    int getRecordCount() const;
    bool submitData();
    const Changes& changes() const;
Q_SIGNALS:
    void aboutToBeSorted(bool& cancel);
    void sortCompleted();
    void sortProgress(int value);

    void aboutToBeFiltered(bool& cancel);
    void filterCompleted();
    void filterProgress(int value);

    void aboutToBeSummaryCalculated(bool& cancel);
    void summaryCompleted();
    void summaryProgress(int value);

    void aboutToBeChanged();
    void changed();
protected:
    int modelGroupCount() const;
    GridModelGroup* modelGroup(int index);
    ModelGroupList& groups();
    bool expandGroup(GridModelGroup* group, bool disableChanged = false);
    bool collapseGroup(GridModelGroup* group, bool disableChanged = false);

    void insertDataBindings(int start, int count);
    void clearDataBindings();
    void destroyDataBinding(GridModelDataBinding* dataBinding);
private:
    int getRowIndexByPersistentRow(const GridPersistentRow* persistentRow);
    void commitCurrentSelect();
    void clearModelGroups();
    void createModelGroups();
    void clearPersistRows();

    void setGridRowCount(int count);
    GridModelGroup* appendModelGroup();
    void updateGroupRows();

    GridModelGroup* findGroup(int row, int& groupIndex);
    int findRowIndexByRecord(int record);
    void saveGroupingState();
    void clearGroupingState();
    void applyChanges();
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter);
    bool loadFromXML(IXmlStreamReader* xmlreader);
#endif
protected Q_SLOTS:
    void modelHeaderDataChanged(Qt::Orientation orientation, int first, int last);

    void modelColumnsInserted(const QModelIndex & parent, int start, int end);
    void modelColumnsMoved(const QModelIndex & sourceParent, int sourceStart, int sourceEnd, const QModelIndex & destinationParent, int destinationColumn);
    void modelColumnsRemoved(const QModelIndex & parent, int start, int end);
    
    void modelLayoutAboutToBeChanged();
    void modelLayoutChanged();
    void modelDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight);
    void modelRowsAboutToBeInserted(const QModelIndex& parent, int start, int end);
    void modelRowsAboutToBeRemoved(const QModelIndex& parent, int start, int end);
    void modelRowsInserted(const QModelIndex& parent, int start, int end);
    void modelRowsRemoved(const QModelIndex& parent, int start, int end);
    void modelRowsAboutToBeMoved(const QModelIndex& sourceParent, int sourceStart, int sourceEnd, const QModelIndex& destinationParent, int destinationRow);
    void modelRowsMoved(const QModelIndex& sourceParent, int sourceStart, int sourceEnd, const QModelIndex& destinationParent, int destinationRow);
    void modelAboutToBeReset();
    void modelReset();
    void modelDestroyed();
private:
    void removePersistentRows(const QModelIndex& parent, int start, int end);
    void updatePersistentRows(bool added, const QModelIndex& parent, int start, int end);
    void saveIndexes();
    void restoreIndexes();

    QAbstractItemModel* m_model;
#if 0
    QItemSelectionModel* m_selectionModel;
#endif
    QVector<GridModelDataBinding *> m_dataBindings;
    QMultiHash<QString, GridModelDataBinding *> m_bindingsResetCache;
    QMap<GridPersistentRow*, QPersistentModelIndex> m_savedIndexes;
    GridModelRecordsAbstract* m_records;
    int m_gridRowsCount;
    ModelGroupList m_groups;
    GroupingSavedState m_groupingSavedState;
    GridSummary* m_summary;
    GridFilter* m_filter;
    GridFilter* m_relationFilter;
    GridFilter* m_findFilter;
    GridPersistentRow* m_persistentNewRow;
    GridPersistentRow* m_persistentFocusRow;
    GridCell m_focusCell;
    SelectionRanges m_selectionRanges;
    SelectionRanges m_currentSelectionRanges;
    Qtitan::SelectionOperation m_currentSelectionOperation;
    bool m_allSelected;
    GridSelection* m_selection;
 
    int m_updateDataStack;    
    QSet<GridPersistentRow *> m_persistRows;
    QSet<GridPersistentRow*> m_persistRowsMoved;
    GridViewInterface* m_viewInterface;
    bool m_recordSortingDirty;
    bool m_recordGroupingDirty;
    bool m_needSubmit;
    Qtitan::EditStrategy m_editStrategy;
    Qtitan::ItemPosition m_frozenPlace;
    GridModelDataBinding* m_previewRowDataBinding;
    Changes m_changes;
    bool m_modelDestroying;
    Qt::DropAction m_dropAction;
    QModelIndexList m_dropIndexes;

    friend class GridModelDataBinding;
    friend class GridRow;
    friend class GridCell;
    friend class GridViewBase;
    friend class GridSummary;
    friend class GridSummaryCalculator;
    friend class GridSelection;
    friend class GridPersistentRow;
    friend class GridFilter;
    friend class GridFilterValueCondition;
    friend struct GridModelGroup;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(GridSummary::SummaryTypes)

QTITAN_END_NAMESPACE


#endif //QTN_MODELCONTROLLER_H

