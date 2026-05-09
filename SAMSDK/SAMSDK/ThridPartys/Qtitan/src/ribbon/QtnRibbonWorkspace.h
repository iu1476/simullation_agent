/****************************************************************************
**
** Qtitan Library by Developer Machines (Microsoft-Ribbon implementation for Qt.C++)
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
#ifndef QTN_RIBBONWORKSPACE_H
#define QTN_RIBBONWORKSPACE_H

#include <QMdiArea>

#include "QtnAbstractScrollArea.h"

QTITAN_BEGIN_NAMESPACE

class QTITAN_EXPORT RibbonScrollArea : public AbstractScrollArea
{
    Q_OBJECT
public:
    explicit RibbonScrollArea(QWidget* parent = Q_NULL);
    ~RibbonScrollArea() override;
    QSize viewportSizeHint() const override;
protected:
    void paintEvent(QPaintEvent* event) override;
    bool event(QEvent* e) override;
    void updateScrollBars();
private:
    Q_DISABLE_COPY(RibbonScrollArea)
};

class QTITAN_EXPORT RibbonWorkspace : public RibbonScrollArea
{
    Q_OBJECT
public:
    explicit RibbonWorkspace(QWidget* parent = Q_NULL);
protected:
    void paintEvent(QPaintEvent* event) override;
};

class QTITAN_EXPORT RibbonMdiArea : public QMdiArea
{
public:
    RibbonMdiArea(QWidget* parent = Q_NULL);
protected:
    static void fixupTabBar(RibbonMdiArea* area);
    bool event(QEvent* e) override;
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONWORKSPACE_H
