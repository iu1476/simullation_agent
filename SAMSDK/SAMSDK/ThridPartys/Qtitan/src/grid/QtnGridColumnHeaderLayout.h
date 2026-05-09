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

#ifndef QTN_GRIDHEADER_H
#define QTN_GRIDHEADER_H

#include <QList>
#include "QtnGridBase.h"

QTITAN_BEGIN_NAMESPACE

class GridColumnHeaderLayout;
class GridColumnHeaderItem;
class GridGroupColumnHeaderItem;

class GridColumnHeaderItem
{
public:
    typedef QList<GridColumnHeaderItem *> List;
    explicit GridColumnHeaderItem(GridColumnHeaderLayout* layout, GridColumnBase* column);
    explicit GridColumnHeaderItem(GridColumnHeaderLayout* layout, const GridColumnHeaderItem* item);
    virtual ~GridColumnHeaderItem();
    virtual bool isGroupItem() const;
    GridColumnHeaderLayout* layout() const;
    GridGroupColumnHeaderItem* parent() const;
    bool isDescendant(GridGroupColumnHeaderItem* parent) const;
    void setParent(GridGroupColumnHeaderItem* parent);
    GridColumnHeaderItem* firstSibling(bool visibleOnly = false) const;
    GridColumnHeaderItem* lastSibling(bool visibleOnly = false) const;
    GridColumnBase* column() const;
    const QRect& rect() const;
    virtual void setRect(const QRect& rect);
    const QRect& cellRect() const;
    const QRect& summaryCellRect() const;
    const QRect& groupSummaryCellRect() const;
    int width() const;
    bool setWidth(int width);
    qreal widthF() const;
    void setWidthF(qreal width);
    virtual int rowSpan() const;
    void setRowSpan(int span);
    int row() const;
    void setRow(int row);
    bool isVisible() const;
    int maxWidth() const;
    int minWidth() const;
    bool ignore() const;
    int visualIndex() const;
    void setVisualIndex(int index);
    virtual GridColumnHeaderItem* clone(GridColumnHeaderLayout* layout) const;
    bool isColumnFirstAtView() const;
    virtual QSize sizeHint() const;
    int layoutRowIndex() const;
    int itemRowIndex() const;
    virtual bool isBottom() const;
protected:
    void recalcValues();
    virtual void calcMinMaxWidth();
    bool calcColumnFirstAtView() const;
    GridColumnHeaderItem::List& parentChildList() const;
    GridColumnHeaderLayout* m_layout;
    GridColumnBase* m_column;
    GridGroupColumnHeaderItem* m_parent;
    bool m_dirty;
    bool m_columnFirstAtView;
    QRect m_rect;
    QRect m_cellRect;
    QRect m_summaryCellRect;
    QRect m_groupSummaryCellRect;
    qreal m_width;
    qreal m_save_with;
    int m_maxWidth;
    int m_minWidth;
    int m_newWidth;
    int m_rowSpan;
    int m_row;
    bool m_visible;
    int m_layoutRowIndex;
    int m_itemRowIndex;
    friend class GridColumnHeaderLayout;
    friend class GridGroupColumnHeaderItem;
};

class GridGroupColumnHeaderItem : public GridColumnHeaderItem
{
public:
    explicit GridGroupColumnHeaderItem(GridColumnHeaderLayout* layout, GridColumnBase* column);
    explicit GridGroupColumnHeaderItem(GridColumnHeaderLayout* layout, const GridGroupColumnHeaderItem* item);
    ~GridGroupColumnHeaderItem() override;
    bool isGroupItem() const override;
    bool isBottom() const override;
    int level() const;
    int rowSpan() const override;
    void setChildrenParent(GridGroupColumnHeaderItem* parent);
    GridColumnHeaderItem* getItem(const GridColumnBase* column) const;
    bool removeItem(const GridColumnBase* column);
    GridColumnHeaderItem* clone(GridColumnHeaderLayout* layout) const override;
    QSize sizeHint() const override;
    void setRect(const QRect& rect) override;
    int adjustHorizontaly(int viewWidth);
    const GridColumnHeaderItem::List& items() const;
    static GridGroupColumnHeaderItem* findBottomItem(const GridColumnHeaderItem::List& list);
protected:
    void realignChildren();
    void calcMinMaxWidth() override;
private:
    GridColumnHeaderItem::List m_childItems;
    int m_rowCount;
    friend class GridColumnHeaderItem;
    friend class GridColumnHeaderLayout;
};

class GridColumnHeaderLayout
{
public:
    typedef QHash<GridColumnBase*, GridColumnHeaderItem*> ItemsHash;
    explicit GridColumnHeaderLayout(GridViewBase* view);
    virtual ~GridColumnHeaderLayout();
    bool vertical() const;
    void setVertical(bool vertical);
    bool isGroupsVisible() const;
    bool isColumnsVisible() const;
    bool ignoreRowSpanForCells() const;
    QSize viewSize() const;
    const QSize& groupsViewSize() const;
    const QSize& columnsViewSize() const;
    const QSize& areaSize() const;
    void setAreaSize(const QSize& size);

    int indentAtBeginning() const;
    int indentAtEnd() const;
    int getVisualIndex(const GridColumnBase* column) const;
    void setVisualIndex(const GridColumnBase* column, int index);
    int getRowIndex(const GridColumnBase* column) const;
    void setRowIndex(const GridColumnBase* column, int rowIndex);
    GridColumnBase* getParent(const GridColumnBase* column) const;
    void setParent(const GridColumnBase* column, const GridColumnBase* parent);
    void addItem(const GridColumnBase* column);
    void addGroupItem(const GridColumnBase* column);
    void removeItem(const GridColumnBase* column);
    const GridColumnHeaderItem::List& items() const;
    const GridColumnHeaderLayout::ItemsHash& allItems() const;
    const GridColumnHeaderItem::List& columnsOrdered() const;

    GridColumnBase* getPrevious(const GridColumnBase* column) const;
    GridColumnBase* getNext(const GridColumnBase* column) const;
    GridColumnBase* getPrevColumn(const GridColumnBase* column) const;
    GridColumnBase* getNextColumn(const GridColumnBase* column) const;
    bool isShowingFirst(const GridColumnBase* column) const; 
    bool isShowingLast(const GridColumnBase* column) const;
    GridColumnBase* firstSibling(const GridColumnBase* column) const;
    GridColumnBase* lastSibling(const GridColumnBase* column) const;
    void updateMetrics();
    void realign();
    double zoomFactor() const;
    int groupLevelCount() const;
    int layoutRowCount() const;
    int itemRowCount() const;
    int getWidth(const GridColumnBase* column) const;
    bool setWidth(GridColumnBase* column, int width);
    GridColumnHeaderItem* getItem(const GridColumnBase* column) const;
    GridColumnHeaderItem* alignementItem(const GridColumnHeaderItem* item) const;
    GridColumnHeaderLayout* clone() const;
    void getFixedColumns(GridColumnBase*& first, GridColumnBase*& last);
    void saveState();
    void restoreState();
    void bestFit(const GridColumnBase* column, Qtitan::BestFitMode mode);
    void bestFit(Qtitan::BestFitMode mode);
    void bestFit(GridColumnHeaderItem* item, Qtitan::BestFitMode mode);

    //Static metrics
    const QSize& defaultCellSize() const;
    const QSize& defaultSummaryCellSize() const;
    const QSize& defaultGroupSummaryCellSize() const;
    int gridLinesWidth() const;
    int gridLinesHeight() const;
    bool gridLinesHas2D() const;
protected:
    void setChangedItem(GridColumnHeaderItem* item);
    QSize calculateBestFitSize(GridColumnHeaderItem* item, Qtitan::BestFitMode mode);
    GridColumnHeaderItem* alignementItem(bool isGroup, int rowOrLevel, bool visibleOnly = false) const;
    int adjustHorizontaly(int viewWidth);
    static int adjustHorizontaly(GridColumnHeaderItem::List& items, int viewWidth, int _width, int row, bool ignoreAll = false);
    static int calculateRowWidth(const GridColumnHeaderItem::List& items, int row);
    int rowGroupItemHeight() const;
    int rowItemHeight() const;
    void changed();
private:
    GridColumnHeaderLayout::ItemsHash m_allItems;
    GridColumnHeaderItem::List m_childItems;
    GridColumnHeaderItem::List m_columnsOrdered;

    GridViewBase* m_view;
    QSize m_viewSize;
    QSize m_groupsViewSize;
    QSize m_columnsViewSize;
    bool m_vertical;
    int m_groupLevelCount;
    int m_layoutRowCount;
    int m_itemRowCount;
    QSize m_areaSize;
    int m_indentAtBeginning;
    int m_indentAtEnd;
    GridColumnHeaderItem* m_changedItem;
    QSize m_defaultCellSize;
    QSize m_defaultSummaryCellSize;
    QSize m_defaultGroupSummaryCellSize;
    int m_gridLinesWidth;
    int m_gridLinesHeight;
    bool m_gridLinesHas2D;
    bool m_orderedDirty;
    friend class GridColumnHeaderItem;
    friend class GridGroupColumnHeaderItem;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDHEADER_H


