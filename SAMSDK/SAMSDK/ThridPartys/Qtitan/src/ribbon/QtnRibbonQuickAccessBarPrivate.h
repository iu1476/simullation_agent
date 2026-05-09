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
#ifndef QTN_RIBBONQUICKACCESSBARPRIVATER_H
#define QTN_RIBBONQUICKACCESSBARPRIVATER_H

#include <QToolButton>
#include <QActionGroup>

#include "QtnRibbonBar.h"
#include "QtnStyleOption.h"
#include "QtnRibbonBarPrivate.h"
#include "QtnRibbonQuickAccessBar.h"
#include "QtnRibbonCustomizeManagerPrivate.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class RibbonQuickAccessButton : public QToolButton
{
public:
    RibbonQuickAccessButton(QWidget* parent = Q_NULL);
    virtual ~RibbonQuickAccessButton();
public:
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent* event);
private:
    Q_DISABLE_COPY(RibbonQuickAccessButton)
};

class RibbonQuickAccessBarPrivate : public QObject
{
    Q_OBJECT
public:
    QTN_DECLARE_PUBLIC(RibbonQuickAccessBar)
public:
    explicit RibbonQuickAccessBarPrivate();
    virtual ~RibbonQuickAccessBarPrivate();
public:
    void init();
    RibbonBar* ribbonBar() const;
public:
    QAction* m_actionAccessPopup;
    RibbonQuickAccessButton* m_accessPopup;
    ActionGroupCustomization* m_customization;
private:
    Q_DISABLE_COPY(RibbonQuickAccessBarPrivate)
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONQUICKACCESSBARPRIVATER_H
