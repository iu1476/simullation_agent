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
#ifndef QTITAN_MAINWINDOWCONTAINER_DSGN_H
#define QTITAN_MAINWINDOWCONTAINER_DSGN_H

#include <QMainWindow>
#include <QPointer>

#include <QtDesigner/QDesignerContainerExtension>
#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QDesignerFormWindowInterface>

#include "QtnRibbonBar.h"
#include "QtnRibbonStatusBar.h"

QTITAN_BEGIN_NAMESPACE

class RibbonMainWindowContainer : public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
    Q_INTERFACES(QDesignerContainerExtension)
public:
    explicit RibbonMainWindowContainer(QDesignerContainerExtension* container, QMainWindow* window, QObject* parent = Q_NULL);
    ~RibbonMainWindowContainer() override;
    QDesignerFormWindowInterface* formWindow() const;
public:
    virtual int count() const override;
    virtual QWidget* widget(int index) const override;

    virtual int currentIndex() const override;
    virtual void setCurrentIndex(int index) override;

    virtual bool canAddWidget() const;
    virtual void addWidget(QWidget* widget) override;
    virtual void insertWidget(int index, QWidget* widget) override;
    virtual bool canRemove(int index) const;
    virtual void remove(int index) override;

    static RibbonBar* findRibbonBar(QDesignerContainerExtension* container);
    static RibbonStatusBar* findRibbonStatusBar(QDesignerContainerExtension* container);
protected:
    bool eventFilter(QObject* o, QEvent* event) override;
private:
    void widgetChanged(QWidget* w, bool added);
    QPointer<QMainWindow> m_mainWindow;
    bool m_childChanging;
    QDesignerContainerExtension* m_containerOrig;
};

class RibbonMainWindowFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    explicit RibbonMainWindowFactory(QExtensionManager* parent);
protected:
    QObject *createExtension(QObject* object, const QString& iid, QObject* parent) const override;
};

extern QWidget* create_fake_ribbon_style_widget(QWidget* parent);
extern QWidget* create_fake_office_style_widget(QWidget* parent);

QTITAN_END_NAMESPACE

#endif // QTITAN_MAINWINDOWCONTAINER_DSGN_H
