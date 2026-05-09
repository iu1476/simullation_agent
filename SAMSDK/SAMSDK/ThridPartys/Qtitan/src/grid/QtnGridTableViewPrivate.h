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

#ifndef QTN_GRIDTABLEVIEWPRIVATE_H
#define QTN_GRIDTABLEVIEWPRIVATE_H

#include <QCheckBox>
#include <QScrollArea>

#include "QtnGridGraphics.h"
#include "QtnGridModelController.h"
#include "QtnGridTableView.h"
#include "QtnGridRowsLayout.h"
#include "QtnGridBandedTableView.h"
#include "QtnGridColumnHeaderLayout.h"

QTITAN_BEGIN_NAMESPACE

class GridTableCellPrimitive;
class GridCardColumn;
class GridCardColumnPrimitive;
class GridCardView;
class GridColumnEditorPrimitive;
class GridColumnQuickButtonPrimitive;
class GridFooterSummaryPrimitive;
class GridGroupPanelPrimitive;
class GridSummaryCellPrimitive;
class GridRowSplitterPrimitive;
class FilterHistoryPopupPrimitive;
class GridTableGroupBranchButton;
class GridTablePreviewRowPrimitive;
class GridBandedTableHeaderPanelPrimitive;
class GridCheckBoxPrimitive;
class GridFieldChooserPrimitive;
class GridNewRowPrimitive;
class GridFilterPanelPrimitive;
class GridTableCellButtonGraphic;
class GridTableQuickSelectButtonPrimitive;

class GridViewAutoUpdater
{
public:
    GridViewAutoUpdater(GridViewBase* view)
        : m_view(view)
    {
        m_view->beginUpdate();
    }

    ~GridViewAutoUpdater()
    {
        m_view->endUpdate();
    }
private:
    GridViewBase* m_view;
};

class GridFieldChooserProvider
{
public:
    GridFieldChooserProvider(GridViewBase* view) : m_view(view) {}
    virtual ~GridFieldChooserProvider() {}
    GridViewBase* view() const { return m_view; }
public:
    virtual QString title() const = 0;
    virtual QString description() const = 0;
    virtual GridViewBase::GridColumns fields() const = 0;
private:
    GridViewBase* m_view;
};

class GridFieldChooserColumnProvider : public GridFieldChooserProvider
{
public:
    GridFieldChooserColumnProvider(GridViewBase* view);
    virtual QString title() const;
    virtual QString description() const;
    virtual GridViewBase::GridColumns fields() const;
private:
};

class GridTableRowLayoutItem : public GridRowLayoutItem
{
public:
    friend class GridTableRowsLayoutEngine;
    friend class GridDataRowPrimitive;
    friend class GridTableGroupSummaryPrimitive;
    friend class GridTableGroupSummaryCellPrimitive;
    friend class GridTableRowHeaderPrimitive;
    friend class GridTableCellPrimitive;

    GridTableRowLayoutItem(GridTableRowsLayoutEngine* rowsLayout);
    virtual ~GridTableRowLayoutItem();
    virtual void create();
    GridTableView* view() const;
protected:
    virtual void columnCreated(const GridColumn* column);
    virtual void columnDestroying(const GridColumn* column);

    virtual void updateDataRowLayout(bool visible);
    virtual void updateGroupRowLayout(bool visible);
    virtual void updateGroupSummaryLayout(bool visible);

    virtual void createDataRowGraphic();
    virtual void createGroupGraphic();
    virtual void createSummaryPanelGraphic();
private:
};

class GridTableRowsLayoutEngine : public GridRowsLayoutEngine
{
public:
    friend class GridTableView;
    friend class GridTableRowLayoutItem;
    friend class GridTableCellPrimitive;
    friend class GridTableSummaryLayoutEngine;
    GridTableRowsLayoutEngine(GridTableView* view, GraphicPrimitive* parent);
    virtual ~GridTableRowsLayoutEngine();
    GridTableView* view() const;
    virtual GridRowLayoutItem* createItem();
    void beginUpdate(int columnsLength, int rowsLength, int offsetY, bool forceUpdateLayout);
    void endUpdate();
    virtual void resetEditor(const GridColumn* column);
    void updateCellButtons(const GridColumn* column);
private:
    virtual bool appendNextGridRowRect(const GridRow& gridRow, bool summary, Qtitan::ItemPosition frozenPlace, QRect& newRect);
public:
};

class GridRowsPrimitiveAbstract : public ScrollableGraphicPrimitive
{
public:
    GridRowsPrimitiveAbstract(GridViewBase* view, GraphicPrimitive* parent);
    virtual ~GridRowsPrimitiveAbstract();
    GridRowsLayoutEngine* layoutEngine() const;
    virtual void updateLayout();
    virtual void calculateFixedRows();
    int topFixedIndent() const;
    int bottomFixedIndent() const;
    GridNewRowPrimitive* newRowPanel() const;
    void updateFixedLayout();
    virtual GridRowsLayoutEngine* createPrinterLayoutEngine() const = 0;
protected:
    void mousePressEvent(const QPoint& pos, QMouseEvent* e) override;
    bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object) override;
protected:
    GridViewBase* m_view;
    GridRowsLayoutEngine* m_layoutEngine;
    GridNewRowPrimitive* m_newRowPanelGP;
    GridRowSplitterPrimitive* m_newRowSplitter;
    GridRowSplitterPrimitive* m_topFrozenRowsSplitter;
    GridRowSplitterPrimitive* m_bottomFrozenRowsSplitter;
    int m_topFixedIndent;
    int m_bottomFixedIndent;
private:
    friend class GridGroupRowPrimitive;
    friend class GridTableCellPrimitive;
    friend class GridSummaryCellPrimitive;
};

class GridTableRowsPrimitive : public GridRowsPrimitiveAbstract
{
public:
    GridTableRowsPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    ~GridTableRowsPrimitive() override;
    void updateLayout() override;
    void calculateFixedRows() override;
    GridRowsLayoutEngine* createPrinterLayoutEngine() const override;
protected:
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
private:
};

class GridShadeButtonPrimitive : public QObject, public GraphicPrimitive
{
    Q_OBJECT
public:
    GridShadeButtonPrimitive(GraphicPrimitive* parent);
    ~GridShadeButtonPrimitive() override;
    void setText(const QString& text);
    const QString& text() const;
    void setIcon(const QIcon& icon);
    const QIcon& icon() const;
    void setToolTip(const QString& tooltip);
    const QString& toolTip() const;
    QSize sizeHint() override;
    bool autoRise() const;
    void setAutoRaise(bool autoRaise);
    void setSubButton(bool subButton);
protected:
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e) override;
    void paintEvent(QPainter& painter) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
    virtual void doClick(QMouseEvent* e);
    virtual void paintTexture(QPainter& painter, const QColor& accentColor, const QRect& rect);
protected:
    virtual QPalette getButtonPalette() const;
private:
    QString m_text;
    QIcon m_icon;
    QString m_tooltip;
    bool m_autoRise;
    bool m_subButton;
Q_SIGNALS:
    void clicked();
};

class GridPinButtonPrimitive : public GridShadeButtonPrimitive
{
public:
    GridPinButtonPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
private:
    GridViewBase* m_view;
};

class GridCloseButtonPrimitive : public GridShadeButtonPrimitive
{
public:
    GridCloseButtonPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
    static void paint(QPainter& painter, const QRect& rect, bool pressed, bool over, QWidget* widget);
protected:
    virtual void paintEvent(QPainter& painter);
private:
};

class GridTabColumnCloseButtonPrimitive : public GridCloseButtonPrimitive
{
public:
    GridTabColumnCloseButtonPrimitive(GraphicPrimitive* parent);
protected:
    virtual void doClick(QMouseEvent* e);
private:
};

class GridPushButtonPrimitive : public GridShadeButtonPrimitive
{
public:
    GridPushButtonPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
protected:
    virtual void paintTexture(QPainter& painter, const QColor& accentColor, const QRect& rect);
protected:
    virtual QPalette getButtonPalette() const;
private:
};

class GridTabColumnPrimitiveBase : public GridShadeButtonPrimitive
{
public:
    GridTabColumnPrimitiveBase(GraphicPrimitive* parent, GridColumnBase* columnBase);
    GridColumnBase* column() const;
    virtual QSize sizeHint();
protected:
    virtual QSize extraSizeHint(int margin) = 0;
    virtual int extraLeftIndent(int margin) = 0;
    virtual int extraRightIndent(int margin) = 0;

    void doClick(QMouseEvent* e) override;
    bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object) override;
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
    void paintEvent(QPainter& painter) override;
    void paintTexture(QPainter& painter, const QColor& accentColor, const QRect& rect) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
protected:
    virtual QPalette getButtonPalette() const;
private:
    GridColumnBase* m_column;
};

class GridTabColumnPrimitive : public GridTabColumnPrimitiveBase
{
public:
    GridTabColumnPrimitive(GraphicPrimitive* parent, GridColumnBase* columnBase);
    GridTabColumnCloseButtonPrimitive* closeButtonGP();
    virtual void updateLayout();
protected:
    virtual QSize extraSizeHint(int margin);
    virtual int extraLeftIndent(int margin);
    virtual int extraRightIndent(int margin);
private:
    GridTabColumnCloseButtonPrimitive* m_closeButton;
};

class GridZoomIndicatorPrimitive : public GraphicPrimitive
{
public:
    GridZoomIndicatorPrimitive(GraphicPrimitive* parent, GridViewBase* view);
    void start();
protected:
    QFont font() const;
    virtual void paintEvent(QPainter& painter);
private:
    GridViewBase* m_view;
    bool m_active;
};

class GridTableHeaderPanelPrimitive : public ScrollableGraphicPrimitive
{
public:
    friend class GridTableViewOptions;
    friend class GridTableRowLayoutItem;
    friend class GridTableColumnPrimitive;
    GridTableHeaderPanelPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    virtual ~GridTableHeaderPanelPrimitive();
    GridTableView* view() const;
    virtual void columnCreated(GridColumnBase* column);
    virtual void columnDestroying(GridColumnBase* column);
    virtual GridTableColumnPrimitive* getPrimitiveByColumn(const GridColumnBase* columnBase);

    GridColumnQuickButtonPrimitive* quickButton() const;
    int getLayoutRowCount() const;
    int getItemRowCount() const;
    virtual void updateLayout();
    int calculateGridSummaryRowLength(const GridRow& gridRow);
    int calculateNewRowLength();
    virtual QSize updateColumnsLayout();
    void updateColumnsLayout2();
    virtual void updateQuickButtonLayout();
    virtual void setQuickButtonFixed(bool horizontal, bool fixed);
    virtual int scrollX() const;
    virtual int scrollY() const;
public:
    int calculateNewRowWidthEx();
    int calculateNewRowHeightEx();
    int calculateGridRowWidthEx(const GridRow& gridRow);
    int calculateGridRowHeightEx(const GridRow& gridRow, bool autoHeight);
protected:
    virtual void paintEvent(QPainter& painter);
    virtual bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object);
    virtual QSize sizeHint();
    GridColumnQuickButtonPrimitive* m_quickColumnButton;
    QSize m_sizeHint;
    QHash<const GridTableColumn *, GridTableColumnPrimitive *> m_columnGPsHash;
private:
    GridTableColumnPrimitive* createColumnGP(GridColumnBase* columnBase);
    GridTableView* m_view;
};

class GridColumnPrimitiveBase : public GraphicPrimitive
{
protected:
    GridColumnPrimitiveBase(GraphicPrimitive* parent);
    virtual void initStyleOption(QStyleOptionHeader& styleOption) = 0;
    virtual void paintColumnHeader(QPainter& painter, QStyleOptionHeader& styleOption);
    virtual void paintContent(QPainter& painter, QStyleOptionHeader& styleOption) = 0;
    virtual void paintEvent(QPainter& painter);
protected:
    EffectSettings m_effSettings;
};

class GridNewRowPrimitive : public GraphicPrimitive
{
public:
    GridNewRowPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    QFont getTitleFont();
    virtual QRect getLayoutItemRect();
protected:
    virtual void paintEvent(QPainter& painter);
    virtual void mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
protected:
    GridViewBase* m_view;
};

class GridRowSplitterPrimitive: public GraphicPrimitive
{
public:
    GridRowSplitterPrimitive(GridViewBase* view, GraphicPrimitive* parent);
protected:
    virtual void paintEvent(QPainter& painter);
private:
    GridViewBase* m_view;
};

class GridTableQuickRowFrozenButtonPrimitive : public GraphicPrimitive
{
public:
    GridTableQuickRowFrozenButtonPrimitive(GraphicPrimitive* parentGraphic, GridRowLayoutItem* rowLayoutItem);
protected:
    virtual void paintEvent(QPainter& painter);
    virtual void mousePressEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
private:
    GridRowLayoutItem* m_rowLayoutItem;
};

class GridTableRowHeaderPrimitive : public GridColumnPrimitiveBase
{
public:
    GridTableRowHeaderPrimitive(GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    ~GridTableRowHeaderPrimitive() override;
    void updateLayout() override;
    bool hasButtons() const;
protected:
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
private:
    bool isMouseUnderRowResizer(const QPoint& point);
    void initStyleOption(QStyleOptionHeader& styleOption) override;
    void paintEvent(QPainter& painter) override;
    void paintContent(QPainter& painter, QStyleOptionHeader& styleOption) override;
    GridRowLayoutItem* m_rowLayoutItem;
    GridTableQuickRowFrozenButtonPrimitive* m_frozenButtonGP;
    GridTableQuickSelectButtonPrimitive* m_quickSelectGP;
    QRect m_iconRect;
};

class GridRowPrimitiveAbstract : public ScrollableGraphicPrimitive
{
public:
    GridRowPrimitiveAbstract(GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    ~GridRowPrimitiveAbstract() override;
    inline GridRowLayoutItem* rowLayoutItem() const { return m_rowLayoutItem; }
    inline GridViewBase* view() const { return m_rowLayoutItem->viewBase(); }
    virtual void updateBorder();
    virtual QRect paintContentRect(bool withBorder) const;
protected:
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void paintEvent(QPainter& painter) override;
    void paintBorder(QPainter& painter) override;
    void paintBorderScrollable(QPainter& painter);
    void paintGroupIndent(QPainter& painter);
    virtual void paintViewRow(QPainter& painter, const GridEditorStyleOption& option);
    void paintSelectedRect(QPainter& painter, const QPalette& palette, const QRect& rect);
private:
    GridRowLayoutItem* m_rowLayoutItem;
};

class GridDataRowPrimitive : public GridRowPrimitiveAbstract
{
    friend class GridRowsLayoutEngine;
    friend class GridRowLayoutItem;
    friend class GridTableView;
    friend class GridTableCellPrimitiveAbstract;
public:
    GridDataRowPrimitive(GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    virtual ~GridDataRowPrimitive();
    void updateCellsData();
    void registrColumnGraphic(const GridColumn* column);
    void unregistrColumnGraphic(const GridColumn* column);
    void resetEditor(const GridColumn* column);
    void updateBorder() override;
    const QHash<const GridColumn *, GridTableCellPrimitive *>& dataCells() const;
    GridTablePreviewRowPrimitive* previewGP() const;
protected:
    void paintEvent(QPainter& painter) override;
    bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
protected:
    bool isMouseUnderRowResizer(const QPoint& point);
    void destroyCells();
    QHash<const GridColumn *, GridTableCellPrimitive *> m_dataCells;
    GridTablePreviewRowPrimitive* m_previewGP;
};

class GridTableDataRowPrimitive : public GridDataRowPrimitive
{
public:
    GridTableDataRowPrimitive(GraphicPrimitive* parent, GridTableRowLayoutItem* row);
    virtual int scrollX() const;
    virtual int scrollY() const;
protected:
    virtual void paintEvent(QPainter& painter);
private:
};

class GridGroupRowPrimitive : public GridRowPrimitiveAbstract
{
    friend class GridRowsLayoutEngine;
    friend class GridTableRowLayoutItem;
    friend class GridTableView;
    friend class GridTableCellPrimitive;
public:
    GridGroupRowPrimitive(GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    virtual ~GridGroupRowPrimitive();
    GridTableGroupBranchButton* branchButon() const;
protected:
    virtual void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseMoveEvent(const QPoint& point, QMouseEvent* e);
    virtual void paintEvent(QPainter& painter);
    GridDragDropObject* createDragDropObject(const QPoint& pos) override;
private:
    GridTableGroupBranchButton* m_branchButton;
};

class GridTableGroupRowPrimitive : public GridGroupRowPrimitive
{
public:
    GridTableGroupRowPrimitive(GraphicPrimitive* parent, GridTableRowLayoutItem* row);
    virtual int scrollX() const;
    virtual int scrollY() const;
protected:
    virtual void paintEvent(QPainter& painter);
private:
};

class GridTableCellPrimitiveAbstract : public EmbedGraphicPrimitive
{
public:
    GridTableCellPrimitiveAbstract(GridViewBase* view, GraphicPrimitive* parent,
        GridRowLayoutItem* rowLayoutItem, const GridColumn* column);
    const GridRow& gridRow() const;
    GridRowLayoutItem* rowLayoutItem() const { return m_rowLayoutItem; }
    void setRowLayoutItem(GridRowLayoutItem* rowLayoutItem) { m_rowLayoutItem = rowLayoutItem; }
    virtual void loadData() = 0;
    virtual void initEditorOption(GridEditorStyleOption& option) const = 0;
    void setDataDirty();
    int columnIndex() const;
    bool setNewPressedCellPrimitive(QMouseEvent* e, QPoint& newPos);
    GridViewBase* view() const;
    GridColumn* column() const;
protected:
    virtual void handler_mousePressEvent(const QPoint& point, QMouseEvent* e);
    virtual void handler_mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e);
    virtual void handler_mouseReleaseEvent(const QPoint& point, QMouseEvent* e);

    virtual void mousePressEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
    virtual void paintEvent(QPainter& painter);
protected:
    void paintViewItem(QPainter& painter, const GridEditorStyleOption& option);
    virtual void paintContent(QPainter& painter, GridEditorStyleOption& option) = 0;
    GridViewBase* m_view;
    const GridColumn* m_column;
    GridRowLayoutItem* m_rowLayoutItem;
    bool m_dataDirty;
    bool m_effectDataLoad;
    bool m_useEffect;
};

class CellMouseClickHandler
{
public:
    CellMouseClickHandler(GridViewBase* view, const GridRow& gridRow, int columnIndex);
    virtual ~CellMouseClickHandler();
    bool mousePress(QMouseEvent* e, bool select);
    bool mouseDblClick(QMouseEvent* e, bool select);
    void mouseRelease(QMouseEvent* e, bool select);
    bool isDblClicked() const;
    bool isPressed() const;
private:
    GridViewBase* m_view;
    GridPersistentRow* m_persistentRow;
    int m_columnIndex;
    bool m_isPressed;
    bool m_isDblClicked;
    bool m_focusByMousePress;
};

class GridTableCellPrimitive : public GridTableCellPrimitiveAbstract, public GridEditorSite
{
public:
    friend class GridDataRowPrimitive;
    friend class GridRowsLayoutEngine;
    friend class GridViewPrimitiveBase;
    friend class GridTableRowLayoutItem;
    friend class GridTableCellButtonGraphic;
    GridTableCellPrimitive(GridViewBase* view, GraphicPrimitive* parent,
        GridRowLayoutItem* rowLayoutItem, const GridColumn* column);
    virtual ~GridTableCellPrimitive();
    GridColumnHeaderItem* columnLayoutItem() const;
    void loadData() override;
    void initEditorOption(GridEditorStyleOption& option) const override;
    GridEditor* createEditor();
    void resetEditor();
    GridEditor* editor() const;
    void updateFont();
    void createButton(GridCellButtonInfo* info);
    void removeButtons();
    void updateButtonLayout();
    /* GridEditorSite */
    virtual void invalidate(bool fullyViewUpdate = false);
    virtual GridModelDataBinding* dataBinding() const;
    virtual QModelIndex modelIndex() const;
    virtual QWidget* parent() const;
    virtual QRect geometry() const;
    virtual bool isEnabled() const;
    virtual bool isSelected() const;
    virtual void initOption(GridEditorStyleOption* option);
    virtual void showHint(const QString& text) const;
    virtual void updateCursor(const QCursor& cursor);  
    virtual void linkActivated(const QString& anchor);
    virtual int extraLeftIndent() const;
protected:
    void handler_mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void handler_mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e) override;
    void handler_mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
protected:
    void keyPressEvent(QKeyEvent* e) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& point) override;
    void mouseOutEvent() override;
    void wheelEvent(const QPoint& point, QWheelEvent* e) override;
    void focusInEvent(QFocusEvent* e) override;
    void focusOutEvent(QFocusEvent* e) override;
    GridDragDropObject* createDragDropObject(const QPoint& pos) override;
    bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
protected:
    void paintBorder(QPainter& painter) override;
    void paintContent(QPainter& painter, GridEditorStyleOption& option) override;
    void timeoutEvent() override;
private:
    int m_extraLeftIndent;
    GridEditor* m_editor;
    EffectSettings m_effSettings;
    QList<GridTableCellButtonGraphic *> m_buttons;
};

class GridPreviewExpandButtonPrimitive : public GridShadeButtonPrimitive
{
public:
    GridPreviewExpandButtonPrimitive(GridTablePreviewRowPrimitive* parent);
    ~GridPreviewExpandButtonPrimitive() override;
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
    QPalette getButtonPalette() const override;
    void paintTexture(QPainter& painter, const QColor& accentColor, const QRect& rect) override;
private:
    GridTablePreviewRowPrimitive* m_previewGP;
};

class GridTablePreviewRowPrimitive : public GridTableCellPrimitiveAbstract
{
public:
    GridTablePreviewRowPrimitive(GridViewBase* view, GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    ~GridTablePreviewRowPrimitive() override;
    void loadData() override;
    void initEditorOption(GridEditorStyleOption& option) const override;
    void updateLayout() override;
    static int calculateSize(GridViewBase* view, const GridRow& gridRow, int borderSize);
    GridPreviewExpandButtonPrimitive* expandButton() const;
    bool isExpanded() const;
    void setExpanded(bool expanded);
protected:
    virtual void paintContent(QPainter& painter, GridEditorStyleOption& option);
    QPoint translateMouseToTextDocument(const QPoint& pos);
    virtual void mouseMoveEvent(const QPoint& point, QMouseEvent* e);
protected:
    virtual void handler_mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
private:
    GridPreviewExpandButtonPrimitive* m_expandButton;
    QTextDocument* m_textDocument;
    QRect m_textDocumentRect;
};

class GridSummaryRowPrimitive : public GridRowPrimitiveAbstract
{
    friend class GridRowsLayoutEngine;
    friend class GridTableRowLayoutItem;
    friend class GridTableView;
public:
    GridSummaryRowPrimitive(GraphicPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
    ~GridSummaryRowPrimitive() override;
 protected:
     void paintEvent(QPainter& painter) override;
 private:
};

class GridTableSummaryRowPrimitive : public GridSummaryRowPrimitive
{
public:
    GridTableSummaryRowPrimitive(GraphicPrimitive* parent, GridTableRowLayoutItem* row);
    virtual int scrollX() const;
    virtual int scrollY() const;
protected:
    virtual void paintEvent(QPainter& painter);
private:
};

class GridTableGroupBranchButton : public GraphicPrimitive
{
public:
    friend class GridGroupRowPrimitive;
    GridTableGroupBranchButton(GridGroupRowPrimitive* parent, GridRowLayoutItem* rowLayoutItem);
protected:
    virtual void paintEvent(QPainter& painter);
    virtual void mousePressEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
private:
    GridRowLayoutItem* m_rowLayoutItem;
};

class GridSummaryLayoutEngine
{
public:
    GridSummaryLayoutEngine(GridViewBase* view, GridRowLayoutItem* rowLayoutItem = Q_NULL);
    virtual ~GridSummaryLayoutEngine();
    void columnCreated(const GridColumn* column);
    void columnDestroying(const GridColumn* column);
    void updateSummaryCellsData();
    virtual void updateCellsLayout() = 0;
    bool isGroupRow() const;
    int getGroupingIndent();
    int getGroupRowIndent();
    GridViewBase* view() const;
    GridRowLayoutItem* rowLayoutItem() const;
    GraphicPrimitive* parentGP() const;
    void setParentPrimitive(GraphicPrimitive* parent);
    void paintBackgroud(QPainter& painter, const QPalette& palette, const QRect& rect);
    GridSummaryCellPrimitive* createSummaryCell(const GridColumn* column);
    bool needPaintGroupText() const;
protected:
    QHash<const GridColumn *, GridSummaryCellPrimitive *> m_summaryCells;
private:
    void destroySummaryCells();
    GridViewBase* m_view;
    GridRowLayoutItem* m_rowLayoutItem;
    GraphicPrimitive* m_parentGP;
};

class GridFooterSummaryPrimitive : public ScrollableGraphicPrimitive
{
public:
    GridFooterSummaryPrimitive(GraphicPrimitive* parent);
    virtual ~GridFooterSummaryPrimitive();
    GridSummaryLayoutEngine* layoutEngine() const;
    virtual int scrollX() const;
    virtual int scrollY() const;
protected:
    virtual void updateLayout();
    void resizeEvent(const QRect& rect);
    virtual void paintEvent(QPainter& painter);
    virtual QSize sizeHint();
protected:
    GridSummaryLayoutEngine* m_layoutEngine;
};

class GridTableSummaryLayoutEngine : public GridSummaryLayoutEngine
{
public:
    GridTableSummaryLayoutEngine(GridTableView* view, GridRowLayoutItem* row = Q_NULL);
    virtual ~GridTableSummaryLayoutEngine();
    virtual void updateCellsLayout();
};

class GridTableFooterSummaryPrimitive : public GridFooterSummaryPrimitive
{
public:
    GridTableFooterSummaryPrimitive(GridTableView* view, GraphicPrimitive* parent);
    virtual ~GridTableFooterSummaryPrimitive();
};

class GridCardSummaryLayoutEngine : public GridSummaryLayoutEngine
{
public:
    GridCardSummaryLayoutEngine(GridCardView* view, GridRowLayoutItem* row = Q_NULL);
    virtual ~GridCardSummaryLayoutEngine();
    virtual void updateCellsLayout();
};

class GridCardFooterSummaryPrimitive : public GridFooterSummaryPrimitive
{
public:
    GridCardFooterSummaryPrimitive(GridCardView* view, GraphicPrimitive* parent);
    virtual ~GridCardFooterSummaryPrimitive();
};

class GridSummaryCellPrimitive : public GraphicPrimitive
{
public:
    friend class GridTableSummaryLayoutEngine;
    friend class GridCardSummaryLayoutEngine;
    GridSummaryCellPrimitive(GridSummaryLayoutEngine* layoutEngine, const GridColumn* column);
    const GridColumn* tableColumn() const;
    void setDirtyData();
    virtual void setSummaryType(GridSummary::SummaryType type) = 0;
    const GridSummary::SummaryValue& getValue() const;
    const QString& getText() const;
    QColor getTextColor() const;
    QColor getBackgroundColor() const;
    QPen getPen() const;
protected:
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
    QString getFooterSummaryDisplayText() const;
    QString getGroupSummaryDisplayText() const;

    GridColumnHeaderItem* columnLayoutItem() const;
    virtual void mousePressEvent(const QPoint& pos, QMouseEvent* event);
    virtual void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseReleaseEvent(const QPoint& point, QMouseEvent* e);
    virtual void mouseMoveEvent(const QPoint& point, QMouseEvent* e);
    virtual void paintEvent(QPainter& painter);
    virtual void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* event);
    virtual void loadData() = 0;
    GridSummary::SummaryValue m_value;
    QString m_text;
    QColor m_textColor;
    QColor m_backgroundColor;
    Qt::Alignment m_textAlignment;
    GridSummaryLayoutEngine* m_layoutEngine;
private:
    const GridColumn* m_column;
    bool m_dirtyData;
    bool m_hasGroupText;
};

class GridTableGroupSummaryCellPrimitive : public GridSummaryCellPrimitive
{
public:
    GridTableGroupSummaryCellPrimitive(GridSummaryLayoutEngine* layoutEngine, const GridColumn* column);
    virtual void setSummaryType(GridSummary::SummaryType type);
    int rowIndex() const;
protected:
    virtual void loadData();
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
private:
};

class GridTableFooterSummaryCellGraphic : public GridSummaryCellPrimitive
{
public:
    GridTableFooterSummaryCellGraphic(GridSummaryLayoutEngine* layoutEngine, const GridColumn* column);
    virtual void setSummaryType(GridSummary::SummaryType type);
protected:
    virtual void loadData();
private:
};

class GridCellButtonInfo
{
public:
    GridCellButtonInfo(GridColumn* column,
        GridColumn::CellButtonIcon _buttonIcon, const QIcon& _icon,
        const QString& _title, const QString& _toolTip,
        Qtitan::ItemPosition _position, GridColumn::CellButtonActivatePolicy p, int w);
    GridColumn* dataColumn;
    GridColumn::CellButtonIcon buttonIcon;
    QIcon icon;
    QString title;
    QString toolTip;
    Qtitan::ItemPosition position;
    GridColumn::CellButtonActivatePolicy policy;
    int getButtonWidth();
private:
    const int buttonWidth;
};

class GridTableCellButtonGraphic : public GraphicPrimitive
{
public:
    friend class GridBase;
    friend class GridTableCellPrimitive;
    GridTableCellButtonGraphic(GridTableCellPrimitive* cell, GridCellButtonInfo* info);
    GridCellButtonInfo* info() const;
    bool setActivate(bool b, bool immediate);
    bool isActivate() const;
    int buttonWidth() const;
    GridTableCellPrimitive* cellGP() const;
protected:
    virtual void paintEvent(QPainter& painter);
    virtual void mouseMoveEvent(const QPoint& pos, QMouseEvent* event);
    virtual void mousePressEvent(const QPoint& pos, QMouseEvent* event);
    virtual void mouseReleaseEvent(const QPoint& pos, QMouseEvent* event);
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
    virtual void toolTipEvent(const QPoint& pos, QHelpEvent* e);
private:
    QIcon getIcon() const;
    GridTableCellPrimitive* m_cellGP;
    GridCellButtonInfo* m_info;
    bool m_activate;
    int m_buttonWidth;
    bool m_enabled;
};


class GridFieldChooserPanel : public ScrollableGraphicPrimitive
{
public:
    friend class GridFieldChooserPrimitive;
    friend class GridTableDragColumnObject;
    GridFieldChooserPanel(GridFieldChooserPrimitive* parent, GridFieldChooserProvider* provider);
    virtual void updateLayout();
    void columnsUpdated();
    QSize updateColumnViewLayout(const QSize& fieldChooserButtonSize);
    QFont getTitleFont();
    QFont getDescriptionFont();
    GridFieldChooserProvider* provider() const;
    GridFieldChooserPrimitive* fieldChooser() const;
protected:
    virtual void paintEvent(QPainter& painter);
    virtual bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object);
private:
    QHash<GridColumnBase *, GridTabColumnPrimitiveBase *> m_colGroups;
    GridFieldChooserProvider* m_provider;
    bool m_showEmptyMessage;
};

class GridWinShadowedPrimitive : public GraphicPrimitive
{
public:
    GridWinShadowedPrimitive(GraphicPrimitive* parent);
    void resizeEvent(const QRect& rect) override;
    QRect clipRect() const override;
    void setWinVisible(bool visible);
protected:
    int shadowSize() const;
    virtual void paintBackground(QPainter& painter) = 0;
    void paintEvent(QPainter& painter) override;
    void paintBorder(QPainter& painter) override;
};

class GridCheckBoxPrimitive : public EmbedGraphicPrimitive
{
public:
    GridCheckBoxPrimitive(GraphicPrimitive* parent, bool nativeStyleUsed = true);
    virtual ~GridCheckBoxPrimitive();
    void setText(const QString& text);
    void setChecked(bool checked);
    bool isChecked() const;
    void setFont(const QFont& font);
    void setNativeStyle(bool native);
protected:
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
};

class GridFieldChooserCloseButtonPrimitive : public GridCloseButtonPrimitive
{
public:
    GridFieldChooserCloseButtonPrimitive(GraphicPrimitive* parent);
protected:
    void doClick(QMouseEvent* e) override;
private:
};

class GridFieldChooserPrimitive : public GridWinShadowedPrimitive
{
public:
    GridFieldChooserPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    GridViewBase* view() const;
    void columnsUpdated();
    virtual void updateLayout();
    virtual QSize sizeHint();
    void updateSizeHint();
    void showDropTargetArea(bool show);
    bool isVisualOrderControlEnabled() const;
    void setVisualOrderControlEnabled(bool enabled);
    int getPanelIndent() const;
    bool isFieldChooserVisible() const;
    void setFieldChooserVisible(bool visible);
protected:
    void paintBackground(QPainter& painter) override;
    void paintEvent(QPainter& painter) override;
    GridViewBase* m_view;
    GridFieldChooserCloseButtonPrimitive* m_closeButton;
    GridFieldChooserPanel* m_panel0;
    GridFieldChooserPanel* m_panel1;
    QSize m_sizeHint;
    bool m_paintSelected;
    bool m_visualOrderControlEnabled;
};

class GridGroupPanelPrimitive: public GraphicPrimitive
{
public:
    GridGroupPanelPrimitive(GraphicPrimitive* parent, GridViewBase* view);
    ~GridGroupPanelPrimitive() override;
    GridViewBase* view() const;
    void insertColumn(int groupIndex, GridColumnBase* columnBase);
    void removeColumnAt(int groupIndex);
    void moveColumn(int oldGroupIndex, int groupIndex);
    GridTabColumnPrimitive* getGraphicPrimitiveForColumn(GridColumnBase* columnBase);
    GridFieldChooserPrimitive* fieldChooser() const;
    GridGroupPanelToolButton* fieldChooserButton() const;
    void addToolWidget(QWidget* widget);
    void updateFieldChooserLayout();
protected:
    virtual void paintEvent(QPainter& painter);
    virtual bool startDragEvent(const QPoint& p);
    virtual bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object);
    virtual void updateLayout();
    virtual QSize sizeHint();
    virtual void resizeEvent(const QRect& rect);
private:
    GridViewBase* m_view;
    QList<GridTabColumnPrimitive *> m_columnsGPs;
    GridFieldChooserPrimitive* m_fieldChooser;
    QList<QWidget*> m_toolButtons;
    QSize m_sizeHint;
    int m_columsOffset;
    int m_buttonsOffset;

    friend class GridViewOptions;
    friend class GridTableDragColumnObject;
    friend class GridTableView;
    friend class GridTableColumn;
    friend class GridViewPrimitiveBase;
};

class GridFindPanelWidget;
class GridFindPanelPrimitive : public QObject, public EmbedGraphicPrimitive
{
    Q_OBJECT
public:
    friend class FindFilterCondition;
    GridFindPanelPrimitive(GraphicPrimitive* parent, GridViewBase* view);
    virtual ~GridFindPanelPrimitive();
    bool isPanelVisible() const;
    void setPanelVisible(bool visible, bool cancel);
    const QString& selectedText() const;
    void setSelectedText(const QString& text);
    Qt::CaseSensitivity selectedCaseSensitivity() const;
    void setSelectedCaseSensitivity(Qt::CaseSensitivity caseSensitivity);
    bool hasEditFocus() const;
    void updateOptions();
    void setFilterActive(bool active);
    bool isFilterActive() const;
    bool hasSelectedText(GridModelDataBinding* dataBinding);
    void find(const QString& text, Qt::CaseSensitivity caseSensitivity, bool filter);
    void findClear();
protected:
    void paintEvent(QPainter& painter) override;
    QSize sizeHint() override;
    void resizeEvent(const QRect& rect) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    int sizeHintForHeight();
    void creatColumnOrderList();
    void findNext(const QString& text, bool forward);
    bool getNextCell(int& rowIndex, int& columnOrGroupOrderIndex, bool forward);
    int getColumnOrderListIndex(int columnViewIndex);
    bool checkValue(GridColumn* column, const QVariant& value);
    GridColumn* getOrderColumn(const GridRow& gridRow, int columnOrGroupOrderIndex) const;
    int checkColumnOrderIndex(const GridRow& gridRow, int columnOrGroupOrderIndex) const;
private Q_SLOTS:
    void updateLayoutTimeout();
    void caseSensitiveClicked(bool checked);
    void filterClicked(bool checked);
    void textChanged(const QString& text);
public Q_SLOTS:
    void backClicked();
    void forwardClicked();
private:
    GridViewBase* m_view;
    QString m_selectedText;
    GridFindPanelWidget* m_panelWidget;
    GridCloseButtonPrimitive* m_closeButton;
    bool m_panelVisible;
    QTimer* m_effectTimer;
    QTime m_effectStartTime;
    int m_effectDuration;
    int m_effectHeight;
    QVector<GridColumn *> m_columnOrderList;
    QVector<GridColumn *> m_groupOrderList;
    QSet<GridModelDataBinding*> m_columnCheckList;
    GridPersistentRow m_oldRow;
    Qt::CaseSensitivity m_caseSensitivity;
};

class FindFilterCondition : public GridFilterCondition
{
public:
    FindFilterCondition(GridFilter* filter, GridFindPanelPrimitive* panel);
    bool isTrue(const QModelIndex& index) override;
    GridFilterCondition* clone() const override;
    QString createPresentation() const override;
    int conditionCount() const override;
public:
private:
    GridFindPanelPrimitive* m_panel;
};

class GridFilterPanelPrimitive: public QObject, public GraphicPrimitive
{
    Q_OBJECT
public:
    GridFilterPanelPrimitive(GraphicPrimitive* parent, GridViewBase* view);
    virtual ~GridFilterPanelPrimitive();
    void setFilterText(const QString& text);
    void setFilterChecked(bool checked);
    void setFilterStatus(int rowCount, int filteredRowCount, int conditionCount);
    virtual QSize sizeHint();
    virtual void updateLayout();
    void setHistoryWindowVisible(bool visible);
    void updateHistoryPopupLayout();
protected:
    void createPanel();
    virtual void paintEvent(QPainter& painter);
    virtual void mouseOverEvent(const QPoint& pos);
    virtual void mouseOutEvent();
    void resizeEvent(const QRect& rect);
    public Q_SLOTS:
    void checkFilterActive(bool checked);
    void filterTextClicked();
    void closeFilterClicked();
    void autoHideClicked();
    void editFilterClicked();
private:
    GridViewBase* m_view;
    GridCheckBoxPrimitive* m_activeCheckBox;
    GridShadeButtonPrimitive* m_textButton;
    GridPinButtonPrimitive* m_autoHideButton;
    GridPushButtonPrimitive* m_filterEditorButton;
    GridCloseButtonPrimitive* m_closeButton;
    QString m_statusText;
    FilterHistoryPopupPrimitive* m_historyPopup;
};

class GridTableColumnFilterButton: public GraphicPrimitive
{
public:
    GridTableColumnFilterButton(GridColumn* column, GraphicPrimitive* parent);
    GridColumn* column() const { return m_column; }
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
private:
    GridColumn* m_column;
};

class GridTableColumnMenuButton : public GraphicPrimitive
{
public:
    GridTableColumnMenuButton(GridColumnBase* column, GraphicPrimitive* parent);
protected:
    void paintEvent(QPainter& painter) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
private:
    GridColumnBase* m_column;
};

class GridColumnPrimitive : public GridColumnPrimitiveBase
{
    friend class GridBase;
    friend class GridTabColumnPrimitive;
    friend class DragColumnWidget;
public:
    GridColumnPrimitive(GraphicPrimitive* parent, GridColumnBase* column);
    virtual ~GridColumnPrimitive();
    GridViewBase* view() const;
    GridColumnBase* column() const;
    void updateHTMLDocument();
    QPoint translateMouseToTextDocument(const QPoint& pos);
    QFont getFont() const;
    void createEditorGraphic();
    void deleteEditorGraphic();
    virtual GridColumnEditorPrimitive* editorGraphic() const;
    virtual void updateLayout();
    virtual QSize sizeHint();
    virtual void doClick(QMouseEvent* e);

    virtual ColumnMovePosition getMovePositionByPoint(const QPoint& point, bool canRowChange = true) const;
    static void paint_column_header_background(GridBase* grid, GridColumnPrimitive* columnPrimitive, QPainter* painter,
        const QStyleOptionHeader& option, const QColor& decorColor);
    static void paint_column_header_contents(GridBase* grid, GridColumnPrimitive* columnPrimitive, QPainter* painter, const QStyleOptionHeader& option,
        Qt::TextElideMode textElideMode, bool drawEditor, int leftTextIndent, int rightTextIndent, double scaleFactor);
    static bool checkFilterButtonVisible(const GridColumnBase* columnBase);
    static bool checkMenuButtonVisible(const GridColumnBase* columnBase);
protected:
    virtual bool isCheckBoxVisible() const;
    virtual bool isMenuButtonVisible() const;
    virtual bool isFilterButtonVisible() const;

    void createFilterButton();
    void createMenuButton();
    void createCheckBoxButton();
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
    void initStyleOption(QStyleOptionHeader& styleOption) override;
    void paintColumnHeader(QPainter& painter, QStyleOptionHeader& styleOption) override;
    void paintContent(QPainter& painter, QStyleOptionHeader& styleOption) override;
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
    bool checkDragDropEvent(const QPoint& pos, GridDragDropObject* object) override;
protected:
    GridColumnEditorPrimitive* m_columnEditorGP;
    GridTableColumnFilterButton* m_filterButtonGP;
    GridTableColumnMenuButton* m_menuGP;
    GridCheckBoxPrimitive* m_checkBoxGP;
    GridColumnBase* m_column;
    QTextDocument* m_textDocument;
    QRect m_textDocumentRect;
};

class GridTableColumnPrimitive: public GridColumnPrimitive
{
public:
    friend class GridTableRowLayoutItem;
    GridTableColumnPrimitive(GraphicPrimitive* parent, GridColumnBase* column);
    virtual ~GridTableColumnPrimitive();
    GridColumnBase* column() const;
    GridTableView* view() const;
    void updateFixed();
    QSize calculateColumnBestSizeHint(Qtitan::BestFitMode mode);
protected:
    bool isCheckBoxVisible() const override;
    bool isMenuButtonVisible() const override;
    bool isFilterButtonVisible() const override;

    void mouseOverEvent(const QPoint& pos) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* e) override;
    GridDragDropObject* createDragDropObject(const QPoint& point) override;
    bool getResizeDragDropParams(const QPoint& point, GridColumnBase*& column, Qt::Orientation& orient);
};

class GridCardColumnPrimitive : public GridColumnPrimitive
{
public:
    GridCardColumnPrimitive(GridDataRowPrimitive* parent, GridColumn* column);
    ~GridCardColumnPrimitive() override;
    GridCardColumn* column() const;
    GridCardView* view() const;
    ColumnMovePosition getMovePositionByPoint(const QPoint& point, bool canRowChange = true) const override;
    void doClick(QMouseEvent* e) override;
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
};

class GridTableBandPrimitive : public GridTableColumnPrimitive
{
public:
    GridTableBandPrimitive(GraphicPrimitive* parent, GridTableBand* band);
    ~GridTableBandPrimitive() override;
    GridBandedTableView* view() const;
protected:
    void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* e) override;
};

class GridTableColumnFrozenPlaceButtonGraphic: public GraphicPrimitive
{
public:
    GridTableColumnFrozenPlaceButtonGraphic(GraphicPrimitive* parentGraphic, GridViewBase* view);
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
private:
    GridViewBase* m_view;
};

class GridTableQuickSelectButtonPrimitive: public GraphicPrimitive
{
public:
    GridTableQuickSelectButtonPrimitive(GraphicPrimitive* parent, GridViewBase* view, GridRowLayoutItem* rowLayoutItem);
    QSize sizeHint() override;
protected:
    void paintEvent(QPainter& painter) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
private:
    GridViewBase* m_view;
    GridRowLayoutItem* m_rowLayoutItem;
};

class GridColumnQuickButtonPrimitive: public GraphicPrimitive
{
public:
    GridColumnQuickButtonPrimitive(GridTableHeaderPanelPrimitive* parent, GridFieldChooserProvider* provider, bool bands);
    ~GridColumnQuickButtonPrimitive() override;
    void setDropDownCount(int count);
    void updateLayout() override;
    QSize sizeHint() override;
    QSize quickRowButtonSizeHint(const GridRow& gridRow);
    GridColumnsQuickCustomization* popup() const;
    GridTableView* view() const;
    void showCustomization(const QPoint& pos);
protected:
    void paintEvent(QPainter& painter) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
    void toolTipEvent(const QPoint& pos, QHelpEvent* e) override;
private:
    int buttonSize() const;
    GridColumnsQuickCustomization* m_popup;
    GridTableColumnFrozenPlaceButtonGraphic* m_frozenPlaceButtonGP;
    GridTableQuickSelectButtonPrimitive* m_quickSelectGP;
    bool m_bands;
};

class GridTableViewFixedSeparatorPrimitive : public GraphicPrimitive
{
public:
    GridTableViewFixedSeparatorPrimitive(GridTableView* view);
protected:
    void paintEvent(QPainter& painter) override;
private:
    GridTableView* m_view;
};

class GridColumnCustomizationBar;

class GridColumnsQuickCustomization: public QWidget
{
    Q_OBJECT
public:
    friend class GridColumnQuickButtonPrimitive;
    GridColumnsQuickCustomization(GridFieldChooserProvider* provider);
    void columnCreated(GridColumnBase* column);
    void columnDestroying(GridColumnBase* column);
protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    bool event(QEvent* e) override;
    void updateLayout();
private:
    GridFieldChooserProvider* m_provider;
    GridColumnCustomizationBar* m_bar;
private Q_SLOTS:
    void columnBoxClicked(bool checked);
    void selectClicked();
    void unselectClicked();
};

class GridBandedTableHeaderPanelPrimitive: public GridTableHeaderPanelPrimitive
{
public:
    friend class GridBandedTableView;
    friend class GridBandedTableViewOptions;
    friend class GridTableBandPrimitive;
    GridBandedTableHeaderPanelPrimitive(GridViewBase* view, GraphicPrimitive* parent);
    ~GridBandedTableHeaderPanelPrimitive() override;
    GridColumnQuickButtonPrimitive* quickBandButton() const;
    GridTableBandPrimitive* createBandGP(GridTableBand* columnBase);
    void columnCreated(GridColumnBase* column) override;
    void columnDestroying(GridColumnBase* column) override;
    GridTableColumnPrimitive* getPrimitiveByColumn(const GridColumnBase* columnBase) override;
    QSize updateColumnsLayout() override;
    void updateQuickButtonLayout() override;
    void setQuickButtonFixed(bool horizontal, bool fixed) override;
protected:
private:
    GridBandedTableView* m_bandedView;
    GridColumnQuickButtonPrimitive* m_quickBandButton;
    QHash<const GridTableBand *, GridTableBandPrimitive *> m_bandGPsHash;
    QMap<int, QSize> m_bandItemSizes;
};

class GridViewSelectionHandler
{
public:
    GridViewSelectionHandler(GridViewBase* view);
    const Qt::KeyboardModifiers& keyboardModifiers() const;
    void setKeyboardModifiers(Qt::KeyboardModifiers modifiers);
    GridEditor::ActivationPolicyFlag activationPolicy() const;
    void setActivationPolicy(GridEditor::ActivationPolicyFlag policy);
    void updateSelection(int rowIndex, int columnIndex, bool focusChanged);
    bool keepSelected() const;
    void setKeepSelected(bool keepSelected);
    bool isSelected(const GridRow& gridRow, int columnIndex);
private:
    GridViewBase* m_view;
    Qt::KeyboardModifiers m_keyboardModifiers;
    GridEditor::ActivationPolicyFlag m_activationPolicy;
    int m_shiftColumnIndex;
    int m_shiftRowIndex;
    bool m_shiftSelect;
    bool m_keepSelected;
};

bool qtn_is_next_summary(const GridRow& gridRow);

QTITAN_END_NAMESPACE

#endif //QTN_GRIDTABLEVIEWPRIVATE_H


