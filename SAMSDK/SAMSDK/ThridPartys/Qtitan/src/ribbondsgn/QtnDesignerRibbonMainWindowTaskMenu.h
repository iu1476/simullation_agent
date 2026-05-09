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
#ifndef QTITAN_MAINWINDOWTASKMENU_DSGN_H
#define QTITAN_MAINWINDOWTASKMENU_DSGN_H

#include <QPointer>
#include <QMainWindow>
#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QDesignerFormWindowInterface>
#include <QtDesigner/QDesignerTaskMenuExtension>
#include <QtDesigner/QDesignerContainerExtension>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class RibbonMainWindowTaskMenu : public QObject, public QDesignerTaskMenuExtension
{
    Q_OBJECT
    Q_INTERFACES(QDesignerTaskMenuExtension)
public:
    explicit RibbonMainWindowTaskMenu(QMainWindow* window, QObject* parent);
    ~RibbonMainWindowTaskMenu() override;
public:
    QAction* preferredEditAction() const override;
    QList<QAction*> taskActions() const override;
private Q_SLOTS:
    void slotCreateRibbonBar();
    void slotCreateRibbonStatusBar();
protected:
    QDesignerFormWindowInterface* formWindow() const;
private:
    QPointer<QMainWindow> m_window;
    QAction* m_createRibbonBarAction;
    QAction* m_createRibbonStatusBarAction;
private:
    Q_DISABLE_COPY(RibbonMainWindowTaskMenu)
};

class RibbonMainWindowMenuFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    explicit RibbonMainWindowMenuFactory(QExtensionManager* parent = Q_NULL);
    ~RibbonMainWindowMenuFactory() override;
protected:
    QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const override;
};

QTITAN_END_NAMESPACE

#endif //QTITAN_MAINWINDOWTASKMENU_DSGN_H
