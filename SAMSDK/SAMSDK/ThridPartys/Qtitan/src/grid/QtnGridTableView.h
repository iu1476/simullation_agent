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

#ifndef QTN_GRIDTABLEVIEW_H
#define QTN_GRIDTABLEVIEW_H

#include <QTimer>
#include <QMenu>
#include <QStyleOption>

#include "QtnGridBase.h"
#include "QtnPopupMenu.h"
#include "QtnGridFilter.h"
#include "QtnGridEditors.h"

QTITAN_BEGIN_NAMESPACE

class GridTableView;
class GridTableColumn;
class GridColumnsQuickCustomization;
class GridTableViewOptions;
class GridTableRowsPrimitive;
class GridTableRowsLayoutEngine;
class GridTableRowLayoutItem;
class GridContextMenu;
class GridSummaryContextMenu;
class GridColumnEditor;
class GridColumnEditorGraphic;
class GridGroupPanelPrimitive;
class GridTableHeaderPanelPrimitive;
class GridTableViewPrimitive;
class GridTableColumnPrimitive;

enum ColumnMovePosition
{
    UndefinedPosition,
    PreviousColumnPosition,
    NextColumnPosition,
    PreviousRowPosition,
    NextRowPosition
};

class QTITAN_EXPORT GridTableView: public GridViewBase
{
    Q_OBJECT
public:
    static GridTableView* create(GridBase* grid);
    GridTableColumn* addColumn(const QString& modelColumnName, const QString& caption = QString());
    GridTableColumn* addColumn(int modelColumn, const QString& caption = QString());
    GridTableViewOptions& tableOptions() const;
    void navigateUp(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateDown(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateLeft(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateRight(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void scrollToColumn(int columnIndex, bool firstPosition = true);
    void showQuickColumnsCustomization(const QPoint& pos);
protected:
    explicit GridTableView(GridBase* grid);
    ~GridTableView() override;
    void initialize() override;
    void setColumnFixedPosition(GridColumnBase* columnBase, Qtitan::ItemPosition kind) override;
    GridColumnBase* createColumn(int modelColumn, const QString& caption) override;
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
    GridViewPrimitiveBase* createLayout() override;
    virtual GridColumnBase* getPreviousResizeColumn(const GridColumnBase* columnBase) const;
    virtual GridColumnBase* getNextResizeColumn(const GridColumnBase* columnBase) const;
    virtual bool isVerticalResizable(const GridColumnBase* columnBase) const;
    virtual bool isHorizontalResizable(const GridColumnBase* columnBase) const;
    virtual bool checkHorSizing(const GridColumnBase* columnBase) const;
protected:
    GridTableViewPrimitive* layout() const;
    int getMaximumVisualIndex(const GridColumnBase* anchor) const;
    bool isColumnOnScreen(GridColumnBase* column) const;
private:
    void showColumnOnScreen(int oldColumnIndex, int columnIndex) override;
private:
    GridTableViewOptions* m_tableOptions;
    friend class GridTableRowsPrimitive;
    friend class GridTableViewPrimitive;
    friend class GridTableColumn;
    friend class GridTableColumnPrimitive;
    friend class GridGroupPanelPrimitive;
    friend class GridColumnQuickButtonPrimitive;
    friend class GridTableHeaderPanelPrimitive;
    friend class GridBandedTableHeaderPanelPrimitive;
    friend class GridTableDragColumnObject;
    friend class GridTableColumnSizingObject;
    friend class GridTableViewOptions;
    friend class GridTableViewFixedSeparatorPrimitive;
    friend class GridTableRowLayoutItem;
    friend class GridTableRowsLayoutEngine;
    friend class DragColumnWidget;
    friend class GridViewSelectionObject;
    friend class GridTableViewSelectionObject;
};

class QTITAN_EXPORT GridTableViewVertical : public GridTableView
{
    Q_OBJECT
public:
    GridTableViewVertical(GridBase* grid);
    static GridTableViewVertical* create(GridBase* grid);
};

class QTITAN_EXPORT GridTableColumn : public GridColumn
{
    Q_OBJECT
public:
    GridTableView* view() const;
public Q_SLOTS:
    void bestFit(Qtitan::BestFitMode mode = Qtitan::FitToHeader);
private Q_SLOTS:
    void fixedLeftChecked(bool checked);
    void fixedRightChecked(bool checked);
protected:
    GridTableColumn(GridTableView* view, int modelColumn, const QString& caption);
    virtual ~GridTableColumn();
    virtual QString getToolTipText() const;
    virtual void updateActions();
    GridTableColumnPrimitive* columnGP() const;
private:
    QAction* m_fixedLeftAction;
    QAction* m_fixedRightAction;
    friend class GridTableView;
    friend class GridTableViewSelectionObject;
    friend class GridTableViewPrimitive;
};

    
class QTITAN_EXPORT GridTableViewOptions: public GridViewOptionsAbstract
{
    Q_OBJECT
protected:
    friend class GridTableView;
    friend class GridTreeView;
    GridTableViewOptions(GridTableView* view);
public:
    bool columnAutoWidth() const;
    void setColumnAutoWidth(bool autoWidth);
    bool columnsHeader() const;
    void setColumnsHeader(bool columnsHeader);
    bool columnsQuickMenuVisible() const;
    void setColumnsQuickMenuVisible(bool quickMenuVisible);
    bool columnsQuickCustomization() const;
    void setColumnsQuickCustomization(bool quickCustomization);
    int columnsQuickCustomizationMaxDropDownCount() const;
    void setColumnsQuickCustomizationMaxDropDownCount(int dropDownCount);
    const QString& columnsQuickCustomizationToolTip() const;
    void setColumnsQuickCustomizationToolTip(const QString& toolTip);
    bool rowsQuickSelection() const;
    void setRowsQuickSelection(bool enabled);
    bool frozenPlaceQuickSelection() const;
    void setFrozenPlaceQuickSelection(bool visible);
    bool isRowFrozenButtonVisible() const;
    void setRowFrozenButtonVisible(bool visible);
    QColor fixedSeparatorColor() const;
    void setFixedSeparatorColor(const QColor& color);
    int fixedSeparatorWidth() const;
    void setFixedSeparatorWidth(int width);
    QPen fixedSeparatorPen() const;
    void setFixedSeparatorPen(const QPen& pen);
    bool isColumnHorSizingEnabled() const;
    void setColumnHorSizingEnabled(bool enabled);
    bool showResizeContent() const;
    void setShowResizeContent(bool show);
    bool rowSizingEnabled() const;
    void setRowSizingEnabled(bool enabled);
public:
    static GridTableViewOptions* get(GridViewBase* view);
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
private:
    bool m_columnAutoWidth;
    bool m_columnsHeader;
    bool m_columnsQuickMenuVisible;
    bool m_columnsQuickCustomization;
    QString m_columnsQuickCustomizationToolTip;
    bool m_rowsQuickSelection;
    bool m_rowFrozenButtonVisible;
    bool m_frozenPlaceQuickSelection;
    int m_columnsDropDownCount;
    QPen m_fixedSeparatorPen;
    bool m_columnHorSizingEnabled;
    bool m_showResizeContent;
    bool m_rowSizingEnabled;
};

class QTITAN_EXPORT GridContextMenu: public PopupMenu
{
public:
    GridContextMenu(QWidget *parent);
    void show(int gx, int gy, GraphicPrimitive* hit);
    GraphicPrimitive* hit() const;
private:
    GraphicPrimitive* m_hit;
};

class QTITAN_EXPORT GridColumnEditor: public QObject
{
public:
    GridColumnEditor(int borderThickness = 1);
    virtual ~GridColumnEditor();
    virtual int borderThickness();
    virtual QWidget* createEditorWidget(GridColumnBase* column) = 0;
protected:
    int m_borderThickness;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDTABLEVIEW_H
