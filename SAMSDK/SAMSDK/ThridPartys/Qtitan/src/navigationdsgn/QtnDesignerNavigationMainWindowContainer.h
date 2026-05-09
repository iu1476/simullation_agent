/****************************************************************************
**
** Qtitan Framework by Developer Machines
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

#ifndef QTN_NAVIGATIONMAINWINDOW_PLUGIN_DSGN_H
#define QTN_NAVIGATIONMAINWINDOW_PLUGIN_DSGN_H

#include <QPointer>
#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QDesignerContainerExtension>
#include <QtDesigner/QDesignerTaskMenuExtension>
#include <QtDesigner/QDesignerFormWindowInterface>

#include "QtitanDef.h"
#include "QtnDesignerNavigationPlugin.h"
#include "DevMachines/QtitanNavigationDesignUI"

QTITAN_BEGIN_NAMESPACE

class NavigationMainWindowTaskMenu : public QObject, public QDesignerTaskMenuExtension
{
    Q_OBJECT
    Q_INTERFACES(QDesignerTaskMenuExtension)
public:
    NavigationMainWindowTaskMenu(NavigationMainWindow* mainWindow, QObject* parent);
    virtual ~NavigationMainWindowTaskMenu();
public:
    QAction* preferredEditAction() const override;
    QList<QAction*> taskActions() const override;
    private Q_SLOTS:
    void createNavigationBar();
protected:
    QDesignerFormWindowInterface* formWindow() const;
private:
    QPointer<NavigationMainWindow> m_window;
    QAction* m_createNavigationBarAction;
};

class NavigationBarTaskMenu : public QObject, public QDesignerTaskMenuExtension
{
    Q_OBJECT
        Q_INTERFACES(QDesignerTaskMenuExtension)
public:
    NavigationBarTaskMenu(NavigationBar* navigationBar, QObject* parent);
    virtual ~NavigationBarTaskMenu();
public:
    virtual QAction* preferredEditAction() const;
    virtual QList<QAction*> taskActions() const;
private Q_SLOTS:
    void slot_makeAsMenu();
private:
    QAction* m_makeAsMenu;
    QAction* m_separator;
    NavigationBar* m_navigationBar;
    QPointer<QWidget> m_overWidget;
};

class NavigationTaskMenuExtensionFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    explicit NavigationTaskMenuExtensionFactory(QExtensionManager* parent);
protected:
    virtual QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const;
};

class NavigationMainWindowContainer : public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
        Q_INTERFACES(QDesignerContainerExtension)
public:
    explicit NavigationMainWindowContainer(NavigationMainWindow* window, QObject* parent = Q_NULL);
    ~NavigationMainWindowContainer() override;
    QDesignerFormWindowInterface* formWindow() const;
public:
    int count() const override;
    QWidget* widget(int index) const override;
    int currentIndex() const override;
    void setCurrentIndex(int index) override;
    bool canAddWidget() const override;
    void addWidget(QWidget* widget) override;
    void insertWidget(int index, QWidget* widget) override;
    bool canRemove(int index) const override;
    void remove(int index) override;
    static NavigationBar* findNavigationBar(QDesignerContainerExtension* container);
protected:
    bool eventFilter(QObject* o, QEvent* event) override;
    void addChildWidget(QWidget* widget);
    void removeChildWidget(QWidget* widget);
private:
    void widgetChanged(QWidget* w, bool added);
    QPointer<NavigationMainWindow> m_mainWindow;
    QList<QWidget*> m_widgets;
    bool m_childChanging;
};

class DesignerNavigationMainWindowWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
    Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerNavigationMainWindowWidget(QObject* parent = 0);

public:
    virtual bool isContainer() const;
    virtual bool isInitialized() const;
    virtual QIcon icon() const;
    virtual QString domXml() const;
    virtual QString group() const;
    virtual QString includeFile() const;
    virtual QString name() const;
    virtual QString toolTip() const;
    virtual QString whatsThis() const;
    virtual QWidget* createWidget(QWidget* parent);
    virtual void initialize(QDesignerFormEditorInterface *core);

private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

class NavigationContainerExtensionFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    explicit NavigationContainerExtensionFactory(QExtensionManager* parent);
protected:
    virtual QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const;
};


QTITAN_END_NAMESPACE

#endif // QTN_NAVIGATIONMAINWINDOW_PLUGIN_DSGN_H
