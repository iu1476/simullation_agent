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

#ifndef QTN_GRIDCARDVIEWPRIVATE_H
#define QTN_GRIDCARDVIEWPRIVATE_H

#include "QtnGridViewGraphics.h"
#include "QtnGridTableViewPrivate.h"
#include "QtnGridCardView.h"

QTITAN_BEGIN_NAMESPACE

class GridCardRowLayoutItem;
class GridCardRowsLayoutEngine;
class GridCardRowRemoveButtonPrimitive;

class GridFieldChooserCardColumnProvider : public GridFieldChooserColumnProvider
{
public:
    GridFieldChooserCardColumnProvider(GridViewBase* view);
    virtual GridViewBase::GridColumns fields() const;
};

class GridCardViewPrimitive : public GridViewPrimitiveBase
{
    Q_OBJECT
public:
    GridCardViewPrimitive(GraphicControl* control);
    ~GridCardViewPrimitive() override;
    void init(GridViewBase* view) override;
    GridCardView* view() const;
    void updateLayout() override;

    void columnCreated(GridColumnBase* column) override;
    void columnDestroying(GridColumnBase* column) override;

    int getViewWidth() const override;
    int getViewHeight() const override;
    int getRowHeaderIndent() const override;

    int leftFixedIndent() const override;
    int rightFixedIndent() const override;

    GridNativeDragObject* createNativeDragDropObject(const QPoint& pos) override;
    bool compareColumnOrder(GridColumn* c1, GridColumn* c2) override;
    void calculateGridRowAutoHeight(const GridRow& gridRow, PixelSize* heights) const override;
    int calculateLineCountInRow() const override;
    GridTableDragColumnObject* createDragDropColumnObject(GridColumnBase* column,
        const QPoint& point, GraphicPrimitive* graphic) override;

    int calculateGridRowLength(const GridRow& gridRow, bool groupSummary) const override;
    int calculateGridSummaryRowLength(const GridRow& gridRow) const override;
    int calculateNewRowLength() override;
    QSize calculateColumnBestSizeHint(const GridColumnBase* column, Qtitan::BestFitMode mode) override;
    int calculateGridRowSize(const GridRow& gridRow) const;
    int getItemsPerLine() const;
    void checkItemsPerLine();

    int calculateGridDataRowWidth(const GridRow& gridRow) const;
    int calculateGridDataRowHeight(const GridRow& gridRow) const;

    void columnChanged(GridColumnBase* column) override;
    void columnEditorChanged(GridColumnBase* columnBase, GridColumnEditor* editor) override;
    void columnVisibleChanged(GridColumnBase* columnBase, bool visible) override;
    void columnSizeChanged(GridColumnBase* columnBase) override;
    int alignGridRowIndex(int rowIndex, int* itemsCount = Q_NULL) const override;
    bool alternatingRowColors(const GridRow& gridRow) const override;
    int itemCellWidth() const;
    bool getItemBackgroundPixmap(const QRect& rect, const QBrush& brush, QPixmap& pixmap);
    void addItemBackgroundPixmap(const QRect& rect, const QBrush& brush, const QPixmap& pixmap);
    void clearItemBackgroundPixmapCache();
protected:
    GridRowsPrimitiveAbstract* createRowsGraphic(GraphicPrimitive* parent) override;
    GridFooterSummaryPrimitive* createFooterSummaryPanel(GraphicPrimitive* parent) override;
    bool checkColumnsScrollBar(int& rangeMin, int& rangeMax, int& page, int& singleStep) override;
#ifndef QTITAN_NO_PRINTSUPPORT
    bool printHeader(QPainter& painter, int& pageLength, int& itemIndex) override;
#endif
private:
    int m_currentItemsPerLine;
    QPixmapCache m_itemBgCache;
};

class GridCardRowsPrimitive : public GridRowsPrimitiveAbstract
{
public:
    GridCardRowsPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    ~GridCardRowsPrimitive() override;
    void updateLayout() override;
    void calculateFixedRows() override;
    int scrollX() const override;
    int scrollY() const override;
    GridRowsLayoutEngine* createPrinterLayoutEngine() const override;
private:
};

class GridCardNewRowPrimitive : public GridNewRowPrimitive
{
public:
    GridCardNewRowPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    QRect getLayoutItemRect() override;
};

class GridCardRowLayoutItem : public GridRowLayoutItem
{
public:
    GridCardRowLayoutItem(GridCardRowsLayoutEngine* rowsLayout);
    ~GridCardRowLayoutItem() override;
    void create() override;
    GridCardView* view() const;
    bool isFirstItem() override;
    int alignOffset() const;
    int autoRowOffset() const;
    GridCardColumnPrimitive* primitiveForColumn(const GridColumnBase* column);
protected:
    void columnCreated(const GridColumn* column) override;
    void columnDestroying(const GridColumn* column) override;

    void updateDataRowLayout(bool visible) override;
    void updateGroupRowLayout(bool visible) override;
    void updateGroupSummaryLayout(bool visible) override;
    void createDataRowGraphic() override;
    void createGroupGraphic() override;
    void createSummaryPanelGraphic() override;
private:
    int m_alignOffset;
    int m_autoRowOffset;
};

class GridCardRowsLayoutEngine : public GridRowsLayoutEngine
{
public:
    GridCardRowsLayoutEngine(GridCardView* view, GraphicPrimitive* parent);
    ~GridCardRowsLayoutEngine() override;
    GridCardView* view() const;
    void beginUpdate(int columnsLength, int rowsLength, int offsetY, bool forceUpdateLayout) override;
    void endUpdate() override;

    void resetEditor(const GridColumn* column) override;
    void updateCellButtons(const GridColumn* column) override;
    GridRowLayoutItem* createItem() override;
    bool appendNextGridRowRect(const GridRow& gridRow, bool summary, Qtitan::ItemPosition frozenPlace, QRect& newRect) override;
protected:
    void alignItems();
private:
    int m_startNewItemIndex;
    int m_currentMaxRowLength;
};

class GridCardDataRowPrimitive : public GridDataRowPrimitive
{
public:
    GridCardDataRowPrimitive(GraphicPrimitive* parent, GridCardRowLayoutItem* row);
    ~GridCardDataRowPrimitive() override;
    void updateBorder() override;
    QRect paintContentRect(bool withBorder) const override;
    GridCardView* view() const;
    QRect titleRect() const;
protected:
    void paintEvent(QPainter& painter) override;
    void paintViewRow(QPainter& painter, const GridEditorStyleOption& option) override;
private:
    QHash<const GridColumn *, GridCardColumnPrimitive *> m_columnGPs;
    GridCardRowRemoveButtonPrimitive* m_removeButtonPrimitive;
    friend class GridCardRowLayoutItem;
    friend class GridCardRowsLayoutEngine;
    friend class GridCardColumnPrimitive;
    friend class GridCardViewPrimitive;
};

class GridCardGroupRowPrimitive : public GridGroupRowPrimitive
{
public:
    GridCardGroupRowPrimitive(GraphicPrimitive* parent, GridCardRowLayoutItem* row);
protected:
    void paintEvent(QPainter& painter) override;
private:
};

class GridCardSummaryRowPrimitive : public GridSummaryRowPrimitive
{
public:
    GridCardSummaryRowPrimitive(GraphicPrimitive* parent, GridCardRowLayoutItem* row);
    void updateBorder() override;
protected:
    void paintEvent(QPainter& painter) override;
private:
};

class GridCardColumnTabPrimitive : public GridTabColumnPrimitiveBase
{
    Q_OBJECT
public:
    GridCardColumnTabPrimitive(GraphicPrimitive* parent, GridColumnBase* columnBase);
    void updateChecked();
    void updateLayout() override;
    void updateFilterButton();
protected:
    QSize extraSizeHint(int margin) override;
    int extraLeftIndent(int margin) override;
    int extraRightIndent(int margin) override;
private Q_SLOTS:
    void checkBoxClicked(bool checked);
private:
    GridTableColumnFilterButton* m_filterButtonGP;
    GridCheckBoxPrimitive* m_checkBoxGP;
};

class GridCardRowRemoveButtonPrimitive : public GridCloseButtonPrimitive
{
public:
    GridCardRowRemoveButtonPrimitive(GraphicPrimitive* parent);
protected:
    void doClick(QMouseEvent* e) override;
private:
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDCARDVIEWPRIVATE_H


