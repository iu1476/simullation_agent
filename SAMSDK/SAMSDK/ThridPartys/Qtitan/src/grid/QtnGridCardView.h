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

#ifndef QTN_GRID_CARDVIEW_H
#define QTN_GRID_CARDVIEW_H

#include "QtnGridBase.h"
#include "QtnGridTableView.h"
#include "QtnGridFilter.h"
#include "QtnGridEditors.h"

QTITAN_BEGIN_NAMESPACE
class GridCardView;

class QTITAN_EXPORT GridCardViewOptions : public GridViewOptionsAbstract
{
    Q_OBJECT
protected:
    explicit GridCardViewOptions(GridCardView* view);
public:
    int minimumItemCount() const;
    void setMinimumItemCount(int count);
    int maximumItemCount() const;
    void setMaximumItemCount(int count);
    Qt::Alignment itemAlignment() const;
    void setItemAlignment(Qt::Alignment alignment);
    int itemMargin() const;
    void setItemMargin(int margin);
    int itemPadding() const;
    void setItemPadding(int padding);
    int itemWidth() const;
    void setItemWidth(int width);
    int itemTitleHeight() const;
    void setItemTitleHeight(int height);
    const QString& itemTitleText() const;
    void setItemTitleText(const QString& text);
protected:
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
public:
    static GridCardViewOptions* get(GridViewBase* view);
private:
    int m_minimumItemCount;
    int m_maximumItemCount;
    Qt::Alignment m_itemAlignment;
    int m_itemMargin;
    int m_itemPadding;
    int m_itemWidth;
    int m_itemTitleHeight;
    QString m_itemTitleText;
    friend class GridCardView;
};

class QTITAN_EXPORT GridCardView : public GridViewBase
{
    Q_OBJECT
public:
    static GridCardView* create(GridBase* grid);
    explicit GridCardView(GridBase* grid);
    ~GridCardView() override;
    GridCardViewOptions& cardOptions() const;
    void navigateUp(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateDown(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateLeft(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
    void navigateRight(Qt::KeyboardModifiers modifiers = Qt::NoModifier) override;
protected:
    void initialize() override;
    GridColumnBase* createColumn(int modelColumn, const QString& caption) override;
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
    GridViewPrimitiveBase* createLayout() override;
    void showColumnOnScreen(int oldColumnIndex, int columnIndex) override;
private:
    GridCardViewOptions* m_cardOptions;
    friend class GridCardRowsLayoutEngine;
    friend class GridCardRowLayoutItem;
    friend class GridCardViewPrimitive;
    friend class GridCardColumn;
};

class QTITAN_EXPORT GridCardViewVertical : public GridCardView
{
    Q_OBJECT
public:
    explicit GridCardViewVertical(GridBase* grid);
    static GridCardViewVertical* create(GridBase* grid);
};

class QTITAN_EXPORT GridCardColumn : public GridColumn
{
    Q_OBJECT
public:
    GridCardView* view() const;
public Q_SLOTS:
    void bestFit(Qtitan::BestFitMode mode = Qtitan::FitToHeader);
protected:
    explicit GridCardColumn(GridCardView* view, int modelColumn, const QString& caption);
    ~GridCardColumn() override;
    QString getToolTipText() const override;
    void initStyleOption(QStyleOptionHeader& styleOption) override;
private:
    friend class GridCardView;
};

QTITAN_END_NAMESPACE

#endif //QTN_GRID_CARDVIEW_H
