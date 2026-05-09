/****************************************************************************
**
** Qtitan Library by Developer Machines (DataGrid component for Qt.C++)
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

#ifndef QTN_GRIDDRAGOBJECTS_H
#define QTN_GRIDDRAGOBJECTS_H

#include "QtnGridTableViewPrivate.h"
#include "QtnGridBandedTableView.h"

QTITAN_BEGIN_NAMESPACE

class DragColumnWidget;
class GridFieldChooserPanel;
class ColumnArrowWidget;
class GridColumnPrimitive;
class GridColumnHeaderLayout;

class GridTableDragColumnObject : public GridDragDropObject
{
    Q_OBJECT
public:
    GridTableDragColumnObject(const QPoint& point, GridColumnBase* column, GraphicPrimitive* source);
    virtual ~GridTableDragColumnObject();
    void setSourceGroupIndex(int groupIndex);
    int sourceGroupIndex() const;
    void setSourceVisualIndex(int visualIndex);
    int sourceVisualIndex() const;
    bool hideColumnFlag() const;
    void setHideColumnFlag(bool flag);
    virtual bool checkDropColumnTarget(const QPoint& pos, GridColumnPrimitive* target);
    virtual bool checkDropHeaderTarget(const QPoint& pos, GridGroupPanelPrimitive* target, GridColumn* tableColumn);
    virtual bool checkDropFieldChooserTarget(const QPoint& pos, GridFieldChooserPanel* target, GridColumn* tableColumn);
    virtual void clear();
    DragColumnWidget* dragColumnWidget() const;
    virtual GridColumnBase* getLastColumnForSource();
protected:
    void beginEvent() override;
    void moveEvent(const QPoint& pos) override;
    void acceptEvent() override;
    void endEvent() override;
    virtual bool hasHorizontalLayout() const;
    bool updateFieldChooser(GraphicPrimitive* overGP);
protected:
    GridViewBase* m_view;
    GridColumnBase* m_column;
private:
    QPoint m_startPos;
    DragColumnWidget* m_dragColumnWidget;
    QCursor m_removeCursor;
    QCursor m_scrLeftCursor;
    QCursor m_scrRightCursor;
    QCursor m_scrTopCursor;
    QCursor m_scrBottomCursor;
    int m_sourceGroupIndex;
    int m_sourceVisualIndex;
    bool m_hideColumnFlag;
protected:
    void showMoveColumnArrows(GraphicPrimitive* columnPrimitive, ColumnMovePosition position);
    virtual void checkScrollToCursor(const QPoint& curPos);
    ColumnArrowWidget* m_upArrow;
    ColumnArrowWidget* m_downArrow;
    ColumnArrowWidget* m_leftArrow;
    ColumnArrowWidget* m_rightArrow;
};

class GridBandedTableDragColumnObject : public GridTableDragColumnObject
{
public:
    GridBandedTableDragColumnObject(const QPoint& point, GridColumnBase* column, GraphicPrimitive* source);
    virtual bool checkDropColumnTarget(const QPoint& pos, GridColumnPrimitive* target);
    virtual void clear();
    int sourceBandIndex() const;
    void setSourceBandIndex(int bandIndex);
    int sourceRowIndex() const;
    void setSourceRowIndex(int rowIndex);
    int insertedRowIndex() const;
    void setInsertedRowIndex(int index);
    ColumnMovePosition bandMovePosition() const;
    void setBandMovePosition(ColumnMovePosition position);
    virtual GridColumnBase* getLastColumnForSource();
    GridBandedTableView* view() const;
protected:
    virtual void acceptEvent();
    void showMoveColumnRowArrows(GridColumnPrimitive* target, ColumnMovePosition position);
private:
    int m_sourceBandIndex;
    int m_sourceRowIndex;
    int m_insertedRowIndex;
    ColumnMovePosition m_bandMovePosition;
};

class GridCardColumnDragObject : public GridTableDragColumnObject
{
public:
    GridCardColumnDragObject(const QPoint& point, GridColumnBase* column, GraphicPrimitive* source);
protected:
    bool hasHorizontalLayout() const override;
    void checkScrollToCursor(const QPoint& curPos) override;
private:
};

class GridTableSelectionRubberBand : public GraphicPrimitive
{
public:
    GridTableSelectionRubberBand(GraphicPrimitive* parent);
protected:
    virtual void paintEvent(QPainter& painter);
};

class GridViewSelectionObject : public GridDragDropObject
{
public:
    GridViewSelectionObject(GridViewBase* view, const QPoint& pos);
    virtual ~GridViewSelectionObject();

    virtual void selectTo(const QPoint& pos) = 0;

    void setRubberBandRect(const QPoint& pos);
    void scrollTo(const QPoint& pos);
protected:
    bool event(QEvent* e) override;
    void beginEvent() override;
    void moveEvent(const QPoint& pos) override;
    void endEvent() override;
protected:
    int getRowIndexByPos(const QPoint& pos, QPoint& offset, bool& rowClick);
    GridViewBase* m_view;
    GridTableSelectionRubberBand* m_rubberBandGP;
    QPoint m_lastPos;

    int m_startRowIndex;
    QPoint m_startRowOffset;
    bool m_startRowClick;
    QBasicTimer m_scrollTimer;
};

class GridTableViewSelectionObject : public GridViewSelectionObject
{
public:
    GridTableViewSelectionObject(GridTableView* view, const QPoint& pos);
    virtual void selectTo(const QPoint& pos);
    GridTableView* view() const;
private:
    void collectColumsForSelect(const QRect& rect, QList<GridColumn*>& columns);
};

class GridCellDragObject : public GridNativeDragObject
{
    Q_OBJECT
public:
    GridCellDragObject(GridViewBase* view, GridTableCellPrimitive* gp, const QPoint& cellPos);
    virtual ~GridCellDragObject();
    bool checkDragDropEvent(ColumnMovePosition position, bool cell, GraphicPrimitive* gp);
    bool checkRow(ColumnMovePosition position, GridDataRowPrimitive* gp);
    bool checkCell(ColumnMovePosition position, GridTableCellPrimitive* gp);
    QModelIndex parentModelIndex();
    void setParentModelIndex(const QModelIndex& index);
    int modelRow();
    void setModelRow(int row);
    int modelColumn();
    void setModelColumn(int column);
protected:
    bool initialize() override;
    void beginEvent() override;
    void moveEvent(const QPoint& pos) override;
    void acceptEvent() override;
    void endEvent() override;
private:
    bool startDrag();
    bool modelMimeDataAccepted();
    QDrag* createDrag();
    QPixmap selectedCellsToPixmap();
    QPixmap selectedRowsToPixmap();
    void removeDraggedContent();
    GridViewBase* m_view;
    bool m_initialized;
    QPoint m_pos;
    ColumnArrowWidget* m_upArrow;
    ColumnArrowWidget* m_downArrow;
    ColumnArrowWidget* m_leftArrow;
    ColumnArrowWidget* m_rightArrow;
    QModelIndex m_parentModelIndex;
    int m_modelRow;
    int m_modelColumn;
    QModelIndex m_index;
    QMimeData* m_dragableMimeData;
    QModelIndexList m_selectedIndexes;
    QPixmap m_pixmap;
};

class GridTableColumnSizingObject : public GridDragDropObject
{
public:
    GridTableColumnSizingObject(GraphicPrimitive* source, GridTableColumnPrimitive* columnGP, Qt::Orientation orient);
    virtual ~GridTableColumnSizingObject();
protected:
    void beginEvent() override;
    void moveEvent(const QPoint& pos) override;
    void endEvent() override;
    void paintEvent(QPainter& painter) override;
    void acceptEvent() override;
    bool isAccepted() const override;
private:
    QRect calculatePaintRect();
    QRect m_paintRect;
    QPoint m_screenPos;
    GridTableColumnPrimitive* m_columnGP;
    GridColumnHeaderLayout* m_newLayout;
    int m_columnWidth;
    int m_deltaX;
    int m_deltaY;
    Qt::Orientation m_orient;
};

class GridRowLayoutItem;
class GridTableRowSizingObject : public GridDragDropObject
{
public:
    GridTableRowSizingObject(GridRowLayoutItem* row, Qt::Orientation orient);
    virtual ~GridTableRowSizingObject();
protected:
    void beginEvent() override;
    void moveEvent(const QPoint& pos) override;
    void acceptEvent() override;
    bool isAccepted() const override;
private:
    GridViewBase* m_view;
    Qt::Orientation m_orient;
    QPoint m_screenPos;
    GridRow m_gridRow;
    int m_size;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDDRAGOBJECTS_H

