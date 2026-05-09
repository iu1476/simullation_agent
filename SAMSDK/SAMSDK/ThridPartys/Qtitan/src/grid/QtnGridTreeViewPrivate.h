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

#ifndef QTN_GRID_TREEVIEW_PRIVATE_H
#define QTN_GRID_TREEVIEW_PRIVATE_H

#include "QtnGridTreeView.h"
#include "QtnGridTableViewPrivate.h"

QTITAN_BEGIN_NAMESPACE

class GridTreeCellPrimitive : public GridTableCellPrimitive
{
public:
    GridTreeCellPrimitive(GridViewBase* view, GraphicPrimitive* parent,
        GridRowLayoutItem* rowLayoutItem, const GridColumn* column);
protected:
    void paintContent(QPainter& painter, GridEditorStyleOption& option) override;
    void mousePressEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseDoubleClickEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseMoveEvent(const QPoint& point, QMouseEvent* e) override;
    void mouseOutEvent() override;
    int extraLeftIndent() const override;
    QRect getTreeAreaRect() const;
    QRect getTreeDisclosureButtonRect() const;
private:
    void paintBranches(QPainter& painter, GridEditorStyleOption& option);
    bool m_disclosureButtonOver;
};

QTITAN_END_NAMESPACE


#endif //QTN_GRID_TREEVIEW_PRIVATE_H


