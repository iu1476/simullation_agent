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

#ifndef QTN_NAVIGATION_PLUGIN_DSGN_H
#define QTN_NAVIGATION_PLUGIN_DSGN_H

#include "QtitanDef.h"
#include "QtnNavigationBar.h"
#include "QtnDesignerNavigationPlugin.h"

#include <QtDesigner/QExtensionFactory>
#include <QtDesigner/QDesignerTaskMenuExtension>
#include <QtDesigner/QDesignerContainerExtension>
#include <QtDesigner/QDesignerFormWindowInterface>

QTITAN_BEGIN_NAMESPACE

class DsgnNavigationBarExtensionFactoryFactory : public QExtensionFactory
{
    Q_OBJECT
public:
    DsgnNavigationBarExtensionFactoryFactory(QExtensionManager *parent = 0);
protected:
    QObject* createExtension(QObject* object, const QString& iid, QObject* parent) const;
};

class NavigationBarContainer : public QObject, public QDesignerContainerExtension
{
    Q_OBJECT
        Q_INTERFACES(QDesignerContainerExtension)
public:
    explicit NavigationBarContainer(NavigationBar* widget, QObject* parent = 0);
    virtual ~NavigationBarContainer();
public:
    virtual int count() const;
    virtual QWidget* widget(int index) const;
    virtual int currentIndex() const;
    virtual void setCurrentIndex(int index);
    virtual bool canAddWidget() const;
    virtual void addWidget(QWidget* widget);
    virtual void insertWidget(int index, QWidget* widget);
    virtual bool canRemove(int index) const;
    virtual void remove(int index);
private:
    NavigationBar* m_navigationBar;
    QList<QWidget*> m_widgets;
};

class DesignerNavigationBarWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
    Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerNavigationBarWidget(QObject* parent = 0);

public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget *createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface *core);
protected:
    virtual bool eventFilter(QObject* object, QEvent* event);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

class DesignerMaterialWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
    Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerMaterialWidget(QObject* parent = 0);
public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget *createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface *core);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

class DesignerNavigationViewWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
    Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerNavigationViewWidget(QObject* parent = 0);
public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget *createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface *core);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

class DesignerNavigationEdgeViewWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
        Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerNavigationEdgeViewWidget(QObject* parent = 0);
public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget* createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface* core);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};

class DesignerNavigationFrameWidget : public QObject, public QDesignerCustomWidgetInterface
{
    Q_OBJECT
        Q_INTERFACES(QDesignerCustomWidgetInterface)
public:
    DesignerNavigationFrameWidget(QObject* parent = 0);
public:
    bool isContainer() const;
    bool isInitialized() const;
    QIcon icon() const;
    QString domXml() const;
    QString group() const;
    QString includeFile() const;
    QString name() const;
    QString toolTip() const;
    QString whatsThis() const;
    QWidget *createWidget(QWidget* parent);
    void initialize(QDesignerFormEditorInterface *core);
private:
    bool m_initialized;
    QDesignerFormEditorInterface* m_core;
};


QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATION_PLUGIN_DSGN_H
