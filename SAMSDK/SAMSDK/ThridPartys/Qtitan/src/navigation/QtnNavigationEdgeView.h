/****************************************************************************
**
** Qtitan Library by Developer Machines (Navigation UI for Qt.C++)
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
#ifndef QTN_NAVIGATIONEDGEVIEW_H
#define QTN_NAVIGATIONEDGEVIEW_H

#include "QtnNavigationView.h"
#include "QtnNavigationEdgeFrame.h"
#include <QtitanDef.h>

QTITAN_BEGIN_NAMESPACE

/* NavigationEdgeView */
class QTITAN_EXPORT NavigationEdgeView : public NavigationView
{
    Q_OBJECT
public:
    NavigationEdgeView(QWidget* parent = Q_NULL);
    virtual ~NavigationEdgeView();
    NavigationEdgeFrame* frame() const;
Q_SIGNALS:
    void newTab();
private:
    Q_DISABLE_COPY(NavigationEdgeView);
};

QTITAN_END_NAMESPACE

#endif // QTN_NAVIGATIONEDGEVIEW_H
