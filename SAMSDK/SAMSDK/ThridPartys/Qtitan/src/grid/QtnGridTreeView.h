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

#ifndef QTN_GRID_TREEVIEW_H
#define QTN_GRID_TREEVIEW_H

#include "QtnTreeGrid.h"
#include "QtnGridTableView.h"
#include "QtnGridBandedTableView.h"

QTITAN_BEGIN_NAMESPACE

class QTITAN_EXPORT GridTreeViewOptions : public GridViewOptionsAbstract
{
    Q_OBJECT
public:
    int indentation() const;
protected:
    friend class GridTreeView;
    friend class GridBandedTreeView;
    GridTreeViewOptions(GridViewBase* view);
protected:
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
public:
    static GridTreeViewOptions* get(GridViewBase* view);
};

class QTITAN_EXPORT GridTreeView : public GridTableView
{
    Q_OBJECT
public:
    static GridTreeView* create(GridBase* grid);
    void expandToLevel(int level);
    void expandRow(const GridRow& row);
    void expand(const QModelIndex& index);
    void collapseRow(const GridRow& row);
    void collapse(const QModelIndex& index);
    GridTreeViewOptions& treeOptions() const;
protected:
    explicit GridTreeView(GridBase* grid);
    ~GridTreeView() override;
    void initialize() override;
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
    GridViewPrimitiveBase* createLayout() override;
private:
    GridTreeViewOptions* m_treeOptions;
};

class QTITAN_EXPORT GridBandedTreeView : public GridBandedTableView
{
    Q_OBJECT
public:
    static GridBandedTreeView* create(GridBase* grid);
    void expandRow(const GridRow& row);
    void expand(const QModelIndex& index);
    void collapseRow(const GridRow& row);
    void collapse(const QModelIndex& index);
    void expandToLevel(int level);
    GridTreeViewOptions& treeOptions() const;
protected:
    explicit GridBandedTreeView(GridBase* grid);
    ~GridBandedTreeView() override;
    void initialize() override;
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
    GridViewPrimitiveBase* createLayout() override;
private:
    GridTreeViewOptions* m_treeOptions;
};


QTITAN_END_NAMESPACE

#endif //QTN_GRID_TREEVIEW_H


