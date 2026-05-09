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

#ifndef QTN_GRIDVIEWGRAPTHICS_H
#define QTN_GRIDVIEWGRAPTHICS_H

#include <QTimer>
#include <QPixmapCache>
#include <QTypeInfo>
#include "QtnGridGraphics.h"
#include "QtnGridTableViewPrivate.h"
#include "QtnGridCardView.h"

QTITAN_BEGIN_NAMESPACE


class GridViewport : public GraphicControl
{
public:
    GridViewport(QWidget* parent);
    void setView(GridViewBase* view);
    GridViewBase* view() const;
    static GridViewport* get(const GridBase* grid);
protected:
    void paintEvent(QPaintEvent*) override;
    GridNativeDragObject* createNativeDragDropObject(const QPoint& pos) override;
    bool isPaintLocked() const override;
private:
    GridViewBase* m_view;
    friend class GridBase;
    friend class GridColumnPrimitiveBase;
};

class GridTableDragColumnObject;
class GridFloatToolWidget : public QWidget
{
public:
    GridFloatToolWidget(QWidget* parent);
};

class DragColumnWidget : public GridFloatToolWidget
{
public:
    DragColumnWidget(QWidget* parent, GridColumnBase* columnBase, const QSize& size);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    GridColumnBase* m_columnBase;
};

class ColumnArrowWidget: public GridFloatToolWidget
{
public:
    ColumnArrowWidget(QWidget* parent, const QColor& shadeColor, ColumnMovePosition position);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QImage m_arrow;
};

class GridViewLayoutItemPrimitive : public GraphicPrimitive
{
public:
    GridViewLayoutItemPrimitive(GraphicPrimitive* parent);
    virtual void updateLayout();
    virtual QSize sizeHint();
    virtual void updateChildren();
};

class GridViewColumnsPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewColumnsPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
};

class GridViewHeaderPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewHeaderPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
protected:
    virtual void paintEvent(QPainter& painter);
};

class GridViewFooterPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewFooterPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
    void mouseOverEvent(const QPoint& pos);
    void mouseOutEvent();
    virtual void resizeEvent(const QRect& rect);
protected:
    virtual void paintEvent(QPainter& painter);
};

class GridViewTopRowsPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewTopRowsPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
};

class GridViewBottomRowsPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewBottomRowsPrimitive(GraphicPrimitive* parent);
    virtual QSize sizeHint();
};

class GridViewCentralRowsPrimitive : public GridViewLayoutItemPrimitive
{
public:
    GridViewCentralRowsPrimitive(GraphicPrimitive* parent);
    virtual void updateLayout();
    virtual void updateChildren();
protected:
};

class GridViewLayoutPrimitive : public QObject, public ScrollableGraphicPrimitive
{
    Q_OBJECT
public:
    GridViewLayoutPrimitive(GraphicControl* control);
    virtual void updateLayout();
    virtual void resizeEvent(const QRect& rect);
    Qt::Orientation viewOrientation() const;
    void setViewOrientation(Qt::Orientation orientation);
    bool isFooterAutoHide() const;
    void setFooterAutoHide(bool autoHide);
    void showFooter();
    void hideFooter();
    GridViewHeaderPrimitive* header() const { return m_headerPrimitive; }
    GridViewFooterPrimitive* footer() const { return m_footerPrimitive; }
    GridViewColumnsPrimitive* columns() const { return m_columnsPrimitive; }
    GridViewCentralRowsPrimitive* central() const { return m_centralRowsPrimitive; }
    GridViewTopRowsPrimitive* topRows() const { return m_topRowsPrimitive;  }
    GridViewBottomRowsPrimitive* bottomRows() const { return m_bottomRowsPrimitive; }
public:
    virtual void paintHeaderBackground(QPainter& painter, const QRect& rect) = 0;
protected:
    int m_footerTop;
    int m_footerBottomHeight;
private:
    void updateFooterAutoHideRect(bool repaint);
    GridViewHeaderPrimitive* m_headerPrimitive;
    GridViewColumnsPrimitive* m_columnsPrimitive;
    GridViewFooterPrimitive* m_footerPrimitive;
    GridViewTopRowsPrimitive* m_topRowsPrimitive;
    GridViewBottomRowsPrimitive* m_bottomRowsPrimitive;
    GridViewCentralRowsPrimitive* m_centralRowsPrimitive;
    Qt::Orientation m_viewOrientation;
    bool m_footerAutoHide;
    QTimer* m_footerUpdateTimer;
    bool m_footerVisible;
    int m_effectDuration;
    QTime m_effectStartTime;
private Q_SLOTS:
    void footerUpdateTimeout();
};

struct GridRowScrollInfo
{
    int height;
    int scrollOffset;
};


class GridViewPrimitiveBase : public GridViewLayoutPrimitive
{
    Q_OBJECT
public:
    typedef quint16 PixelSize;
    typedef QVector<PixelSize> AutoHeightInfo;
    GridViewPrimitiveBase(GraphicControl* control);
    virtual ~GridViewPrimitiveBase();
    GridViewBase* view() const;
    QSize sizeHint();
    GridFindPanelPrimitive* findPanel() const;
    GridGroupPanelPrimitive* groupingPanel() const;
    GridFilterPanelPrimitive* filterPanel() const;
    GridFieldChooserPrimitive* fieldChooser() const;
    GridRowsPrimitiveAbstract* rowsPanel() const;
    GridFooterSummaryPrimitive* summaryPanel() const;
    GridColumnHeaderLayout* headerLayout() const;
    GridRowsLayoutEngine* rowsLayoutEngine() const;
    virtual void init(GridViewBase* view);
    virtual void updateLayout();
    QRect columnsRect() const;
    QSize centralAreaSize() const;
    QRect rowsScrollAreaRect() const;
    void updateZooming();
    void startZooming();
    QTimer* updateTimer() const { return m_updateTimer; }
    virtual void columnCreated(GridColumnBase* columnBase);
    virtual void columnDestroying(GridColumnBase* columnBase);
    virtual void columnChanged(GridColumnBase* columnBase) = 0;
    virtual void columnEditorChanged(GridColumnBase* columnBase, GridColumnEditor* editor) = 0;
    virtual void columnVisibleChanged(GridColumnBase* columnBase, bool visible) = 0;
    virtual void columnSizeChanged(GridColumnBase* columnBase) = 0;
    virtual int getVisualIndex(const GridColumnBase* columnBase) const;
    virtual void setVisualIndex(const GridColumnBase* columnBase, int visualIndex);

    virtual int getViewWidth() const = 0;
    virtual int getViewHeight() const = 0;
    virtual int getRowHeaderIndent() const = 0;

    virtual int leftFixedIndent() const = 0;
    virtual int rightFixedIndent() const = 0;
    virtual GridNativeDragObject* createNativeDragDropObject(const QPoint& pos) = 0;
    virtual bool compareColumnOrder(GridColumn* c1, GridColumn* c2) = 0;
    virtual void calculateGridRowAutoHeight(const GridRow& gridRow, PixelSize* heights) const = 0;
    virtual int calculateLineCountInRow() const = 0;
    virtual GridTableDragColumnObject* createDragDropColumnObject(GridColumnBase* column,
        const QPoint& point, GraphicPrimitive* graphic) = 0;

    virtual int calculateGridRowLength(const GridRow& gridRow, bool groupSummary) const;
    virtual int calculateGridSummaryRowLength(const GridRow& gridRow) const = 0;
    virtual int calculateNewRowLength() = 0;
    virtual void setColumnMask(const QRect& maskRect);
    virtual void calcColumnsScreenScrollRect(QRect& scrollRect) const;
    virtual void calcRowsScreenScrollRect(QRect& scrollRect) const;
    virtual QSize calculateColumnBestSizeHint(const GridColumnBase* column, Qtitan::BestFitMode mode) = 0;
    int getModelHeight();
    int getRowGroupIndent(const GridRow& gridRow = GridRow()) const;
    int calculateNextPageRowIndex(int rowIndex, bool up, int* offsetPos = Q_NULL);
    void setGridRowCustomSize(const GridRow& gridRow, int size);
    int getGridRowCustomSize(const GridRow& gridRow) const;
    int getGridRowAutoHeight(const GridRow& gridRow) const;
    void resetAutoHeightMode();
    int lineCountInRow() const;
    const AutoHeightInfo& autoHeightInfo() const;
    int rowSplitterSize() const;
    void updateRows(bool forceUpdateLayout = false);
    virtual int alignGridRowIndex(int rowIndex, int* itemsCount = Q_NULL) const;
    virtual bool alternatingRowColors(const GridRow& gridRow) const;
    bool iterateToNextLine(int rowIndex, bool back, int& out_nextRowIndex, int& out_rowLength, int& out_itemsCount) const;
    //auto-scroll functions
    void checkAutoScrollToCursor(const QPoint& cursorPos);
    bool isAutoScrollActive() const;
    int getRowScrollPos(int rowIndex);
    void setRowScrollPos(int rowIndex, int pos);
    void setPreviewRowExpanded(const GridRow& row, bool expanded);
    bool isPreviewRowExpanded(const GridRow& row) const;
    void updateCustomValuesCache(bool clearAll);
    bool buildColumnFilters();
    void destroyColumnFilters();
#ifndef QTITAN_NO_PRINTSUPPORT
    void print(QPrinter* printer);
protected:
    struct PrinterColumnLayoutItem
    {
        int offset;
    };
    void printPage(GridRowsLayoutEngine* rowsLayout, const int rowsHeight, QPainter& painter, QPrinter* printer,
        const bool header, const bool footer, QList<PrinterColumnLayoutItem>& items, bool& isLastRowPrinted, bool& isFooterPrinted);
    /*! \internal */
    virtual bool printHeader(QPainter& painter, int& pageLength, int& itemIndex);
#endif
protected:
    virtual GridRowsPrimitiveAbstract* createRowsGraphic(GraphicPrimitive* parent) = 0;
    virtual GridFooterSummaryPrimitive* createFooterSummaryPanel(GraphicPrimitive* parent) = 0;

    virtual void paintBorder(QPainter& painter);
    virtual void updateScrollBars();
    virtual bool checkColumnsScrollBar(int& rangeMin, int& rangeMax, int& page, int& singleStep) = 0;
    virtual bool checkRowsScrollBar(int& rangeMin, int& rangeMax, int& page, int& singleStep);

    int calculateViewLengthInPixels();
    virtual int calculateRowIndexByScrollPos(int& offset);
    virtual void scrollXEvent(int position);
    virtual void scrollYEvent(int position);
    virtual void paintHeaderBackground(QPainter& painter, const QRect& rect);
    void setColumnsScrollBarRange(int rangeMin, int rangeMax, int page, int singleStep);
    bool setColumnsScrollBarVisible(bool visible);
    void setRowsScrollBarRange(int rangeMin, int rangeMax, int page, int singleStep);
    bool setRowsScrollBarVisible(bool visible);
    virtual void keyPressEvent(QKeyEvent* e);
    virtual void showContextMenuEvent(const QPoint& pos, QContextMenuEvent* event);
    virtual void wheelEvent(const QPoint& pos, QWheelEvent* event);
    virtual void paintEvent(QPainter& painter);
protected:
    void setScrollAreaClipping();
    void doScrollRows();
    const QVariant& getRowCustomValue(const GridRow& row, int key) const;
    void setRowCustomValue(const GridRow& row, int key, const QVariant& value);
    GridViewBase* m_view;
    GridFindPanelPrimitive* m_findPanel;
    GridGroupPanelPrimitive* m_groupingPanel;
    GridRowsPrimitiveAbstract* m_rowsPanel;
    GridFilterPanelPrimitive* m_filterPanel;
    GridFooterSummaryPrimitive* m_summaryPanel;
    GridColumnHeaderLayout* m_headerLayout;
    GridZoomIndicatorPrimitive* m_zoomIndicator;
    QTimer* m_updateTimer;
    QTimer* m_autoScrollTimer;
    QCursor m_autoScrollCursor;
    bool m_autoScrollActive;

    //Data for "scroll by pixels" and "row auto height" features.
    int m_viewLengthInPixels;
    int m_lineCountInRow;
    AutoHeightInfo m_linesInRowLengthCache;
    QVector<int> m_rowScrollCache;
    QHash<QModelIndex, GridPersistentRow*> m_rowValuesCache;
public Q_SLOTS:
    void updateRowsScrollTimeout();
    void autoScrollToCursorTimeout();
    void fieldChooserButtonClicked();
    void filterButtonClicked();
    void findButtonClicked();
};

class GridTableViewPrimitive : public GridViewPrimitiveBase
{
    Q_OBJECT
public:
    GridTableViewPrimitive(GraphicControl* control);
    ~GridTableViewPrimitive() override;
    GridTableHeaderPanelPrimitive* headerPanel() const;
    void init(GridViewBase* view) override;
    GridTableView* view() const;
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
    void setColumnMask(const QRect& maskRect) override;
    void calcColumnsScreenScrollRect(QRect& scrollRect) const override;
    void calcRowsScreenScrollRect(QRect& scrollRect) const override;
    QSize calculateColumnBestSizeHint(const GridColumnBase* column, Qtitan::BestFitMode mode) override;
    void columnChanged(GridColumnBase* column) override;
    void columnEditorChanged(GridColumnBase* column, GridColumnEditor* editor) override;
    void columnVisibleChanged(GridColumnBase* columnBase, bool visible) override;
    void columnSizeChanged(GridColumnBase* columnBase) override;
protected:
    virtual GridTableHeaderPanelPrimitive* createHeaderPanel(GraphicPrimitive* parent);
    GridRowsPrimitiveAbstract* createRowsGraphic(GraphicPrimitive* parent) override;
    GridFooterSummaryPrimitive* createFooterSummaryPanel(GraphicPrimitive* parent) override;
    void updateScrollBars() override;
    bool checkColumnsScrollBar(int& rangeMin, int& rangeMax, int& page, int& singleStep) override;
#ifndef QTITAN_NO_PRINTSUPPORT
    bool printHeader(QPainter& painter, int& pageLength, int& itemIndex) override;
#endif
private:
    GridTableHeaderPanelPrimitive* m_headerPanel;
    GridTableViewFixedSeparatorPrimitive* m_fixedSeparator;
};

class GridBandedTableViewPrimitive : public GridTableViewPrimitive
{
public:
    GridBandedTableViewPrimitive(GraphicControl* control);
    void columnVisibleChanged(GridColumnBase* columnBase, bool visible) override;
    GridTableDragColumnObject* createDragDropColumnObject(GridColumnBase* column,
        const QPoint& point, GraphicPrimitive* graphic) override;
    GridBandedTableView* view() const;
protected:
    GridTableHeaderPanelPrimitive* createHeaderPanel(GraphicPrimitive* parent) override;
#ifndef QTITAN_NO_PRINTSUPPORT
    bool printHeader(QPainter& painter, int& pageLength, int& itemIndex) override;
    bool printBandHeader(QPainter& painter, int& pageLength, const int origPageLength, GridTableBand* band, GridBandedTableColumn*& startColumn);
#endif
};


class GridColumnEditorPrimitive : public EmbedGraphicPrimitive
{
public:
    friend class GridColumnPrimitive;
    GridColumnEditorPrimitive(GridColumnPrimitive* parent, GridColumnBase* column);
    ~GridColumnEditorPrimitive() override;
protected:
    void mousePressEvent(const QPoint& pos, QMouseEvent* e) override;
    void mouseReleaseEvent(const QPoint& pos, QMouseEvent* e) override;
    void mouseOverEvent(const QPoint& pos) override;
    void mouseOutEvent() override;
private:
    GridColumnBase* m_column;
};

inline bool qtn_is_row_selection_policy(GridViewBase* view)
{
    return (view->options().selectionPolicy() == GridViewOptions::RowSelection ||
        view->options().selectionPolicy() == GridViewOptions::MultiRowSelection);
}

extern void qtn_get_cell_border_lines(GridViewBase* view, int& borderRight, int& borderBottom, bool& _2d);
extern int qtn_get_group_height(int depth, GridBase* grid, const GridViewOptions& options);
extern QFont qtn_get_group_font(int depth, const GridViewOptions& options);
extern int qtn_get_cell_width(GridBase* grid, const GridViewOptions& options);
extern int qtn_get_cell_height(GridBase* grid, const GridViewOptions& options);
extern int qtn_get_summary_cell_height(GridBase* grid, const GridViewOptions& options, bool groupRow);
extern ColumnMovePosition qtn_get_column_layout_zone(const GraphicPrimitive* gp, const QPoint& point, Qt::Orientation viewOrientation, bool canRowChange);
extern ColumnMovePosition qtn_get_cell_layout_zone(const GridTableCellPrimitive* gp, const QPoint& point, Qt::Orientation viewOrientation, bool rowOnly);
extern QPixmap qtn_theme_icon(GridThemeManager::IconKind kind, const QSize& size, GridBase* grid);
extern QSize qtn_get_column_sizeHint(const QWidget* widget, const GridColumnBase* column, const QFont& font, double scaleFactor,
    const QString& text = QLatin1String("Ag"), QTextDocument* document = Q_NULL);
extern void qtn_init_editor_option(GridViewBase* view, GridEditorStyleOption* option, GridModelDataBinding* dataBinding,
    const GridRow& gridRow, int columnIndex, bool isNewRow, bool isSelected, bool isEnabled,
    bool isFocused, bool underMouse, const QRect& boundedRect, Qt::Alignment alignment);
extern GridTableCellPrimitive* qtn_query_cell_primitive(GraphicPrimitive* primitive);
extern GridColumnPrimitive* qtn_query_column_primitive(GraphicPrimitive* primitive);
extern GridTableCellPrimitiveAbstract* qtn_query_cell_abstract_primitive(GraphicPrimitive* primitive);
extern GridTabColumnPrimitiveBase* qtn_query_tab_column_primitive(GraphicPrimitive* primitive);
extern bool qtn_tree_view(GridViewBase* view);


#if 0
class QTITAN_EXPORT GridWindow : public GraphicControl
{
public:
    GridWindow(GridViewBase* view);
    GridViewPrimitive* layout() { return m_viewPrimitive; }
private:
    GridViewPrimitive* m_viewPrimitive;
};
#endif

QTITAN_END_NAMESPACE

Q_DECLARE_TYPEINFO(GridRowScrollInfo, Q_PRIMITIVE_TYPE);

#endif //QTN_GRIDVIEWGRAPTHICS_H
