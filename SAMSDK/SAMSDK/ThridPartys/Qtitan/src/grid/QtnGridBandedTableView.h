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

#ifndef QTN_GRIDBANDEDTABLEVIEW_H
#define QTN_GRIDBANDEDTABLEVIEW_H

#include "QtnGridBase.h"
#include "QtnGridTableView.h"

QTITAN_BEGIN_NAMESPACE

class GridBandedTableView;
class GridTableBand;
class GridBandedTableColumn;
class GridBandedTableViewOptions;

typedef QList<GridTableBand *> GridTableBands;
typedef QList<GridBandedTableColumn *> GridBandedTableColumns;

class QTITAN_EXPORT GridBandedTableView: public GridTableView
{
    Q_OBJECT
public:
    GridBandedTableColumn* addColumn(const QString& modelColumnName, const QString& caption = QString());
    GridBandedTableColumn* addColumn(int modelColumn, const QString& caption = QString());
    GridTableBand* addBand(const QString& caption);
    int bandCount() const;
    GridTableBand* getBand(int index) const;
    void removeBand(int index);
    void removeBands();
    static GridBandedTableView* create(GridBase* grid);
    GridBandedTableViewOptions& bandedOptions() const;
    void navigateUp(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateDown(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    GridColumn* getNextColumn(const GridColumn* anchor) const override;
    GridColumn* getPrevColumn(const GridColumn* anchor) const override;
    void addColumns() override;
    const GridTableBands& bands() const;
    GridTableBands rootBands() const;
    GridTableBand* getRootBand(const GridColumnBase* columnBase) const;
    void showQuickBandsCustomization(const QPoint& pos);
protected:
    GridBandedTableView(GridBase* grid);
    ~GridBandedTableView() override;
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
    GridViewPrimitiveBase* createLayout() override;
    void createColumnRow(int row, GridBandedTableColumn* column);
    void createBandRow(GridTableBand* band, int bandIndex, ColumnMovePosition position);
    void initialize() override;
    void finalize() override;
    bool hasVisibleParent(const GridColumnBase* column) const override;
#ifndef QTN_NOUSE_XML_MODULE
    bool saveLayoutToXML(IXmlStreamWriter* xmlwriter, GridBase::SaveOption option) override;
    bool loadLayoutFromXML(IXmlStreamReader* xmlreader) override;
    bool saveTableColumnLayout(const GridColumn* column, IXmlStreamWriter* xmlwriter) override;
    bool loadTableColumnLayout(GridColumn* column, IXmlStreamReader* xmlreader) override;
#endif
    void setColumnRowIndex(GridBandedTableColumn* column, int rowIndex);
    int getBandIndex(const GridTableBand* band) const;

    int getColumnRowIndex(const GridColumn* column) const override;
    int getVisualIndex(const GridColumnBase* columnBase) const override;
    void setVisualIndex(const GridColumnBase* columnBase, int visualIndex) override;
    GridColumnBase* createColumn(int modelColumn, const QString& caption) override;
    int getColumnIndex(const GridColumnBase* columnBase) const override;
    GridColumnBase* getPreviousResizeColumn(const GridColumnBase* columnBase) const override;
    GridColumnBase* getNextResizeColumn(const GridColumnBase* columnBase) const override;
    bool isVerticalResizable(const GridColumnBase* columnBase) const override;
    bool isHorizontalResizable(const GridColumnBase* columnBase) const override;
    Qtitan::ItemPosition getColumnFixedPosition(const GridColumnBase* columnBase) const override;
    void setColumnFixedPosition(GridColumnBase* columnBase, Qtitan::ItemPosition position) override;
    void columnWidthChanged(GridColumnBase* column) override;
    void setColumnVisible(GridColumnBase* columnBase, bool visible) override;
    bool checkRemove(const GridColumnBase* columnBase) const override;
    bool checkMove(const GridColumnBase* columnBase) const override;
    bool checkHorSizing(const GridColumnBase* columnBase) const override;
    bool checkVerSizing(const GridColumnBase* columnBase) const;
    QFont getColumnFont(const GridColumnBase* column) const override;
    QPen getColumnPen(const GridColumnBase* column) const override;
    int getColumnHeight(const GridColumnBase* column) const override;
    bool hasGroupingIndent(const GridColumnBase* column) const override;
protected:
private:
    GridTableBands m_bandslist;
    GridBandedTableViewOptions* m_bandOptions;
    friend class GridBandedTableColumn;
    friend class GridTableBand;
    friend class GridBandedTableDragColumnObject;
    friend class GridBandedTableViewOptions;
};

class QTITAN_EXPORT GridBandedTableViewVertical : public GridBandedTableView
{
    Q_OBJECT
public:
    GridBandedTableViewVertical(GridBase* grid);
    static GridBandedTableViewVertical* create(GridBase* grid);
};

class QTITAN_EXPORT GridTableBand: public GridColumnBase
{
    Q_OBJECT
public:
    GridTableBand(GridBandedTableView* view, const QString& caption);
    virtual ~GridTableBand();
    bool isRootBand() const;
    bool isBottomBand() const;
    bool isDescendant(GridTableBand* band) const;
    GridTableBand* parentBand() const;
    int bandIndex() const;
    void setBandIndex(int index);
    int depth() const;
    GridBandedTableView* view() const;
    GridTableBands bands() const;
    GridBandedTableColumns columns() const;
    static GridTableBand* getParentBand(const GridColumnBase* columnBase);
public Q_SLOTS:
    void bestFit(Qtitan::BestFitMode mode = Qtitan::FitToHeader);
protected:
    void click(QMouseEvent* e) override;
    QString getToolTipText() const override;
    void initStyleOption(QStyleOptionHeader& styleOption) override;
    GridTableColumnPrimitive* columnGP() const;
    friend class GridBandedTableView;
    friend class GridBandedTableColumn;
    friend class GridTableHeaderPanelPrimitive;
    friend class GridBandedTableDragColumnObject;
    friend class GridBandedTableViewOptions;
    friend class GridTableBandPrimitive;
    friend class GridBandedTableViewPrimitive;
};

class QTITAN_EXPORT GridBandedTableColumn: public GridTableColumn
{
    Q_OBJECT
public:
    int bandIndex() const;
    void setBandIndex(int index);
    int rowIndex() const;
    void setRowIndex(int index);
    GridTableBand* parentBand() const;
    bool isDescendant(GridTableBand* band) const;
    bool isVerSizingEnabled() const;
    void setVerSizingEnabled(bool enabled);
    GridBandedTableView* view() const;
protected:
    GridBandedTableColumn(GridBandedTableView* view, int modelColumn, const QString& caption);
    ~GridBandedTableColumn() override;
private:
    bool m_isVerSizingEnabled;
    friend class GridBandedTableView;
    friend class GridTableBandPrimitive;
    friend class GridTableBand;
    friend class GridBandedTableDragColumnObject;
    friend class GridBandedTableViewPrimitive;
};

class QTITAN_EXPORT GridBandedTableViewOptions: public GridViewOptionsAbstract
{
protected:
    GridBandedTableViewOptions(GridBandedTableView* view);
public:
    bool bandsHeader() const;
    void setBandsHeader(bool bandsHeader);
    bool bandsQuickMenuVisible() const;
    void setBandsQuickMenuVisible(bool quickMenuVisible);
    bool bandsQuickCustomization() const;
    void setBandsQuickCustomization(bool quickCustomization);
    int bandsQuickCustomizationMaxDropDownCount() const;
    void setBandsQuickCustomizationMaxDropDownCount(int dropDownCount);
    const QString& bandsQuickCustomizationToolTip() const;
    void setBandsQuickCustomizationToolTip(const QString& toolTip);
    bool bandHeaderHints() const;
    void setBandHeaderHints(bool headerHints);
    bool isBandHidingEnabled() const;
    void setBandHidingEnabled(bool enabled);
    bool isBandMovingEnabled() const;
    void setBandMovingEnabled(bool enabled);
    bool changeNestedBandOnMoving() const;
    void setChangeNestedBandOnMoving(bool changeNestedBandOnMoving);
    bool changeColumnRowOnMoving() const;
    void setChangeColumnRowOnMoving(bool changeColumnRowOnMoving);
    bool isColumnVerSizingEnabled() const;
    void setColumnVerSizingEnabled(bool enabled);
    bool isBandHorSizingEnabled() const;
    void setBandHorSizingEnabled(bool enabled);
    const QFont& bandFont() const;
    void setBandFont(const QFont& font);
    const QPen& bandPen() const;
    void setBandPen(const QPen& pen);
    int bandHeight() const;
    void setBandHeight(int height);
    bool ignoreRowSpanForCells() const;
    void setIgnoreRowSpanForCells(bool ignore);
public:
    static GridBandedTableViewOptions* get(GridViewBase* view);
protected:
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
private:
    bool m_bandsHeader;
    bool m_bandsQuickMenuVisible;
    bool m_bandsQuickCustomization;
    QString m_bandsQuickCustomizationToolTip;
    bool m_bandHeaderHints;
    int m_bandsDropDownCount;
    bool m_isBandHidingEnabled;
    bool m_isBandMovingEnabled;
    bool m_changeNestedBandOnMoving;
    bool m_changeColumnRowOnMoving;
    bool m_isColumnVerSizingEnabled;
    bool m_isBandHorSizingEnabled;
    QPen m_bandPen;
    QFont m_bandFont;
    int m_bandHeight;
    bool m_ignoreRowSpanForCells;
    friend class GridBandedTableView;
    friend class GridBandedTreeView;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDBANDEDTABLEVIEW_H

