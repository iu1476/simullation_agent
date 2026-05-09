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

#ifndef QTN_GRIDROWSLAYOUT_H
#define QTN_GRIDROWSLAYOUT_H

#include "QtnGridBase.h"

QTITAN_BEGIN_NAMESPACE

class GridRowsLayoutEngine;
class GridTableRowHeaderPrimitive;
class GridSummaryRowPrimitive;
class GridDataRowPrimitive;
class GridSummaryLayoutEngine;
class GridGroupRowPrimitive;

class GridRowLayoutItem
{
public:
    enum Type
    {
        Undefined,
        NewData,
        FrozenData,
        Data,
        Group,
        Summary
    };
    GridRowLayoutItem(GridRowsLayoutEngine* rowsLayout);
    virtual ~GridRowLayoutItem();
    Type type() const;
    bool isDataType() const;
    bool isGroupType() const;
    GridViewBase* viewBase() const;
    void initialize(int rowIndex, Type type);
    bool isLocked() const;
    void setLocked(bool locked);
    bool isJustShowed() const;
    void setJustShowed(bool justShowed);
    void setOpacity(double value);
    double opacity() const;
    void setRowMask(const QRect& maskRect);
    void setRect(const QRect& rect, bool forceUpdate = false);
    const QRect& rect() const;
    int rowIndex() const;
    const GridRow& gridRowValue() const;
    void updateModelData();
    GridRowLayoutItem* nextRowLayoutItem() const;
    void setNextRowLayoutItem(GridRowLayoutItem* row);
    bool isRowFocused() const;
    bool isRowSelected() const;
    bool isCellSelected(int cellIndex) const;
    GridTableCellPrimitive* getCellGraphic(int cellIndex);

    GridTableRowHeaderPrimitive* rowHeaderGP() const;
    GridDataRowPrimitive* dataRowGP() const;
    GridGroupRowPrimitive* groupRowGP() const;
    GridSummaryRowPrimitive* summaryRowGP() const;
    GridSummaryLayoutEngine* summarylayoutEngine() const;
    GridRowsLayoutEngine* layoutEngine() const { return m_rowsLayout; }
    void checkMasked(GraphicPrimitive* rowPrimitive);
    void update();
    void expandGroupToggle();
    void updateCellButtons(const GridColumn* column);
    void resetEditor(const GridColumn* column);

    const QRect& indentRect() const;
    virtual bool isFirstItem();
    virtual void create();
    virtual void updateSummaryLayoutParent();
    bool isOfficeRow() const;
    void initEditorOption(GridEditorStyleOption& option, GridModelDataBinding* binding, int columnIndex,
        bool underMouse, bool enabled, const QRect& boundedRect, Qt::Alignment alignment) const;
protected:
    virtual void columnCreated(const GridColumn* column) = 0;
    virtual void columnDestroying(const GridColumn* column) = 0;

    void registrColumns();

    virtual void updateDataRowLayout(bool visible);
    virtual void updateGroupRowLayout(bool visible);
    virtual void updateGroupSummaryLayout(bool visible);

    void createQuickRowButtonGraphic();
    virtual void createDataRowGraphic() = 0;
    virtual void createGroupGraphic() = 0;
    virtual void createSummaryPanelGraphic() = 0;

    void setRectLayout();
    GridRowsLayoutEngine* m_rowsLayout;
    GridViewBase* m_view;
private:
    void updateGroupIndentRect();
    Type m_type;
    int m_rowIndex;
    GridRow m_gridRowValue;
    QRect m_rect;
    bool m_locked;
    bool m_justShowed;
    double m_opacity;
    GridRowLayoutItem* m_nextRowLayoutItem;
protected:
    QRect m_indentRect;
    GridTableRowHeaderPrimitive* m_rowHeaderGP;
    GridDataRowPrimitive* m_dataRowGP;
    GridGroupRowPrimitive* m_groupRowGP;
    GridSummaryRowPrimitive* m_summaryRowGP;
    GridSummaryLayoutEngine* m_summarylayoutEngine;
    friend class GridRowsLayoutEngine;
};

class GridRowsLayoutEngine : public QObject
{
    Q_OBJECT
public:
    friend class GridRowLayoutItem;
    GridRowsLayoutEngine(GridViewBase* view, GraphicPrimitive* parent);
    virtual ~GridRowsLayoutEngine();

    virtual void beginUpdate(int columnsLength, int rowsLength, int offsetY, bool forceUpdateLayout);
    virtual void endUpdate();
    virtual bool isRowVisible(int rowIndex);

    virtual void resetEditor(const GridColumn* column) = 0;
    virtual void updateCellButtons(const GridColumn* column) = 0;
    virtual GridRowLayoutItem* createItem() = 0;
    virtual bool appendNextGridRowRect(const GridRow& gridRow, bool summary, Qtitan::ItemPosition frozenPlace, QRect& newRect) = 0;

    void updateSummaryLayoutParent();
    void columnCreated(const GridColumn* column);
    void columnDestroying(const GridColumn* column);
    bool isPrintLayout() const;
    void printer_setRowsPageSize(int w, int h);
    QList<GridRowLayoutItem*> printer_rows() const;
    void render(QPainter* painter, int& rowsLength);
public:
    void initialize();

    bool appendGridRow(const GridRow& gridRow);
    bool appendFrozenGridRow(const GridRow& gridRow, bool topPosition);
    bool appendNextGridRow(const GridRow& gridRow, bool summary, Qtitan::ItemPosition frozenPlace);

    GraphicPrimitive* getRowsParent() const;
    GridRowLayoutItem* editLayoutItem() const;
    GridRowLayoutItem* newRowLayoutItem() const;
    int firstGridRowIndex() const;
    int lastGridRowIndex() const;
    GridRowLayoutItem* firstRowLayoutItem() const;
    GridRowLayoutItem* lastRowLayoutItem() const;

    GridTableCellPrimitive* getCellGraphic(int rowIndex, int columnIndex);

    bool fastScrollEffect() const;

    void createVirtualRows(int rowsLength);
    void deleteVirtualRows();
    void resetVirtualRows();
    int getVirtualRowsCount() const;
    GridRowLayoutItem* getVirtualRowByIndex(int index);
    GridRowLayoutItem* findVirtualRow(int rowIndex, bool symmaryRow);
    void setRowMask(const QRect& maskRect);
    int columnsLength() const { return m_viewColumnsLength; }
protected Q_SLOTS:
    void updateNewRowOpacity();
protected:
    GridViewBase* m_view;
    GraphicPrimitive* m_rowsParent;
    GridRowLayoutItem* m_newRowLayoutItem;

    GridRowLayoutItem* m_transparentRow;
    GridRowLayoutItem* m_focusLayoutItem;
    GridRowLayoutItem* m_firstRowLayoutItem;
    GridRowLayoutItem* m_lastRowLayoutItem;

    QRect m_maskRect;
    QVector<GridRowLayoutItem*> m_virtualRows;
    struct WaitingRowParam
    {
        WaitingRowParam() : rowType(GridRowLayoutItem::Undefined), gridRowValue(), focused(false), row(Q_NULL) {}
        QRect rect;
        GridRowLayoutItem::Type rowType;
        GridRow gridRowValue;
        bool focused;
        GridRowLayoutItem* row;
    };

    typedef QVector<WaitingRowParam> WaitingRowParamList;
    WaitingRowParamList m_waiting;
    int m_waitingIndex;
    int m_viewColumnsLength;
    int m_viewRowsLength;
    int m_offsetY;
    bool m_forceUpdateLayout;
    QTimer* m_newRowAnimationTimer;
    int m_focusedRowIndex;
    double m_transparentRowOpacity;
    bool m_transparentRowAnimationOrder;
    QRect m_currentRowRect, m_currentTopFrozenRowRect, m_currentBottomFrozenRowRect;
    bool m_printerLayout;
private:
};

#ifndef QTITAN_NO_PRINTSUPPORT
extern void print_gp_with_buffer(QPainter& painter, GraphicPrimitive* gp);
#endif

QTITAN_END_NAMESPACE

#endif //QTN_GRIDROWSLAYOUT_H

