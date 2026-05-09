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

#ifndef QTN_GRID_H
#define QTN_GRID_H

#include "QtnGridBase.h"

QTITAN_BEGIN_NAMESPACE

class QTITAN_EXPORT Grid : public GridBase
{
    Q_OBJECT
    Q_ENUMS(GridViewType)
    Q_PROPERTY(GridViewType viewType READ viewType WRITE setViewType)
public:
    enum GridViewType
    {
        UndefinedView = 0,
        TableView = 1,
        BandedTableView = 2,
        TableViewVertical = 3,
        BandedTableViewVertical = 4
    };
    Grid(QWidget* parent = Q_NULL);
    GridViewType viewType() const;
    void setViewType(GridViewType type);
protected:
    virtual GridViewBase* createView(GridViewType viewType);
};

QTITAN_END_NAMESPACE

#endif //QTN_GRID_H

